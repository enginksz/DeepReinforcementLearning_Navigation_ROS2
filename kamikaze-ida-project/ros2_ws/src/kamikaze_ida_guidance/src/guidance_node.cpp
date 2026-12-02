/**
 * @file guidance_node.cpp
 * @brief Kamikaze IDA Terminal Rehberlik Sistemi
 * 
 * Proportional Navigation (PN) ve Augmented PN uygulaması
 * 200kg savaş başlığı için optimize edilmiş
 * 
 * Referans: MIL-STD-1316E Fuze Test
 */

#include <rclcpp/rclcpp.hpp>
#include <cmath>
#include "kamikaze_ida_msgs/msg/target_track.hpp"
#include "kamikaze_ida_msgs/msg/navigation_pvt.hpp"
#include "kamikaze_ida_msgs/msg/guidance_command.hpp"
#include "kamikaze_ida_msgs/msg/engagement_status.hpp"

namespace kamikaze_ida {

constexpr double DEG_TO_RAD = M_PI / 180.0;
constexpr double RAD_TO_DEG = 180.0 / M_PI;

class GuidanceNode : public rclcpp::Node {
public:
    GuidanceNode() : Node("guidance_node") {
        // Parametreler
        this->declare_parameter("vehicle_id", 0);
        this->declare_parameter("nav_constant", 4.0);  // PN sabiti (N)
        this->declare_parameter("terminal_range", 500.0);  // Terminal faz başlangıç mesafesi
        this->declare_parameter("impact_range", 50.0);  // Çarpma tetikleme mesafesi
        
        vehicle_id_ = this->get_parameter("vehicle_id").as_int();
        nav_constant_ = this->get_parameter("nav_constant").as_double();
        terminal_range_ = this->get_parameter("terminal_range").as_double();
        impact_range_ = this->get_parameter("impact_range").as_double();
        
        // Subscriber'lar
        nav_sub_ = this->create_subscription<kamikaze_ida_msgs::msg::NavigationPVT>(
            "/ida_" + std::to_string(vehicle_id_) + "/nav_pvt", 10,
            std::bind(&GuidanceNode::nav_callback, this, std::placeholders::_1));
        
        target_sub_ = this->create_subscription<kamikaze_ida_msgs::msg::TargetTrack>(
            "/ida_" + std::to_string(vehicle_id_) + "/assigned_target", 10,
            std::bind(&GuidanceNode::target_callback, this, std::placeholders::_1));
        
        // Publisher'lar
        guidance_pub_ = this->create_publisher<kamikaze_ida_msgs::msg::GuidanceCommand>(
            "/ida_" + std::to_string(vehicle_id_) + "/guidance_cmd", 10);
        
        engagement_pub_ = this->create_publisher<kamikaze_ida_msgs::msg::EngagementStatus>(
            "/ida_" + std::to_string(vehicle_id_) + "/engagement_status", 10);
        
        // Rehberlik döngüsü (50 Hz - terminal fazda kritik)
        guidance_timer_ = this->create_wall_timer(
            std::chrono::milliseconds(20),
            std::bind(&GuidanceNode::guidance_loop, this));
        
        RCLCPP_INFO(this->get_logger(), 
            "Rehberlik sistemi başlatıldı - Araç: %d, N=%f", 
            vehicle_id_, nav_constant_);
    }

private:
    void nav_callback(const kamikaze_ida_msgs::msg::NavigationPVT::SharedPtr msg) {
        current_nav_ = *msg;
        nav_valid_ = msg->fix_type >= 2;  // En az 3D fix
    }
    
    void target_callback(const kamikaze_ida_msgs::msg::TargetTrack::SharedPtr msg) {
        current_target_ = *msg;
        target_valid_ = (msg->track_confidence > 0.5f);
        target_id_ = msg->target_id;
    }
    
    void guidance_loop() {
        if (!nav_valid_ || !target_valid_) {
            return;
        }
        
        // Görüş hattı (LOS) hesaplama
        double target_lat = current_target_.latitude;
        double target_lon = current_target_.longitude;
        double own_lat = current_nav_.latitude;
        double own_lon = current_nav_.longitude;
        
        // Mesafe ve kerteriz
        double range = haversine_distance(own_lat, own_lon, target_lat, target_lon);
        double bearing = calculate_bearing(own_lat, own_lon, target_lat, target_lon);
        
        // Kapanış hızı (closing velocity)
        double own_speed = sqrt(
            pow(current_nav_.velocity_north, 2) + 
            pow(current_nav_.velocity_east, 2));
        double target_speed = sqrt(
            pow(current_target_.velocity_north, 2) + 
            pow(current_target_.velocity_east, 2));
        
        // Basit kapanış hızı hesabı (radyal bileşen)
        double los_angle = bearing * DEG_TO_RAD;
        double own_heading = current_nav_.heading * DEG_TO_RAD;
        double closing_velocity = own_speed * cos(own_heading - los_angle);
        
        // LOS rate (görüş hattı açısal hızı)
        double los_rate = calculate_los_rate(range, bearing);
        
        // Faz belirleme
        GuidancePhase phase = GuidancePhase::APPROACH;
        if (range < terminal_range_) {
            phase = GuidancePhase::TERMINAL;
        }
        if (range < impact_range_) {
            phase = GuidancePhase::IMPACT;
        }
        
        // Rehberlik komutu üret
        kamikaze_ida_msgs::msg::GuidanceCommand cmd;
        cmd.header.stamp = this->now();
        cmd.target_id = target_id_;
        cmd.target_latitude = target_lat;
        cmd.target_longitude = target_lon;
        cmd.range_to_target = static_cast<float>(range);
        cmd.bearing_to_target = static_cast<float>(bearing);
        cmd.closing_velocity = static_cast<float>(closing_velocity);
        
        // Time to impact
        double tti = (closing_velocity > 1.0) ? (range / closing_velocity) : 999.0;
        cmd.time_to_impact = static_cast<float>(tti);
        
        // Proportional Navigation komutları
        if (phase == GuidancePhase::APPROACH) {
            // Pursuit guidance (basit takip)
            cmd.guidance_mode = 0;  // PURSUIT
            cmd.commanded_heading = static_cast<float>(bearing);
            cmd.heading_rate = 0;
            cmd.commanded_speed = 35.0f;  // 35 knot seyir
        } else {
            // PN / APN
            cmd.guidance_mode = 1;  // PN
            
            // PN komutu: a_cmd = N * V_c * LOS_rate
            double lateral_accel = nav_constant_ * closing_velocity * los_rate;
            
            // Baş açısı değişim oranına çevir
            double heading_rate = (lateral_accel / own_speed) * RAD_TO_DEG;
            
            // Saturate
            heading_rate = std::clamp(heading_rate, -30.0, 30.0);  // Max 30 deg/s
            
            cmd.heading_rate = static_cast<float>(heading_rate);
            cmd.commanded_heading = static_cast<float>(
                current_nav_.heading + heading_rate * 0.1);  // 100ms look-ahead
            cmd.commanded_speed = 45.0f;  // 45 knot saldırı hızı
            cmd.nav_constant = static_cast<float>(nav_constant_);
            cmd.acceleration = static_cast<float>(lateral_accel);
        }
        
        // Faz bilgisi
        cmd.phase = static_cast<uint8_t>(phase);
        cmd.terminal_phase_active = (phase == GuidancePhase::TERMINAL);
        cmd.impact_imminent = (tti < 5.0);
        cmd.is_valid = true;
        
        // Miss distance tahmini (basit)
        cmd.miss_distance = static_cast<float>(
            std::abs(los_rate) * range * range / (2 * closing_velocity));
        
        guidance_pub_->publish(cmd);
        
        // Angajman durumu
        publish_engagement_status(range, tti, phase);
        
        // Terminal fazda loglama
        if (phase == GuidancePhase::TERMINAL && (tti < 10.0)) {
            RCLCPP_INFO(this->get_logger(),
                "TERMINAL: Range=%.0fm, TTI=%.1fs, Miss=%.1fm",
                range, tti, cmd.miss_distance);
        }
    }
    
    double calculate_los_rate(double range, double bearing) {
        static double prev_bearing = 0;
        static rclcpp::Time prev_time = this->now();
        
        rclcpp::Time now = this->now();
        double dt = (now - prev_time).seconds();
        
        if (dt < 0.001) return 0;
        
        // Açı farkı (wrap-around handling)
        double d_bearing = bearing - prev_bearing;
        if (d_bearing > 180) d_bearing -= 360;
        if (d_bearing < -180) d_bearing += 360;
        
        double los_rate = (d_bearing * DEG_TO_RAD) / dt;
        
        prev_bearing = bearing;
        prev_time = now;
        
        return los_rate;
    }
    
    void publish_engagement_status(double range, double tti, GuidancePhase phase) {
        kamikaze_ida_msgs::msg::EngagementStatus status;
        status.header.stamp = this->now();
        status.vehicle_id = static_cast<uint8_t>(vehicle_id_);
        status.target_id = target_id_;
        
        switch (phase) {
            case GuidancePhase::APPROACH:
                status.engagement_state = 3;  // APPROACHING
                break;
            case GuidancePhase::TERMINAL:
                status.engagement_state = 4;  // TERMINAL
                break;
            case GuidancePhase::IMPACT:
                status.engagement_state = 5;  // IMPACT
                break;
        }
        
        status.range_to_target = static_cast<float>(range);
        status.time_to_impact = static_cast<float>(tti);
        status.terminal_phase_active = (phase == GuidancePhase::TERMINAL);
        status.weapon_status = (phase == GuidancePhase::TERMINAL) ? 2 : 1;  // TERMINAL or ARMED
        
        engagement_pub_->publish(status);
    }
    
    // Haversine mesafe
    static double haversine_distance(double lat1, double lon1, double lat2, double lon2) {
        constexpr double R = 6371000;
        double dLat = (lat2 - lat1) * DEG_TO_RAD;
        double dLon = (lon2 - lon1) * DEG_TO_RAD;
        double a = sin(dLat/2) * sin(dLat/2) +
                   cos(lat1 * DEG_TO_RAD) * cos(lat2 * DEG_TO_RAD) *
                   sin(dLon/2) * sin(dLon/2);
        double c = 2 * atan2(sqrt(a), sqrt(1-a));
        return R * c;
    }
    
    // Kerteriz hesaplama
    static double calculate_bearing(double lat1, double lon1, double lat2, double lon2) {
        double dLon = (lon2 - lon1) * DEG_TO_RAD;
        double y = sin(dLon) * cos(lat2 * DEG_TO_RAD);
        double x = cos(lat1 * DEG_TO_RAD) * sin(lat2 * DEG_TO_RAD) -
                   sin(lat1 * DEG_TO_RAD) * cos(lat2 * DEG_TO_RAD) * cos(dLon);
        double bearing = atan2(y, x) * RAD_TO_DEG;
        return fmod(bearing + 360.0, 360.0);
    }
    
    enum class GuidancePhase {
        APPROACH,
        TERMINAL,
        IMPACT
    };
    
    // Parametreler
    int vehicle_id_;
    double nav_constant_;
    double terminal_range_;
    double impact_range_;
    
    // Durum
    kamikaze_ida_msgs::msg::NavigationPVT current_nav_;
    kamikaze_ida_msgs::msg::TargetTrack current_target_;
    bool nav_valid_ = false;
    bool target_valid_ = false;
    uint32_t target_id_ = 0;
    
    // ROS2
    rclcpp::Subscription<kamikaze_ida_msgs::msg::NavigationPVT>::SharedPtr nav_sub_;
    rclcpp::Subscription<kamikaze_ida_msgs::msg::TargetTrack>::SharedPtr target_sub_;
    rclcpp::Publisher<kamikaze_ida_msgs::msg::GuidanceCommand>::SharedPtr guidance_pub_;
    rclcpp::Publisher<kamikaze_ida_msgs::msg::EngagementStatus>::SharedPtr engagement_pub_;
    rclcpp::TimerBase::SharedPtr guidance_timer_;
};

}  // namespace kamikaze_ida

int main(int argc, char** argv) {
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<kamikaze_ida::GuidanceNode>());
    rclcpp::shutdown();
    return 0;
}

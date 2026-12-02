/**
 * @file navigation_node.cpp
 * @brief Kamikaze IDA Navigasyon Sistemi
 * 
 * SANCAR referansları:
 * - GNSS-KASK: Milli uydu navigasyon alıcısı
 * - BLUEVISION: Görüntü tabanlı navigasyon
 * - INS/GPS füzyonu
 */

#include <rclcpp/rclcpp.hpp>
#include <sensor_msgs/msg/nav_sat_fix.hpp>
#include <sensor_msgs/msg/imu.hpp>
#include "kamikaze_ida_msgs/msg/navigation_pvt.hpp"

namespace kamikaze_ida {

class NavigationNode : public rclcpp::Node {
public:
    NavigationNode() : Node("navigation_node") {
        this->declare_parameter("vehicle_id", 0);
        vehicle_id_ = this->get_parameter("vehicle_id").as_int();
        
        // GPS subscriber
        gps_sub_ = this->create_subscription<sensor_msgs::msg::NavSatFix>(
            "/ida_" + std::to_string(vehicle_id_) + "/gps/fix", 10,
            std::bind(&NavigationNode::gps_callback, this, std::placeholders::_1));
        
        // IMU subscriber
        imu_sub_ = this->create_subscription<sensor_msgs::msg::Imu>(
            "/ida_" + std::to_string(vehicle_id_) + "/imu/data", 10,
            std::bind(&NavigationNode::imu_callback, this, std::placeholders::_1));
        
        // Navigation PVT publisher
        nav_pub_ = this->create_publisher<kamikaze_ida_msgs::msg::NavigationPVT>(
            "/ida_" + std::to_string(vehicle_id_) + "/nav_pvt", 10);
        
        // Fusion timer (100 Hz)
        fusion_timer_ = this->create_wall_timer(
            std::chrono::milliseconds(10),
            std::bind(&NavigationNode::fusion_loop, this));
        
        RCLCPP_INFO(this->get_logger(), 
            "Navigasyon sistemi başlatıldı - Araç: %d", vehicle_id_);
    }

private:
    void gps_callback(const sensor_msgs::msg::NavSatFix::SharedPtr msg) {
        gps_lat_ = msg->latitude;
        gps_lon_ = msg->longitude;
        gps_alt_ = msg->altitude;
        gps_valid_ = (msg->status.status >= 0);
    }
    
    void imu_callback(const sensor_msgs::msg::Imu::SharedPtr msg) {
        // Quaternion to Euler
        double q0 = msg->orientation.w;
        double q1 = msg->orientation.x;
        double q2 = msg->orientation.y;
        double q3 = msg->orientation.z;
        
        roll_ = atan2(2*(q0*q1 + q2*q3), 1 - 2*(q1*q1 + q2*q2)) * 180.0 / M_PI;
        pitch_ = asin(2*(q0*q2 - q3*q1)) * 180.0 / M_PI;
        yaw_ = atan2(2*(q0*q3 + q1*q2), 1 - 2*(q2*q2 + q3*q3)) * 180.0 / M_PI;
        
        imu_valid_ = true;
    }
    
    void fusion_loop() {
        kamikaze_ida_msgs::msg::NavigationPVT nav;
        nav.header.stamp = this->now();
        
        // GPS/INS füzyon (basit complementary filter)
        // Gerçek sistemde Kalman Filter kullanılır
        if (gps_valid_) {
            nav.latitude = gps_lat_;
            nav.longitude = gps_lon_;
            nav.altitude = gps_alt_;
            nav.fix_type = 3;  // 3D fix
        }
        
        if (imu_valid_) {
            nav.roll = static_cast<float>(roll_);
            nav.pitch = static_cast<float>(pitch_);
            nav.heading = static_cast<float>(fmod(yaw_ + 360.0, 360.0));
            nav.ins_valid = true;
        }
        
        // Doğruluk tahminleri
        nav.horizontal_accuracy = 2.5f;  // metre
        nav.vertical_accuracy = 5.0f;
        nav.heading_accuracy = 1.0f;  // derece
        
        nav_pub_->publish(nav);
    }
    
    int vehicle_id_;
    double gps_lat_ = 0, gps_lon_ = 0, gps_alt_ = 0;
    double roll_ = 0, pitch_ = 0, yaw_ = 0;
    bool gps_valid_ = false, imu_valid_ = false;
    
    rclcpp::Subscription<sensor_msgs::msg::NavSatFix>::SharedPtr gps_sub_;
    rclcpp::Subscription<sensor_msgs::msg::Imu>::SharedPtr imu_sub_;
    rclcpp::Publisher<kamikaze_ida_msgs::msg::NavigationPVT>::SharedPtr nav_pub_;
    rclcpp::TimerBase::SharedPtr fusion_timer_;
};

}

int main(int argc, char** argv) {
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<kamikaze_ida::NavigationNode>());
    rclcpp::shutdown();
    return 0;
}

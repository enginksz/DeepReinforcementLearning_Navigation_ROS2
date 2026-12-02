/**
 * @file perception_node.cpp
 * @brief Kamikaze IDA Algı ve Sensör Füzyonu
 * 
 * Sensörler (ALBATROS-S/SANCAR referansı):
 * - Navigasyon radarı
 * - EO/IR kamera sistemi
 * - ESM (Electronic Support Measures)
 * - AIS alıcısı
 */

#include <rclcpp/rclcpp.hpp>
#include "kamikaze_ida_msgs/msg/target_track.hpp"
#include "kamikaze_ida_msgs/msg/sensor_status.hpp"

namespace kamikaze_ida {

class PerceptionNode : public rclcpp::Node {
public:
    PerceptionNode() : Node("perception_node") {
        this->declare_parameter("vehicle_id", 0);
        vehicle_id_ = this->get_parameter("vehicle_id").as_int();
        
        // Fused targets publisher
        targets_pub_ = this->create_publisher<kamikaze_ida_msgs::msg::TargetTrack>(
            "/ida_" + std::to_string(vehicle_id_) + "/detected_targets", 10);
        
        // Sensor status publisher
        sensor_pub_ = this->create_publisher<kamikaze_ida_msgs::msg::SensorStatus>(
            "/ida_" + std::to_string(vehicle_id_) + "/sensor_status", 10);
        
        // Algı döngüsü
        perception_timer_ = this->create_wall_timer(
            std::chrono::milliseconds(100),  // 10 Hz
            std::bind(&PerceptionNode::perception_loop, this));
        
        RCLCPP_INFO(this->get_logger(), 
            "Algı sistemi başlatıldı - Araç: %d", vehicle_id_);
    }

private:
    void perception_loop() {
        // Sensör durumu yayınla
        kamikaze_ida_msgs::msg::SensorStatus status;
        status.header.stamp = this->now();
        status.gnss_operational = true;
        status.ins_operational = true;
        status.radar_operational = true;
        status.eoir_operational = true;
        status.datalink_connected = true;
        status.mesh_connected = true;
        status.fiber_primary_ok = true;
        
        sensor_pub_->publish(status);
        
        // Hedef tespiti simülasyonu (gerçekte sensör verisi işlenir)
        // Bu placeholder
    }
    
    int vehicle_id_;
    rclcpp::Publisher<kamikaze_ida_msgs::msg::TargetTrack>::SharedPtr targets_pub_;
    rclcpp::Publisher<kamikaze_ida_msgs::msg::SensorStatus>::SharedPtr sensor_pub_;
    rclcpp::TimerBase::SharedPtr perception_timer_;
};

}

int main(int argc, char** argv) {
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<kamikaze_ida::PerceptionNode>());
    rclcpp::shutdown();
    return 0;
}

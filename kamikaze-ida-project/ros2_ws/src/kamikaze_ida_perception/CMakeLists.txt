cmake_minimum_required(VERSION 3.8)
project(kamikaze_ida_perception)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(std_msgs REQUIRED)
find_package(sensor_msgs REQUIRED)
find_package(kamikaze_ida_msgs REQUIRED)

add_executable(perception_node src/perception_node.cpp)
ament_target_dependencies(perception_node
  rclcpp std_msgs sensor_msgs kamikaze_ida_msgs
)

add_executable(target_tracker_node src/target_tracker_node.cpp)
ament_target_dependencies(target_tracker_node
  rclcpp std_msgs kamikaze_ida_msgs
)

install(TARGETS 
  perception_node
  target_tracker_node
  DESTINATION lib/${PROJECT_NAME}
)

ament_package()

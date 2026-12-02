cmake_minimum_required(VERSION 3.8)
project(kamikaze_ida_navigation)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(std_msgs REQUIRED)
find_package(sensor_msgs REQUIRED)
find_package(geometry_msgs REQUIRED)
find_package(kamikaze_ida_msgs REQUIRED)

add_executable(navigation_node src/navigation_node.cpp)
ament_target_dependencies(navigation_node
  rclcpp std_msgs sensor_msgs geometry_msgs kamikaze_ida_msgs
)

add_executable(ins_node src/ins_node.cpp)
ament_target_dependencies(ins_node
  rclcpp std_msgs sensor_msgs kamikaze_ida_msgs
)

install(TARGETS 
  navigation_node
  ins_node
  DESTINATION lib/${PROJECT_NAME}
)

install(DIRECTORY launch config
  DESTINATION share/${PROJECT_NAME}
)

ament_package()

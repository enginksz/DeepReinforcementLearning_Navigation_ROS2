cmake_minimum_required(VERSION 3.8)
project(kamikaze_ida_msgs)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

find_package(ament_cmake REQUIRED)
find_package(rosidl_default_generators REQUIRED)
find_package(std_msgs REQUIRED)
find_package(geometry_msgs REQUIRED)
find_package(sensor_msgs REQUIRED)
find_package(nav_msgs REQUIRED)

rosidl_generate_interfaces(${PROJECT_NAME}
  # Temel mesajlar
  "msg/VehicleState.msg"
  "msg/NavigationPVT.msg"
  "msg/TargetTrack.msg"
  "msg/SwarmMember.msg"
  "msg/SwarmFormation.msg"
  "msg/GuidanceCommand.msg"
  "msg/EngagementStatus.msg"
  "msg/SensorStatus.msg"
  # Servisler
  "srv/SetFormation.srv"
  "srv/AssignTarget.srv"
  "srv/EngageTarget.srv"
  # Actionlar
  "action/ExecuteMission.action"
  DEPENDENCIES std_msgs geometry_msgs sensor_msgs nav_msgs
)

ament_package()

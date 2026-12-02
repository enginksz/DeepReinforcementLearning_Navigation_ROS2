cmake_minimum_required(VERSION 3.8)
project(kamikaze_ida_swarm)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(std_msgs REQUIRED)
find_package(geometry_msgs REQUIRED)
find_package(kamikaze_ida_msgs REQUIRED)

# Sürü koordinatör node
add_executable(swarm_coordinator_node
  src/swarm_coordinator_node.cpp
  src/swarm_coordinator.cpp
  src/formation_controller.cpp
  src/task_allocator.cpp
)
ament_target_dependencies(swarm_coordinator_node
  rclcpp std_msgs geometry_msgs kamikaze_ida_msgs
)

# Mesh network node
add_executable(mesh_network_node
  src/mesh_network_node.cpp
)
ament_target_dependencies(mesh_network_node
  rclcpp std_msgs kamikaze_ida_msgs
)

install(TARGETS
  swarm_coordinator_node
  mesh_network_node
  DESTINATION lib/${PROJECT_NAME}
)

install(DIRECTORY
  launch
  config
  DESTINATION share/${PROJECT_NAME}
)

ament_package()

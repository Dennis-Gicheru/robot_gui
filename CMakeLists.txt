cmake_minimum_required(VERSION 3.0.2)
project(robot_gui)

## Find catkin macros and libraries
## Add all dependencies required by both nodes here
find_package(catkin REQUIRED COMPONENTS
  roscpp
  robotinfo_msgs
  geometry_msgs
  nav_msgs
  std_srvs
)

## Find OpenCV
find_package(OpenCV REQUIRED)

catkin_package(
  CATKIN_DEPENDS roscpp robotinfo_msgs geometry_msgs nav_msgs std_srvs
)

## Specify include directories
include_directories(
  include
  ${catkin_INCLUDE_DIRS}
  ${OpenCV_INCLUDE_DIRS}
)

## --- 1. BUILD THE GUI NODE ---
add_executable(robot_gui_node src/robot_gui_node.cpp)

## Add dependencies to ensure messages are built before the node
add_dependencies(robot_gui_node ${robot_gui_EXPORTED_TARGETS} ${catkin_EXPORTED_TARGETS})

## Link libraries
target_link_libraries(robot_gui_node
  ${catkin_LIBRARIES}
  ${OpenCV_LIBRARIES}
)

## --- 2. BUILD THE DISTANCE TRACKER NODE ---
add_executable(distance_tracker_node src/distance_tracker_node.cpp)

## Add dependencies
add_dependencies(distance_tracker_node ${robot_gui_EXPORTED_TARGETS} ${catkin_EXPORTED_TARGETS})

## Link libraries
target_link_libraries(distance_tracker_node
  ${catkin_LIBRARIES}
)
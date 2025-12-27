cmake_minimum_required(VERSION 3.0.2)
project(robot_gui)

find_package(catkin REQUIRED COMPONENTS
  roscpp
  robotinfo_msgs
  geometry_msgs
  nav_msgs
)

find_package(OpenCV REQUIRED)

catkin_package()

include_directories(
  include 
  ${catkin_INCLUDE_DIRS}
  ${OpenCV_INCLUDE_DIRS}
)

add_executable(robot_gui_node src/robot_gui_node.cpp)
target_link_libraries(robot_gui_node
  ${catkin_LIBRARIES}
  ${OpenCV_LIBRARIES}
)
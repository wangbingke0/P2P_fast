cmake_minimum_required(VERSION 3.0.2)
project(object_show)

## Compile as C++11, supported in ROS Kinetic and newer
# add_compile_options(-std=c++11)

## Find catkin macros and libraries
## if COMPONENTS list like find_package(catkin REQUIRED COMPONENTS xyz)
## is used, also find other catkin packages
find_package(catkin REQUIRED COMPONENTS
  roscpp
  rospy
  std_msgs
  sensor_msgs
  pcl_ros
  geometry_msgs
  message_generation
  message_runtime
  planning_msgs
)
find_package(yaml-cpp REQUIRED)

include_directories(
# include
  ${catkin_INCLUDE_DIRS}
  ${PCL_INCLUDE_DIRS}
  ${PROJECT_SOURCE_DIR}/include
  ${PROJECT_SOURCE_DIR}/../../../../devel/include
)

# generate_messages(
#   DEPENDENCIES
#   std_msgs 
# )

catkin_package(
  CATKIN_DEPENDS  pcl_ros roscpp rospy sensor_msgs std_msgs geometry_msgs message_runtime message_generation
)

add_library(${PROJECT_NAME}
  src/object_show.cpp
)
link_directories(${PCL_LIBRARY_DIRS})


add_executable(obj_show src/object_show.cpp)
add_dependencies(obj_show ${${PROJECT_NAME}_EXPORTED_TARGETS} ${catkin_EXPORTED_TARGETS} planning_msgs_generate_messages_cpp perception_msgs_generate_messages_cpp)
target_link_libraries(obj_show  ${catkin_LIBRARIES} ${PCL_LIBRARIES} yaml-cpp)
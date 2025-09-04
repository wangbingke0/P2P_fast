# Install script for directory: /home/wbk/dongbeidaxue/P2P_fast_try1026/P2P_fast/src/msgs/src/planning

# Set the install prefix
if(NOT DEFINED CMAKE_INSTALL_PREFIX)
  set(CMAKE_INSTALL_PREFIX "/home/wbk/dongbeidaxue/P2P_fast_try1026/P2P_fast/install")
endif()
string(REGEX REPLACE "/$" "" CMAKE_INSTALL_PREFIX "${CMAKE_INSTALL_PREFIX}")

# Set the install configuration name.
if(NOT DEFINED CMAKE_INSTALL_CONFIG_NAME)
  if(BUILD_TYPE)
    string(REGEX REPLACE "^[^A-Za-z0-9_]+" ""
           CMAKE_INSTALL_CONFIG_NAME "${BUILD_TYPE}")
  else()
    set(CMAKE_INSTALL_CONFIG_NAME "")
  endif()
  message(STATUS "Install configuration: \"${CMAKE_INSTALL_CONFIG_NAME}\"")
endif()

# Set the component getting installed.
if(NOT CMAKE_INSTALL_COMPONENT)
  if(COMPONENT)
    message(STATUS "Install component: \"${COMPONENT}\"")
    set(CMAKE_INSTALL_COMPONENT "${COMPONENT}")
  else()
    set(CMAKE_INSTALL_COMPONENT)
  endif()
endif()

# Install shared libraries without execute permission?
if(NOT DEFINED CMAKE_INSTALL_SO_NO_EXE)
  set(CMAKE_INSTALL_SO_NO_EXE "1")
endif()

# Is this installation the result of a crosscompile?
if(NOT DEFINED CMAKE_CROSSCOMPILING)
  set(CMAKE_CROSSCOMPILING "FALSE")
endif()

if("x${CMAKE_INSTALL_COMPONENT}x" STREQUAL "xUnspecifiedx" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/share/planning_msgs/msg" TYPE FILE FILES
    "/home/wbk/dongbeidaxue/P2P_fast_try1026/P2P_fast/src/msgs/src/planning/msg/car_path.msg"
    "/home/wbk/dongbeidaxue/P2P_fast_try1026/P2P_fast/src/msgs/src/planning/msg/car_info.msg"
    "/home/wbk/dongbeidaxue/P2P_fast_try1026/P2P_fast/src/msgs/src/planning/msg/path_point.msg"
    "/home/wbk/dongbeidaxue/P2P_fast_try1026/P2P_fast/src/msgs/src/planning/msg/point.msg"
    "/home/wbk/dongbeidaxue/P2P_fast_try1026/P2P_fast/src/msgs/src/planning/msg/Obstacle.msg"
    "/home/wbk/dongbeidaxue/P2P_fast_try1026/P2P_fast/src/msgs/src/planning/msg/ObstacleList.msg"
    "/home/wbk/dongbeidaxue/P2P_fast_try1026/P2P_fast/src/msgs/src/planning/msg/Pose2Dstamped.msg"
    "/home/wbk/dongbeidaxue/P2P_fast_try1026/P2P_fast/src/msgs/src/planning/msg/Obstacle_tracking.msg"
    "/home/wbk/dongbeidaxue/P2P_fast_try1026/P2P_fast/src/msgs/src/planning/msg/ObstacleList_tracking.msg"
    "/home/wbk/dongbeidaxue/P2P_fast_try1026/P2P_fast/src/msgs/src/planning/msg/hybrid_astar_path_point.msg"
    "/home/wbk/dongbeidaxue/P2P_fast_try1026/P2P_fast/src/msgs/src/planning/msg/hybrid_astar_path.msg"
    "/home/wbk/dongbeidaxue/P2P_fast_try1026/P2P_fast/src/msgs/src/planning/msg/hybrid_astar_paths.msg"
    )
endif()

if("x${CMAKE_INSTALL_COMPONENT}x" STREQUAL "xUnspecifiedx" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/share/planning_msgs/cmake" TYPE FILE FILES "/home/wbk/dongbeidaxue/P2P_fast_try1026/P2P_fast/build/msgs/src/planning/catkin_generated/installspace/planning_msgs-msg-paths.cmake")
endif()

if("x${CMAKE_INSTALL_COMPONENT}x" STREQUAL "xUnspecifiedx" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/include" TYPE DIRECTORY FILES "/home/wbk/dongbeidaxue/P2P_fast_try1026/P2P_fast/devel/include/planning_msgs")
endif()

if("x${CMAKE_INSTALL_COMPONENT}x" STREQUAL "xUnspecifiedx" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/share/roseus/ros" TYPE DIRECTORY FILES "/home/wbk/dongbeidaxue/P2P_fast_try1026/P2P_fast/devel/share/roseus/ros/planning_msgs")
endif()

if("x${CMAKE_INSTALL_COMPONENT}x" STREQUAL "xUnspecifiedx" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/share/common-lisp/ros" TYPE DIRECTORY FILES "/home/wbk/dongbeidaxue/P2P_fast_try1026/P2P_fast/devel/share/common-lisp/ros/planning_msgs")
endif()

if("x${CMAKE_INSTALL_COMPONENT}x" STREQUAL "xUnspecifiedx" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/share/gennodejs/ros" TYPE DIRECTORY FILES "/home/wbk/dongbeidaxue/P2P_fast_try1026/P2P_fast/devel/share/gennodejs/ros/planning_msgs")
endif()

if("x${CMAKE_INSTALL_COMPONENT}x" STREQUAL "xUnspecifiedx" OR NOT CMAKE_INSTALL_COMPONENT)
  execute_process(COMMAND "/usr/bin/python3" -m compileall "/home/wbk/dongbeidaxue/P2P_fast_try1026/P2P_fast/devel/lib/python3/dist-packages/planning_msgs")
endif()

if("x${CMAKE_INSTALL_COMPONENT}x" STREQUAL "xUnspecifiedx" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/lib/python3/dist-packages" TYPE DIRECTORY FILES "/home/wbk/dongbeidaxue/P2P_fast_try1026/P2P_fast/devel/lib/python3/dist-packages/planning_msgs")
endif()

if("x${CMAKE_INSTALL_COMPONENT}x" STREQUAL "xUnspecifiedx" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/lib/pkgconfig" TYPE FILE FILES "/home/wbk/dongbeidaxue/P2P_fast_try1026/P2P_fast/build/msgs/src/planning/catkin_generated/installspace/planning_msgs.pc")
endif()

if("x${CMAKE_INSTALL_COMPONENT}x" STREQUAL "xUnspecifiedx" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/share/planning_msgs/cmake" TYPE FILE FILES "/home/wbk/dongbeidaxue/P2P_fast_try1026/P2P_fast/build/msgs/src/planning/catkin_generated/installspace/planning_msgs-msg-extras.cmake")
endif()

if("x${CMAKE_INSTALL_COMPONENT}x" STREQUAL "xUnspecifiedx" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/share/planning_msgs/cmake" TYPE FILE FILES
    "/home/wbk/dongbeidaxue/P2P_fast_try1026/P2P_fast/build/msgs/src/planning/catkin_generated/installspace/planning_msgsConfig.cmake"
    "/home/wbk/dongbeidaxue/P2P_fast_try1026/P2P_fast/build/msgs/src/planning/catkin_generated/installspace/planning_msgsConfig-version.cmake"
    )
endif()

if("x${CMAKE_INSTALL_COMPONENT}x" STREQUAL "xUnspecifiedx" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/share/planning_msgs" TYPE FILE FILES "/home/wbk/dongbeidaxue/P2P_fast_try1026/P2P_fast/src/msgs/src/planning/package.xml")
endif()

if("x${CMAKE_INSTALL_COMPONENT}x" STREQUAL "xUnspecifiedx" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/lib/pkgconfig" TYPE FILE FILES "/home/wbk/dongbeidaxue/P2P_fast_try1026/P2P_fast/build/msgs/src/planning/catkin_generated/installspace/planning_msgs.pc")
endif()

if("x${CMAKE_INSTALL_COMPONENT}x" STREQUAL "xUnspecifiedx" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/share/planning_msgs/cmake" TYPE FILE FILES "/home/wbk/dongbeidaxue/P2P_fast_try1026/P2P_fast/build/msgs/src/planning/catkin_generated/installspace/planning_msgs-msg-extras.cmake")
endif()

if("x${CMAKE_INSTALL_COMPONENT}x" STREQUAL "xUnspecifiedx" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/share/planning_msgs/cmake" TYPE FILE FILES
    "/home/wbk/dongbeidaxue/P2P_fast_try1026/P2P_fast/build/msgs/src/planning/catkin_generated/installspace/planning_msgsConfig.cmake"
    "/home/wbk/dongbeidaxue/P2P_fast_try1026/P2P_fast/build/msgs/src/planning/catkin_generated/installspace/planning_msgsConfig-version.cmake"
    )
endif()

if("x${CMAKE_INSTALL_COMPONENT}x" STREQUAL "xUnspecifiedx" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/share/planning_msgs" TYPE FILE FILES "/home/wbk/dongbeidaxue/P2P_fast_try1026/P2P_fast/src/msgs/src/planning/package.xml")
endif()


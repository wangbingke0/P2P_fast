# Install script for directory: /home/wmd/P2P_fast_try25a/P2P_fast_try/P2P_fast/src/msgs/src/Perception

# Set the install prefix
if(NOT DEFINED CMAKE_INSTALL_PREFIX)
  set(CMAKE_INSTALL_PREFIX "/home/wmd/P2P_fast_try25a/P2P_fast_try/P2P_fast/src/msgs/install")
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
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/share/Perception_msgs/msg" TYPE FILE FILES
    "/home/wmd/P2P_fast_try25a/P2P_fast_try/P2P_fast/src/msgs/src/Perception/msg/Obstacle.msg"
    "/home/wmd/P2P_fast_try25a/P2P_fast_try/P2P_fast/src/msgs/src/Perception/msg/ObstacleList.msg"
    "/home/wmd/P2P_fast_try25a/P2P_fast_try/P2P_fast/src/msgs/src/Perception/msg/Point3d.msg"
    )
endif()

if("x${CMAKE_INSTALL_COMPONENT}x" STREQUAL "xUnspecifiedx" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/share/Perception_msgs/cmake" TYPE FILE FILES "/home/wmd/P2P_fast_try25a/P2P_fast_try/P2P_fast/src/msgs/build/Perception/catkin_generated/installspace/Perception_msgs-msg-paths.cmake")
endif()

if("x${CMAKE_INSTALL_COMPONENT}x" STREQUAL "xUnspecifiedx" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/include" TYPE DIRECTORY FILES "/home/wmd/P2P_fast_try25a/P2P_fast_try/P2P_fast/src/msgs/devel/include/Perception_msgs")
endif()

if("x${CMAKE_INSTALL_COMPONENT}x" STREQUAL "xUnspecifiedx" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/share/roseus/ros" TYPE DIRECTORY FILES "/home/wmd/P2P_fast_try25a/P2P_fast_try/P2P_fast/src/msgs/devel/share/roseus/ros/Perception_msgs")
endif()

if("x${CMAKE_INSTALL_COMPONENT}x" STREQUAL "xUnspecifiedx" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/share/common-lisp/ros" TYPE DIRECTORY FILES "/home/wmd/P2P_fast_try25a/P2P_fast_try/P2P_fast/src/msgs/devel/share/common-lisp/ros/Perception_msgs")
endif()

if("x${CMAKE_INSTALL_COMPONENT}x" STREQUAL "xUnspecifiedx" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/share/gennodejs/ros" TYPE DIRECTORY FILES "/home/wmd/P2P_fast_try25a/P2P_fast_try/P2P_fast/src/msgs/devel/share/gennodejs/ros/Perception_msgs")
endif()

if("x${CMAKE_INSTALL_COMPONENT}x" STREQUAL "xUnspecifiedx" OR NOT CMAKE_INSTALL_COMPONENT)
  execute_process(COMMAND "/usr/bin/python3" -m compileall "/home/wmd/P2P_fast_try25a/P2P_fast_try/P2P_fast/src/msgs/devel/lib/python3/dist-packages/Perception_msgs")
endif()

if("x${CMAKE_INSTALL_COMPONENT}x" STREQUAL "xUnspecifiedx" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/lib/python3/dist-packages" TYPE DIRECTORY FILES "/home/wmd/P2P_fast_try25a/P2P_fast_try/P2P_fast/src/msgs/devel/lib/python3/dist-packages/Perception_msgs")
endif()

if("x${CMAKE_INSTALL_COMPONENT}x" STREQUAL "xUnspecifiedx" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/lib/pkgconfig" TYPE FILE FILES "/home/wmd/P2P_fast_try25a/P2P_fast_try/P2P_fast/src/msgs/build/Perception/catkin_generated/installspace/Perception_msgs.pc")
endif()

if("x${CMAKE_INSTALL_COMPONENT}x" STREQUAL "xUnspecifiedx" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/share/Perception_msgs/cmake" TYPE FILE FILES "/home/wmd/P2P_fast_try25a/P2P_fast_try/P2P_fast/src/msgs/build/Perception/catkin_generated/installspace/Perception_msgs-msg-extras.cmake")
endif()

if("x${CMAKE_INSTALL_COMPONENT}x" STREQUAL "xUnspecifiedx" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/share/Perception_msgs/cmake" TYPE FILE FILES
    "/home/wmd/P2P_fast_try25a/P2P_fast_try/P2P_fast/src/msgs/build/Perception/catkin_generated/installspace/Perception_msgsConfig.cmake"
    "/home/wmd/P2P_fast_try25a/P2P_fast_try/P2P_fast/src/msgs/build/Perception/catkin_generated/installspace/Perception_msgsConfig-version.cmake"
    )
endif()

if("x${CMAKE_INSTALL_COMPONENT}x" STREQUAL "xUnspecifiedx" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/share/Perception_msgs" TYPE FILE FILES "/home/wmd/P2P_fast_try25a/P2P_fast_try/P2P_fast/src/msgs/src/Perception/package.xml")
endif()

if("x${CMAKE_INSTALL_COMPONENT}x" STREQUAL "xUnspecifiedx" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/lib/pkgconfig" TYPE FILE FILES "/home/wmd/P2P_fast_try25a/P2P_fast_try/P2P_fast/src/msgs/build/Perception/catkin_generated/installspace/Perception_msgs.pc")
endif()

if("x${CMAKE_INSTALL_COMPONENT}x" STREQUAL "xUnspecifiedx" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/share/Perception_msgs/cmake" TYPE FILE FILES "/home/wmd/P2P_fast_try25a/P2P_fast_try/P2P_fast/src/msgs/build/Perception/catkin_generated/installspace/Perception_msgs-msg-extras.cmake")
endif()

if("x${CMAKE_INSTALL_COMPONENT}x" STREQUAL "xUnspecifiedx" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/share/Perception_msgs/cmake" TYPE FILE FILES
    "/home/wmd/P2P_fast_try25a/P2P_fast_try/P2P_fast/src/msgs/build/Perception/catkin_generated/installspace/Perception_msgsConfig.cmake"
    "/home/wmd/P2P_fast_try25a/P2P_fast_try/P2P_fast/src/msgs/build/Perception/catkin_generated/installspace/Perception_msgsConfig-version.cmake"
    )
endif()

if("x${CMAKE_INSTALL_COMPONENT}x" STREQUAL "xUnspecifiedx" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/share/Perception_msgs" TYPE FILE FILES "/home/wmd/P2P_fast_try25a/P2P_fast_try/P2P_fast/src/msgs/src/Perception/package.xml")
endif()


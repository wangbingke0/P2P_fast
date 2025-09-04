# Install script for directory: /home/wbk/dongbeidaxue/P2P_fast_try1026/P2P_fast/src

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
  
      if (NOT EXISTS "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}")
        file(MAKE_DIRECTORY "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}")
      endif()
      if (NOT EXISTS "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/.catkin")
        file(WRITE "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/.catkin" "")
      endif()
endif()

if("x${CMAKE_INSTALL_COMPONENT}x" STREQUAL "xUnspecifiedx" OR NOT CMAKE_INSTALL_COMPONENT)
  list(APPEND CMAKE_ABSOLUTE_DESTINATION_FILES
   "/home/wbk/dongbeidaxue/P2P_fast_try1026/P2P_fast/install/_setup_util.py")
  if(CMAKE_WARN_ON_ABSOLUTE_INSTALL_DESTINATION)
    message(WARNING "ABSOLUTE path INSTALL DESTINATION : ${CMAKE_ABSOLUTE_DESTINATION_FILES}")
  endif()
  if(CMAKE_ERROR_ON_ABSOLUTE_INSTALL_DESTINATION)
    message(FATAL_ERROR "ABSOLUTE path INSTALL DESTINATION forbidden (by caller): ${CMAKE_ABSOLUTE_DESTINATION_FILES}")
  endif()
file(INSTALL DESTINATION "/home/wbk/dongbeidaxue/P2P_fast_try1026/P2P_fast/install" TYPE PROGRAM FILES "/home/wbk/dongbeidaxue/P2P_fast_try1026/P2P_fast/build/catkin_generated/installspace/_setup_util.py")
endif()

if("x${CMAKE_INSTALL_COMPONENT}x" STREQUAL "xUnspecifiedx" OR NOT CMAKE_INSTALL_COMPONENT)
  list(APPEND CMAKE_ABSOLUTE_DESTINATION_FILES
   "/home/wbk/dongbeidaxue/P2P_fast_try1026/P2P_fast/install/env.sh")
  if(CMAKE_WARN_ON_ABSOLUTE_INSTALL_DESTINATION)
    message(WARNING "ABSOLUTE path INSTALL DESTINATION : ${CMAKE_ABSOLUTE_DESTINATION_FILES}")
  endif()
  if(CMAKE_ERROR_ON_ABSOLUTE_INSTALL_DESTINATION)
    message(FATAL_ERROR "ABSOLUTE path INSTALL DESTINATION forbidden (by caller): ${CMAKE_ABSOLUTE_DESTINATION_FILES}")
  endif()
file(INSTALL DESTINATION "/home/wbk/dongbeidaxue/P2P_fast_try1026/P2P_fast/install" TYPE PROGRAM FILES "/home/wbk/dongbeidaxue/P2P_fast_try1026/P2P_fast/build/catkin_generated/installspace/env.sh")
endif()

if("x${CMAKE_INSTALL_COMPONENT}x" STREQUAL "xUnspecifiedx" OR NOT CMAKE_INSTALL_COMPONENT)
  list(APPEND CMAKE_ABSOLUTE_DESTINATION_FILES
   "/home/wbk/dongbeidaxue/P2P_fast_try1026/P2P_fast/install/setup.bash;/home/wbk/dongbeidaxue/P2P_fast_try1026/P2P_fast/install/local_setup.bash")
  if(CMAKE_WARN_ON_ABSOLUTE_INSTALL_DESTINATION)
    message(WARNING "ABSOLUTE path INSTALL DESTINATION : ${CMAKE_ABSOLUTE_DESTINATION_FILES}")
  endif()
  if(CMAKE_ERROR_ON_ABSOLUTE_INSTALL_DESTINATION)
    message(FATAL_ERROR "ABSOLUTE path INSTALL DESTINATION forbidden (by caller): ${CMAKE_ABSOLUTE_DESTINATION_FILES}")
  endif()
file(INSTALL DESTINATION "/home/wbk/dongbeidaxue/P2P_fast_try1026/P2P_fast/install" TYPE FILE FILES
    "/home/wbk/dongbeidaxue/P2P_fast_try1026/P2P_fast/build/catkin_generated/installspace/setup.bash"
    "/home/wbk/dongbeidaxue/P2P_fast_try1026/P2P_fast/build/catkin_generated/installspace/local_setup.bash"
    )
endif()

if("x${CMAKE_INSTALL_COMPONENT}x" STREQUAL "xUnspecifiedx" OR NOT CMAKE_INSTALL_COMPONENT)
  list(APPEND CMAKE_ABSOLUTE_DESTINATION_FILES
   "/home/wbk/dongbeidaxue/P2P_fast_try1026/P2P_fast/install/setup.sh;/home/wbk/dongbeidaxue/P2P_fast_try1026/P2P_fast/install/local_setup.sh")
  if(CMAKE_WARN_ON_ABSOLUTE_INSTALL_DESTINATION)
    message(WARNING "ABSOLUTE path INSTALL DESTINATION : ${CMAKE_ABSOLUTE_DESTINATION_FILES}")
  endif()
  if(CMAKE_ERROR_ON_ABSOLUTE_INSTALL_DESTINATION)
    message(FATAL_ERROR "ABSOLUTE path INSTALL DESTINATION forbidden (by caller): ${CMAKE_ABSOLUTE_DESTINATION_FILES}")
  endif()
file(INSTALL DESTINATION "/home/wbk/dongbeidaxue/P2P_fast_try1026/P2P_fast/install" TYPE FILE FILES
    "/home/wbk/dongbeidaxue/P2P_fast_try1026/P2P_fast/build/catkin_generated/installspace/setup.sh"
    "/home/wbk/dongbeidaxue/P2P_fast_try1026/P2P_fast/build/catkin_generated/installspace/local_setup.sh"
    )
endif()

if("x${CMAKE_INSTALL_COMPONENT}x" STREQUAL "xUnspecifiedx" OR NOT CMAKE_INSTALL_COMPONENT)
  list(APPEND CMAKE_ABSOLUTE_DESTINATION_FILES
   "/home/wbk/dongbeidaxue/P2P_fast_try1026/P2P_fast/install/setup.zsh;/home/wbk/dongbeidaxue/P2P_fast_try1026/P2P_fast/install/local_setup.zsh")
  if(CMAKE_WARN_ON_ABSOLUTE_INSTALL_DESTINATION)
    message(WARNING "ABSOLUTE path INSTALL DESTINATION : ${CMAKE_ABSOLUTE_DESTINATION_FILES}")
  endif()
  if(CMAKE_ERROR_ON_ABSOLUTE_INSTALL_DESTINATION)
    message(FATAL_ERROR "ABSOLUTE path INSTALL DESTINATION forbidden (by caller): ${CMAKE_ABSOLUTE_DESTINATION_FILES}")
  endif()
file(INSTALL DESTINATION "/home/wbk/dongbeidaxue/P2P_fast_try1026/P2P_fast/install" TYPE FILE FILES
    "/home/wbk/dongbeidaxue/P2P_fast_try1026/P2P_fast/build/catkin_generated/installspace/setup.zsh"
    "/home/wbk/dongbeidaxue/P2P_fast_try1026/P2P_fast/build/catkin_generated/installspace/local_setup.zsh"
    )
endif()

if("x${CMAKE_INSTALL_COMPONENT}x" STREQUAL "xUnspecifiedx" OR NOT CMAKE_INSTALL_COMPONENT)
  list(APPEND CMAKE_ABSOLUTE_DESTINATION_FILES
   "/home/wbk/dongbeidaxue/P2P_fast_try1026/P2P_fast/install/.rosinstall")
  if(CMAKE_WARN_ON_ABSOLUTE_INSTALL_DESTINATION)
    message(WARNING "ABSOLUTE path INSTALL DESTINATION : ${CMAKE_ABSOLUTE_DESTINATION_FILES}")
  endif()
  if(CMAKE_ERROR_ON_ABSOLUTE_INSTALL_DESTINATION)
    message(FATAL_ERROR "ABSOLUTE path INSTALL DESTINATION forbidden (by caller): ${CMAKE_ABSOLUTE_DESTINATION_FILES}")
  endif()
file(INSTALL DESTINATION "/home/wbk/dongbeidaxue/P2P_fast_try1026/P2P_fast/install" TYPE FILE FILES "/home/wbk/dongbeidaxue/P2P_fast_try1026/P2P_fast/build/catkin_generated/installspace/.rosinstall")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for each subdirectory.
  include("/home/wbk/dongbeidaxue/P2P_fast_try1026/P2P_fast/build/gtest/cmake_install.cmake")
  include("/home/wbk/dongbeidaxue/P2P_fast_try1026/P2P_fast/build/perception/src/obj_msgs/cmake_install.cmake")
  include("/home/wbk/dongbeidaxue/P2P_fast_try1026/P2P_fast/build/msgs/src/perception/cmake_install.cmake")
  include("/home/wbk/dongbeidaxue/P2P_fast_try1026/P2P_fast/build/msgs/src/planning/cmake_install.cmake")
  include("/home/wbk/dongbeidaxue/P2P_fast_try1026/P2P_fast/build/planning/src/a_star/src/a_star/cmake_install.cmake")
  include("/home/wbk/dongbeidaxue/P2P_fast_try1026/P2P_fast/build/eskf/src/eskf/cmake_install.cmake")
  include("/home/wbk/dongbeidaxue/P2P_fast_try1026/P2P_fast/build/planning/src/hybrid_aStar/Hybrid_A_Star-main/cmake_install.cmake")
  include("/home/wbk/dongbeidaxue/P2P_fast_try1026/P2P_fast/build/perception/src/lane_line/cmake_install.cmake")
  include("/home/wbk/dongbeidaxue/P2P_fast_try1026/P2P_fast/build/planning/src/lattice/cmake_install.cmake")
  include("/home/wbk/dongbeidaxue/P2P_fast_try1026/P2P_fast/build/perception/src/object_detection/cmake_install.cmake")
  include("/home/wbk/dongbeidaxue/P2P_fast_try1026/P2P_fast/build/NDT_workspace/src/ndt_omp-master/cmake_install.cmake")
  include("/home/wbk/dongbeidaxue/P2P_fast_try1026/P2P_fast/build/perception/src/object_show/cmake_install.cmake")
  include("/home/wbk/dongbeidaxue/P2P_fast_try1026/P2P_fast/build/perception/src/object_tracking/cmake_install.cmake")
  include("/home/wbk/dongbeidaxue/P2P_fast_try1026/P2P_fast/build/planning/src/path1/path_optimization/cmake_install.cmake")
  include("/home/wbk/dongbeidaxue/P2P_fast_try1026/P2P_fast/build/planning/src/path1/planning/cmake_install.cmake")
  include("/home/wbk/dongbeidaxue/P2P_fast_try1026/P2P_fast/build/planning/src/path1/Record_Path/cmake_install.cmake")
  include("/home/wbk/dongbeidaxue/P2P_fast_try1026/P2P_fast/build/NDT_workspace/src/ugv_position/cmake_install.cmake")

endif()

if(CMAKE_INSTALL_COMPONENT)
  set(CMAKE_INSTALL_MANIFEST "install_manifest_${CMAKE_INSTALL_COMPONENT}.txt")
else()
  set(CMAKE_INSTALL_MANIFEST "install_manifest.txt")
endif()

string(REPLACE ";" "\n" CMAKE_INSTALL_MANIFEST_CONTENT
       "${CMAKE_INSTALL_MANIFEST_FILES}")
file(WRITE "/home/wbk/dongbeidaxue/P2P_fast_try1026/P2P_fast/build/${CMAKE_INSTALL_MANIFEST}"
     "${CMAKE_INSTALL_MANIFEST_CONTENT}")

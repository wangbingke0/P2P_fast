/*
 * @Author: error: error: git config user.name & please set dead value or install git && error: git config user.email & please set dead value or install git & please set dead value or install git
 * @Date: 2024-06-18 09:20:27
 * @LastEditors: error: error: git config user.name & please set dead value or install git && error: git config user.email & please set dead value or install git & please set dead value or install git
 * @LastEditTime: 2024-08-23 20:30:55
 * @FilePath: /src/perception/src/object_show/include/object_show.h
 * @Description: 
 * 
 * Copyright (c) 2024 by ${git_name_email}, All Rights Reserved. 
 */
#ifndef __OBJECT_SHOW_H
#define __OBJECT_SHOW_H
#include <iostream>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "yaml-cpp/yaml.h"
#include <pthread.h>
#include <limits.h>
#include <cfloat>
#include <ros/ros.h>
#include <pcl_ros/point_cloud.h>
#include <message_filters/subscriber.h>
#include <sensor_msgs/PointCloud2.h>
#include <vector>
#include <cmath>
#include <pcl_conversions/pcl_conversions.h>
#include <pcl/point_cloud.h>
#include <pcl/point_types.h>
#include <pcl_conversions/pcl_conversions.h>
#include <pcl_ros/transforms.h>
#include <pcl/filters/voxel_grid.h>
#include <pcl/filters/extract_indices.h>
#include <geometry_msgs/Pose2D.h>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <Eigen/Dense>
#include <Eigen/Eigen>
#include <visualization_msgs/MarkerArray.h>
#include <std_msgs/Float32MultiArray.h>
#include <pcl/common/transforms.h>
#include "obj_msgs/ObstacleList.h"
#include <Eigen/Dense>
#include <obj_msgs/Obstacle.h>
#include <obj_msgs/ObstacleList.h>
#include <obj_msgs/Point3d.h>
#include <planning_msgs/car_info.h>
#include <tf2/LinearMath/Quaternion.h>

extern pcl::PointCloud<pcl::PointXYZI>::Ptr obj_watch(new pcl::PointCloud<pcl::PointXYZI>); // 障碍物观测
extern pcl::PointCloud<pcl::PointXYZI>::Ptr obj_watch_total(new pcl::PointCloud<pcl::PointXYZI>); // 障碍物观测

extern obj_msgs::ObstacleList::Ptr obj_local(new obj_msgs::ObstacleList);

float vehicle_speed=0.0;
float vehicle_yaw;

ros::Publisher pub_obj;
ros::Publisher marker_pub;
ros::Publisher object_detection_local;
ros::Publisher pub_vision_pointCloud;

Eigen::Matrix4f Car_Matrix;

void object_show_Callback(const obj_msgs::ObstacleList::ConstPtr msg);
void car_info_Callback(const planning_msgs::car_info::ConstPtr &car_info);
void vision_pointCloud_Callback(const sensor_msgs::PointCloud2ConstPtr& cloud_msg);

#endif
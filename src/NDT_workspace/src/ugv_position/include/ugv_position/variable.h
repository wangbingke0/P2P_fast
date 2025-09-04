/*
 * @Author: sinax
 * @Date: 2023-03-24 08:53:32
 * @LastEditors: sinax
 * @LastEditTime: 2023-09-25 15:14:16
 * @FilePath: /ugv20230909/include/variable.h
 * @Description: 
 * 
 */
#ifndef VARIABLE_H
#define VARIABLE_H

#include <ros/ros.h>
#include <pcl/point_cloud.h>
#include <pcl/point_types.h>
#include <iostream>
enum State_type
{
    ST_INSPECTION = 0,
    ST_AUTOCHARGE = 1,
    ST_CHOOSEPOINT = 2,
    ST_INITALIZED = 3,
    ST_AVOID_OBSTACLES = 4,
    ST_CAR_ROTATE = 5,
    ST_BACKWARD = 6,
    ST_ANALOG = 7
};

struct location_posture
{
    pcl::PointXYZI car_pos;
    double roll;
    double pitch;
    double yaw;
    double fitness_score;
    Eigen::Matrix4f transfer_matrix;
};

struct ugv_stop_node // 巡检点
{
    Eigen::Vector2d inspection_point;
    double plot_yaw;
    int inspection_time;
    // int azimuth = 0;
    // int elevation = 0;
    // int absolutezoom = 0;
    float azimuth = 0;
    float elevation = 0;
    float absolutezoom = 0;
    int zoomfocus=20000;
    double inspection_area_min_x;
    double inspection_area_max_x;
    double inspection_area_min_y;
    double inspection_area_max_y;
    int next_index;
    int speed_limit; // ??
    int sound_detect_enable; // ??????
    int reset_slam;
    double boundary_offset;
    float temperature_limit;
    int light_status;
    int narrow_path;
};

#endif

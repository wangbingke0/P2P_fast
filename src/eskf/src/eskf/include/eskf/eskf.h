#ifndef __ESKF__H
#define __ESKF__H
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
#include <message_filters/subscriber.h>
#include <sensor_msgs/PointCloud2.h>
#include <vector>
#include <cmath>
#include <pcl_conversions/pcl_conversions.h>
#include <pcl/point_cloud.h>
#include <pcl/point_types.h>
#include <geometry_msgs/Pose2D.h>
#include <fstream>
#include <sstream>
#include <ros/package.h>
#include <sensor_msgs/Imu.h>
#include "Pose2Dstamped.h"

using namespace std;
struct ImuData {
    double timestamp;      // In second.

    Eigen::Vector3d acc;   // Acceleration in m/s^2
    Eigen::Vector3d gyro;  // Angular velocity in radian/s.
};

struct NdtPositionData {
    double timestamp;     // In second.
    
    Eigen::Vector3d ndt_data;
    Eigen::Matrix3d cov;  // Covariance in m^2. //协方差
};
using NdtPositionDataPtr = std::shared_ptr<NdtPositionData>;

using ImuDataPtr = std::shared_ptr<ImuData>;
struct State {
    double timestamp;
    geometry_msgs::Pose2D ndt_data;
    Eigen::Vector3d G_p_I;     // The original point of the IMU frame in the Global frame.//全局帧中IMU帧的原点。 
    Eigen::Vector3d G_v_I;     // The velocity original point of the IMU frame in the Global frame.//IMU帧在全局帧中的速度原点。
    Eigen::Matrix3d G_R_I;     // The rotation from the IMU frame to the Global frame.//从IMU帧到全局帧的旋转。 
    Eigen::Vector3d acc_bias;  // The bias of the acceleration sensor.//加速度传感器的偏置。
    Eigen::Vector3d gyro_bias; // The bias of the gyroscope sensor.//陀螺仪传感器的偏置。 

    // Covariance.
    Eigen::Matrix<double, 15, 15> cov;

    // The imu data.
    ImuDataPtr imu_data_ptr; 
};

constexpr int kImuDataBufferLength = 100;
constexpr int kAccStdLimit         = 3.;
constexpr double kDegreeToRadian = M_PI / 180.;
constexpr double kRadianToDegree = 180. / M_PI;

Eigen::Vector3d init_pose;

State state_;
double acc_noise_;
double gyro_noise_;
double acc_bias_noise_;
double gyro_bias_noise_;
Eigen::Vector3d gravity_(0,0,9.81007);
Eigen::Vector3d I_p_ndt_;
std::deque<ImuDataPtr> imu_buffer_;
std_msgs::Header point_cloud_header_;
pcl::PointCloud<pcl::PointXYZI>::Ptr trajectory(new pcl::PointCloud<pcl::PointXYZI>);
class ImuNDTLocalization 
{
public:

    ros::Subscriber imu_sub_;
    ros::Subscriber ndt_sub_;
    ros::Publisher pos_pub;
    ImuNDTLocalization(ros::NodeHandle& nh);
    //~ImuNDTLocalization();
    void AddImuData(const ImuDataPtr imu_data_ptr);
    bool AddNdtPositionData(const NdtPositionDataPtr ndt_data_ptr, State* state);
    bool ComputeG_R_IFromImuData(Eigen::Matrix3d* G_R_I);
    void ImuCallback(const sensor_msgs::ImuConstPtr& imu_msg_ptr);
    void NDTCallback(const play_path::Pose2Dstamped pose);
    Eigen::Matrix3d GetSkewMatrix(const Eigen::Vector3d& v);
    void imuPredict(const ImuDataPtr last_imu, const ImuDataPtr cur_imu, State* state);
    void UpdateState(NdtPositionDataPtr ndt_data_ptr, State* state);
    void pub_cloud(pcl::PointCloud<pcl::PointXYZI>::Ptr in_cloud, ros::Publisher Publisher);
};


#endif
#ifndef __LANELINE__H
#define __LANELINE__H
#include <iostream>
#include <fstream>
#include <sstream>
#include <thread>
#include <ros/ros.h>
#include <pcl_ros/point_cloud.h>
#include <pcl/point_types.h>
#include <message_filters/subscriber.h>
#include <sensor_msgs/PointCloud2.h>
#include <ros/package.h>
#include "yaml-cpp/yaml.h"
#include <planning_msgs/car_info.h>
using namespace std;

// static std::string FILE_NAME;// 文件名称
class Laneline_pub
{
public:
    fstream file_;
    int Argc;
    string FILE_NAME;
    pcl::PointXYZI car_pos;
    double roadPoint[4][2] = { {0, 0}, {0, 0}, {0, 0}, {0, 0}};
    vector<pcl::PointCloud<pcl::PointXYZI>::Ptr> laneline_total;
   
    ros::Publisher laneline_pub;
    ros::Subscriber car_info_sub;
    void startThread(std::string FILE_NAME);
    void record_linePoint(string file);
    void threadRecord_linePoint(string file);
    void read_linePoint(string file);
    void add_laneline(int id1,int id2,bool id2show,pcl::PointCloud<pcl::PointXYZI>::Ptr laneline_show);
    void find_nearestlaneline(int &id1,int &id2,bool &id2show);
    void callBack_Pos(const planning_msgs::car_info::ConstPtr &car_pose);
    void pub_cloud(pcl::PointCloud<pcl::PointXYZI>::Ptr in_cloud, ros::Publisher Publisher);
    Laneline_pub(ros::NodeHandle &nh,int argc);
    ~Laneline_pub();
};



#endif
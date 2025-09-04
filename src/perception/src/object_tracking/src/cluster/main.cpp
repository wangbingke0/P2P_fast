//base on pingjia3,code adjust

#include <ros/ros.h>

#include <sensor_msgs/point_cloud_conversion.h>
#include <sensor_msgs/PointCloud2.h>
#include "sensor_msgs/Imu.h"
#include <visualization_msgs/Marker.h>
#include <visualization_msgs/MarkerArray.h>
// PCL specific includes
#include <pcl/io/pcd_io.h>
#include <pcl_conversions/pcl_conversions.h>
#include <pcl/point_cloud.h>
#include <pcl/point_types.h>
#include <pcl/common/transforms.h>
#include <pcl_ros/transforms.h>
#include "pcl_ros/impl/transforms.hpp"
#include <pcl/filters/extract_indices.h>
#include <vector>
#include <iostream>
#include <math.h>

#include <nav_msgs/Odometry.h>
#include <tf/transform_broadcaster.h>
#include <tf/transform_listener.h>
#include "tf/transform_datatypes.h"
#include <tf2/LinearMath/Quaternion.h>
#include <tf2_ros/transform_broadcaster.h>
// #include <tf2_ros/buffer.h>
// #include <tf2/transform_datatypes.h>
// #include <tf2_sensor_msgs/tf2_sensor_msgs.h>
#include <utility>
#include <nav_msgs/OccupancyGrid.h>
#include <message_filters/subscriber.h>  
#include <message_filters/time_synchronizer.h>  
#include <message_filters/sync_policies/approximate_time.h>

#include <planning_msgs/ObstacleList_tracking.h>  // 没有这个文件？
#include "std_msgs/Float32MultiArray.h"
#include "component_clustering.h"
#include "box_fitting.h"
#include <ros/package.h>
#include "yaml-cpp/yaml.h"
using namespace std;
using namespace Eigen;
using namespace pcl;
using namespace message_filters;

const std::string RED = "\033[31m";//红色
const std::string RESET = "\033[0m";

string topic;
ros::Publisher pub;
ros::Publisher pub_map;
ros::Publisher vis_pub;

ros::Publisher g_costmap_pub;

ros::Publisher obs_pub;

ros::Publisher marker_array_pub_;

Eigen::Matrix4f car_matrix;
pcl::PointCloud<pcl::PointXYZ>::Ptr output_map(new pcl::PointCloud<pcl::PointXYZ>);

void clip_above(double clip_height, double z_remove_height, const pcl::PointCloud<pcl::PointXYZ>::Ptr in,
                             const pcl::PointCloud<pcl::PointXYZ>::Ptr out)
{
    pcl::ExtractIndices<pcl::PointXYZ> cliper;
    cliper.setInputCloud(in);
    pcl::PointIndices indices;
#pragma omp for
    for (size_t i = 0; i < in->points.size(); i++)
    {
        if (in->points[i].z > clip_height||in->points[i].z < z_remove_height)
        {
            indices.indices.push_back(i);
        }
    }
    cliper.setIndices(boost::make_shared<pcl::PointIndices>(indices));
    cliper.setNegative(true); //ture to remove the indices
    cliper.filter(*out);

}

void map_cluster()
{
  cout<<"地图聚类开始"<<endl;
  pcl::PointCloud<pcl::PointXYZ>::Ptr map (new pcl::PointCloud<pcl::PointXYZ>);
  std::string ugv_path = ros::package::getPath("ugv_position");
  std::string object_track_path = ros::package::getPath("object_tracking");
  std::string yaml_path1 =ugv_path+"/config.yaml";
  YAML::Node config_path = YAML::LoadFile(yaml_path1);
  //加载地图
  std::string pcd_path = ugv_path+"/"+config_path["OBSTACLE_PCD_PATH"].as<std::string>();
  //加载txt文件
  std::string map_cluster_flie = object_track_path+"/file/map_cluster.txt";
  cout<<"path::"<<pcd_path<<endl;
  pcl::io::loadPCDFile(pcd_path, *output_map);
  
  // clip_above(0.5,-0.6, map, output_map);
  int numCluster = 0;
  float min_x_temp = std::numeric_limits<float>::max();
  float min_y_temp = std::numeric_limits<float>::max();
  float max_x_temp = -std::numeric_limits<float>::max();
  float max_y_temp = -std::numeric_limits<float>::max();

  for(int i=0; i<output_map->points.size(); i++)//i小于地图点云数量进行循环
  {
        if(output_map->points[i].x<min_x_temp)//遍历出地图上点的最小x坐标
        {
          min_x_temp=output_map->points[i].x;
        }
          if(output_map->points[i].y<min_y_temp)//遍历出地图上点的最小y坐标
        {
          min_y_temp=output_map->points[i].y;
        }
        if(output_map->points[i].x>max_x_temp)//遍历出地图上点的最大x坐标
        {
          max_x_temp=output_map->points[i].x;
        }
          if(output_map->points[i].y>max_y_temp)//遍历出地图上点的最大y坐标
        {
          max_y_temp=output_map->points[i].y;
        }
  }

  min_x = floor(min_x_temp/grid_size);
  min_y = floor(min_y_temp/grid_size);
  max_x = floor(max_x_temp/grid_size);
  max_y = floor(max_y_temp/grid_size);
  cout <<"min_x min_y max_x max_y:"<<min_x<<" "<<min_y<<" "<<max_x<<" "<<max_y<<endl;
  numGrid_x = max_x - min_x;
  numGrid_y = max_y - min_y;
  setMin_x(min_x);
  setMin_y(min_y);
  setMax_x(max_x);
  setMax_y(max_y);
  setNumGrid_x(numGrid_x);
  setNumGrid_y(numGrid_y);
  std::vector<std::vector<int>> cartesianData(numGrid_x, std::vector<int>(numGrid_y, 0));
  componentClustering(output_map, cartesianData, numCluster);

  //       for (size_t i = 0; i < numGrid_x; ++i) {  
  //   for (size_t j = 0; j < numGrid_y; ++j) {  
  //       // 使用setw设置宽度，并输出元素  
  //       if (cartesianData[i][j])
  //       {
  //         std::cout << RED<< std::setw(2) << cartesianData[i][j]<< RESET;  
  //       }else{
  //         std::cout << std::setw(2) << cartesianData[i][j];  
  //       }   
  //   }  
  //   std::cout << std::endl; // 换行  
  // }
  visualization_msgs::MarkerArray ma;  //实体框
  planning_msgs::ObstacleList_tracking ObstacleList;
  vector<PointCloud<PointXYZ>> bBoxes = boxFitting(output_map, cartesianData, numCluster,ma,ObstacleList,car_matrix);  
  
  fstream file_;
  cout<<"创建的地图障碍物个数："<<ObstacleList.obstacle.size()<<endl;
  file_.open(map_cluster_flie,ios::trunc|ios::in|ios::out);
  for(int i = 0;i<ObstacleList.obstacle.size();i++)
  {
    file_<<ObstacleList.obstacle[i].x1<<" "<<ObstacleList.obstacle[i].y1<<" "
         <<ObstacleList.obstacle[i].x2<<" "<<ObstacleList.obstacle[i].y2<<" "
         <<ObstacleList.obstacle[i].x3<<" "<<ObstacleList.obstacle[i].y3<<" "
         <<ObstacleList.obstacle[i].x4<<" "<<ObstacleList.obstacle[i].y4<<" "<<ObstacleList.obstacle[i].maxZ<<endl;

  }
  cout<<"地图障碍物信息保存成功"<<endl;
}

void car_matrix_cb(const std_msgs::Float32MultiArrayConstPtr &array)
{
  for(int i = 0; i < car_matrix.rows(); ++i) 
  {
    for (int j = 0; j < car_matrix.cols(); ++j)
    {
      car_matrix(i, j) = array->data[i * 4 + j];
    }
  }

}
// 回调函数
void  cloud_cb (const sensor_msgs::PointCloud2ConstPtr& input){  // f非地面数据

  PointCloud<pcl::PointXYZ>::Ptr none_ground_cloud (new pcl::PointCloud<pcl::PointXYZ> ());

  // Convert from ros msg to PCL::PointCloud data type
  fromROSMsg (*input, *none_ground_cloud);  // 转为PCL数据格式PCL::PointCloud
  // pcl::transformPointCloud (*none_ground_cloud, *none_ground_cloud, car_matrix.inverse());

  //start processing pcl::pointcloud 开始处理 pcl::pointcloud数据

  int numCluster = 0; // global variable  聚类ID数量？
  ros::Time start = ros::Time::now();
  // array<array<int, numGrid>, numGrid> cartesianData{};  // 笛卡尔坐标数据，二维网格？
  min_x = -60;
  min_y = -60;
  max_x = 60;
  max_y = 60;
  numGrid_x = max_x - min_x;
  numGrid_y = max_y - min_y;
  std::vector<std::vector<int>> cartesianData(numGrid_x, std::vector<int>(numGrid_y, 0));
  componentClustering(none_ground_cloud, cartesianData, numCluster);  // Source: /src/cluster/component_clustering.cpp

  cout << "初始聚类ID数量numCluster is "<<numCluster<<endl; // 聚类的数量
    // const int width = 2; // 根据需要设置宽度  
    // std::cout << std::left; // 左对齐（如果需要右对齐，则使用std::right）  
    // // 打印二维数组  
    // for (size_t i = 0; i < numGrid_x; ++i) {  
    //     for (size_t j = 0; j < numGrid_y; ++j) {  
    //         // 使用setw设置宽度，并输出元素  
    //         std::cout << std::setw(width) << cartesianData[i][j];  
    //     }  
    //     std::cout << std::endl; // 换行  
    // }  
  // for visualization
  PointCloud<pcl::PointXYZ>::Ptr clusteredCloud (new pcl::PointCloud<pcl::PointXYZ>);
//  PointCloud<pcl::PointXYZRGB>::Ptr clusteredCloud (new pcl::PointCloud<pcl::PointXYZRGB>);
  
  makeClusteredCloud(none_ground_cloud, cartesianData, clusteredCloud);  // 聚类  输出聚类后的点云（已经栅格化了）    Source: /src/cluster/component_clustering.cpp

  pcl::transformPointCloud (*clusteredCloud, *clusteredCloud, car_matrix);

  // Convert from PCL::PointCloud to ROS data type
  clusteredCloud->header.frame_id = none_ground_cloud->header.frame_id; // add "velo_link"
  sensor_msgs::PointCloud2 output;
  toROSMsg(*clusteredCloud, output);  // 转为Msg

  pub.publish(output);  // 发布者
  output_map->header.frame_id = none_ground_cloud->header.frame_id; 
  sensor_msgs::PointCloud2 output1;
  toROSMsg(*output_map, output1);  // 转为Msg

  pub_map.publish(output1);  // 发布者

  visualization_msgs::MarkerArray ma;  //实体框
  planning_msgs::ObstacleList_tracking ObstacleList;
  vector<PointCloud<PointXYZ>> bBoxes = boxFitting(none_ground_cloud, cartesianData, numCluster,ma,ObstacleList,car_matrix);  // bBoxes---- 实体边界框集合 多少个边界框  初始聚类ID数量numCluster
  ros::Time end = ros::Time::now();
  ros::Duration duration = end - start;
  // std::cout << "代码运行时间: " << duration << " 秒" << std::endl;
//   object_tracking::trackbox boxArray; // boxArray--候选框8个坐标数组 的 数组  msg格式：object_tracking/msg/trackbox.msg
    ObstacleList.header = input->header;
    // cout<<"input->header： "<<input->header.stamp<<endl;
    ObstacleList.num = ObstacleList.obstacle.size();
    obs_pub.publish(ObstacleList);

  // cout << "boxArray is " << boxArray<< endl;  // bBoxes
  // cout << "size of bBoxes is " << bBoxes.size() << endl;  //bBoxes边界框的数量 size of bBoxes is 2
  // cout << "size of marker is " << ma.markers.size() << endl; // marker数量 size of marker is 2
  //marker_array_pub_.publish(ma);   // 发布者

// *********************************************bBoxes visualization***************************************

  // visualization_msgs::Marker line_list; //将候选框8个点连线
  // line_list.header.frame_id = "car";   // 定义frame_id (rviz需要设置世界坐标系为velodyne)
  // line_list.header.stamp = input->header.stamp;
  // line_list.ns =  "boxes";
  // line_list.id = 0;
  // line_list.action = visualization_msgs::Marker::ADD;
  // line_list.type = visualization_msgs::Marker::LINE_LIST; //线条序列
  // line_list.pose.orientation.w = 1.0;
  // line_list.pose.orientation.x = 0.0;
  // line_list.pose.orientation.y = 0.0;
  // line_list.pose.orientation.z = 0.0;
  // //LINE_LIST markers use only the x component of scale, for the line width  仅将比例的x分量用于线宽
  // line_list.scale.x = 0.1;
  // // Points are green
  
  // line_list.color.g = 1.0f;
  // line_list.color.a = 1.0;

  // int id = 0;string ids;
  // for(int objectI = 0; objectI < bBoxes.size(); objectI ++){  // 多少个边界框,循环几次
  //   for(int pointI = 0; pointI < 4; pointI++){ //内循环4次??
  //     assert((pointI+1)%4 < bBoxes[objectI].size());
  //     assert((pointI+4) < bBoxes[objectI].size());
  //     assert((pointI+1)%4+4 < bBoxes[objectI].size());
  //     id ++; ids = to_string(id);
  //     if (std::isnan(bBoxes[objectI][pointI].x)        ||std::isnan(bBoxes[objectI][pointI].y)||
  //         std::isnan(bBoxes[objectI][(pointI+1)%4].x)  ||std::isnan(bBoxes[objectI][(pointI+1)%4].y)||
  //         std::isnan(bBoxes[objectI][pointI+4].x)      ||std::isnan(bBoxes[objectI][pointI+4].y)||
  //         std::isnan(bBoxes[objectI][(pointI+1)%4+4].x)||std::isnan(bBoxes[objectI][(pointI+1)%4+4].y)) 
  //     {
  //       continue;
  //     }
  //     geometry_msgs::Point p;  // 定义p
  //     p.x = bBoxes[objectI][pointI].x;
  //     p.y = bBoxes[objectI][pointI].y;
  //     p.z = bBoxes[objectI][pointI].z;
  //     line_list.points.push_back(p);  // 给line_lists添加点!!!!
  //     p.x = bBoxes[objectI][(pointI+1)%4].x;  // 取余4
  //     p.y = bBoxes[objectI][(pointI+1)%4].y;
  //     p.z = bBoxes[objectI][(pointI+1)%4].z;
  //     line_list.points.push_back(p);

  //     p.x = bBoxes[objectI][pointI].x;
  //     p.y = bBoxes[objectI][pointI].y;
  //     p.z = bBoxes[objectI][pointI].z;
  //     line_list.points.push_back(p);
  //     p.x = bBoxes[objectI][pointI+4].x;// 加4?
  //     p.y = bBoxes[objectI][pointI+4].y;
  //     p.z = bBoxes[objectI][pointI+4].z;
  //     line_list.points.push_back(p);

  //     p.x = bBoxes[objectI][pointI+4].x;
  //     p.y = bBoxes[objectI][pointI+4].y;
  //     p.z = bBoxes[objectI][pointI+4].z;
  //     line_list.points.push_back(p);
  //     p.x = bBoxes[objectI][(pointI+1)%4+4].x;
  //     p.y = bBoxes[objectI][(pointI+1)%4+4].y;
  //     p.z = bBoxes[objectI][(pointI+1)%4+4].z;
  //     line_list.points.push_back(p);
  //   }
  // }

  // //line list end
  // vis_pub.publish(line_list);   //发布者  cluster_obs -- 对应话题名topic  visualization_marker
  /*************************bounding box visualizing end***************************************/

}


int main (int argc, char** argv){
  // Initialize ROS
  ros::init (argc, argv, "cluster");  // "cluster"--节点名
  ros::NodeHandle nh;
  // if(argc==1)
  // {
  //   topic = "/no_ground";
  // }else{
  //   topic = "map1";
  // }
  map_cluster();
  ros::Subscriber sub = nh.subscribe ("/no_ground", 160, cloud_cb);  //订阅者  none_ground_topic -- 话题topic名
  ros::Subscriber sub_matrix = nh.subscribe ("/car_matrix", 160, car_matrix_cb);
  // Create a ROS publisher for the output point cloud
  pub = nh.advertise<sensor_msgs::PointCloud2> ("output", 1);  //发布者  output -- 话题topic名
  pub_map = nh.advertise<sensor_msgs::PointCloud2> ("map_Astar", 1);
  vis_pub = nh.advertise<visualization_msgs::Marker>( "visualization_marker", 30 );  //发布者  visualization_marker -- 话题topic名
  marker_array_pub_ = nh.advertise<visualization_msgs::MarkerArray>("cluster_ma", 30);   //发布者  cluster_ma -- 话题topic名

  obs_pub = nh.advertise<planning_msgs::ObstacleList_tracking>("/ObstacleList_no_tf",30);   //发布者  track_box -- 话题topic名

  // Spin
  ros::spin ();
}
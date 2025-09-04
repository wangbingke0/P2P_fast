#include "object_show.h"

using namespace std;

void object_show_Callback(const obj_msgs::ObstacleList::ConstPtr obs_lists)
{
  *obj_local=*obs_lists;
  // cout<<"obs_lists"<<obs_lists->obstacles.size()<<endl;
  for (int i = 0; i < obs_lists->obstacles.size(); i++)
  {
    float x_middle=0;
    float y_middle=0;
    float z_middle=0;
    pcl::PointCloud<pcl::PointXYZI>::Ptr obj_watch(new pcl::PointCloud<pcl::PointXYZI>); // 障碍物观测
    for (int j = 0; j < 8; j++)
    {
      pcl::PointXYZI bound;
      bound.x=obs_lists->obstacles[i].bounding_boxs[j].x;
      bound.y=obs_lists->obstacles[i].bounding_boxs[j].y;
      bound.z=obs_lists->obstacles[i].bounding_boxs[j].z;
      // cout<<"xyz:"<<obj_local->obstacles[i].bounding_boxs[j].x<<","<<obj_local->obstacles[i].bounding_boxs[j].y<<","<<obj_local->obstacles[i].bounding_boxs[j].z<<endl;
      
      obj_watch->push_back(bound);
      obj_watch_total->push_back(bound);
    }
    pcl::transformPointCloud (*obj_watch, *obj_watch, Car_Matrix);
    for (int k = 0; k < 8; k++)
    {
      obj_local->obstacles[i].bounding_boxs[k].x=obj_watch->points[k].x;
      obj_local->obstacles[i].bounding_boxs[k].y=obj_watch->points[k].y;
      obj_local->obstacles[i].bounding_boxs[k].z=obj_watch->points[k].z;
      x_middle+=obj_watch->points[k].x;
      y_middle+=obj_watch->points[k].y;
      z_middle+=obj_watch->points[k].z;
    }
    
    
    obj_local->obstacles[i].vel.y=(obs_lists->obstacles[i].vel.x+vehicle_speed)*sin(vehicle_yaw)+obs_lists->obstacles[i].vel.y*sin(vehicle_yaw+1.57);
    
    obj_local->obstacles[i].vel.x=(obs_lists->obstacles[i].vel.x+vehicle_speed)*cos(vehicle_yaw)+obs_lists->obstacles[i].vel.y*cos(vehicle_yaw+1.57);
    // cout<<i<<" x_vel_o:"<<obs_lists->obstacles[i].vel.x<<" car_speed:"<<vehicle_speed<<" y_vel:"<<obs_lists->obstacles[i].vel.y<<" revise:"<< obj_local->obstacles[i].vel.x<<" ,"<<obj_local->obstacles[i].vel.y<<endl;
 
    // cout<<"vehicle_speed:"<<vehicle_speed<<" x_vel_a:"<<obj_local->obstacles[i].x_vel<<endl;
    visualization_msgs::Marker delete_marker;
    delete_marker.header.frame_id = "velodyne";
    delete_marker.ns = "velocity_arrows";
    delete_marker.id = i;
    delete_marker.action = visualization_msgs::Marker::DELETE;
    marker_pub.publish(delete_marker);


    visualization_msgs::Marker arrow_marker;
    arrow_marker.header.frame_id = "velodyne";
    arrow_marker.ns = "velocity_arrows";
    arrow_marker.id = i; // 为每个箭头分配唯一的ID，如果展示多个箭头需要递增
    arrow_marker.type = visualization_msgs::Marker::ARROW;
    arrow_marker.action = visualization_msgs::Marker::ADD;

    // cout<<"start.x:"<<start.x<<" ,start.y:"<<start.y<<" vel:"<<vel<<endl;
    // end.x = start.x+obs_lists->obstacles[i].x_vel;  // 线速度的x分量
    // end.y = start.y+obs_lists->obstacles[i].y_vel;
    // end.z = start.z;

    arrow_marker.points.resize(2);
    arrow_marker.points[0].x = x_middle/8;
    arrow_marker.points[0].y = y_middle/8;
    arrow_marker.points[1].x = x_middle/8 + obj_local->obstacles[i].vel.x; // 根据速度调整偏移量，可能需要缩放因子以适应视图
    arrow_marker.points[1].y = y_middle/8 + obj_local->obstacles[i].vel.y;
    // cout<<"ID:"<<arrow_marker.id<<" start:"<<arrow_marker.points[0].x <<","<<arrow_marker.points[0].y<<" end:"<<arrow_marker.points[1].x<<arrow_marker.points[1].y<<endl;


    // 设置箭头的颜色和透明度等属性

    arrow_marker.color.a = 1.0; // 不透明度

    arrow_marker.color.r = 1.0; // 红色

    arrow_marker.color.g = 0.0;

    arrow_marker.color.b = 0.0;
    arrow_marker.scale.x = 0.1; // 箭杆的宽度

    arrow_marker.scale.y = 0.2; // 箭头头部的宽度，相对于杆的长度，可能需要调整以获得满意效果
    // float yaw=atan2(obs_lists->obstacles[i].y_vel,obs_lists->obstacles[i].x_vel);
    // Eigen::Quaterniond q_eigen(Eigen::AngleAxisd(yaw, Eigen::Vector3d::UnitZ()));
    

    // // q.setRPY(0, 0, 0);  // Roll, Pitch, Yaw 都为零表示无旋转

    // marker.pose.orientation.x = q_eigen.x();
    // marker.pose.orientation.y = q_eigen.y();
    // marker.pose.orientation.z = q_eigen.z();
    // marker.pose.orientation.w = q_eigen.w();

    // marker_array.markers.push_back(marker);
    marker_pub.publish(arrow_marker);
    
  }

  pcl::transformPointCloud (*obj_watch_total, *obj_watch_total, Car_Matrix);

  object_detection_local.publish(obj_local);

  sensor_msgs::PointCloud2 ros_msgs;
  pcl::toROSMsg(*obj_watch_total, ros_msgs);
  ros_msgs.header.frame_id = "velodyne";
  pub_obj.publish(ros_msgs);
  obj_watch_total.reset(new pcl::PointCloud<pcl::PointXYZI>);
  obj_local.reset(new obj_msgs::ObstacleList);
}

void car_matrix_Callback(const std_msgs::Float32MultiArray::ConstPtr car_matrix)
{
   for (int i = 0; i < 4; ++i) {
            for (int j = 0; j < 4; ++j) {
                Car_Matrix(i, j) = car_matrix->data[i * 4 + j];
            }
        }
}

void car_info_Callback(const planning_msgs::car_info::ConstPtr &car_info)
{
  vehicle_speed=car_info->speed;
  vehicle_yaw=car_info->yaw;
}


void vision_pointCloud_Callback(const sensor_msgs::PointCloud2ConstPtr& cloud_msg)
{
  pcl::PointCloud<pcl::PointXYZ>::Ptr pcl_cloud(new pcl::PointCloud<pcl::PointXYZ>);
  pcl::fromROSMsg(*cloud_msg, *pcl_cloud);
  pcl::PointCloud<pcl::PointXYZ>::Ptr pcl_cloud_downsampled(new pcl::PointCloud<pcl::PointXYZ>);
  pcl::VoxelGrid<pcl::PointXYZ> sor;
  sor.setInputCloud(pcl_cloud);
  sor.setLeafSize(0.01f, 0.01f, 0.01f); // 设置体素网格的大小
  sor.filter(*pcl_cloud_downsampled); // 执行滤波处理

    // Filtering points based on height, width, and depth
  float max_height = -0.3; // Example: maximum height allowed
  float min_height = -0.72; // Example: maximum height allowed
  float max_width = 0.7;  // Example: maximum width allowed
  float max_depth = 2.8;  // Example: maximum depth allowed

  std::vector<int> indices;
  pcl::PointCloud<pcl::PointXYZ>::Ptr filtered_cloud(new pcl::PointCloud<pcl::PointXYZ>);
  for (size_t i = 0; i < pcl_cloud_downsampled->points.size(); ++i)
  {
    pcl::PointXYZ point = pcl_cloud_downsampled->points[i];
    if (fabs(point.x) <= max_depth && fabs(point.y) <= max_width && point.z <= max_height && point.z >= min_height)
    {
      filtered_cloud->points.push_back(point);
      indices.push_back(i);
    }
  }

  // Remove filtered points
  pcl::ExtractIndices<pcl::PointXYZ> extract;
  pcl::PointIndices::Ptr inliers(new pcl::PointIndices());
  inliers->indices = indices;
  extract.setInputCloud(pcl_cloud_downsampled);
  extract.setIndices(inliers);
  extract.setNegative(false);
  extract.filter(*filtered_cloud);


  // pcl::transformPointCloud (*filtered_cloud, *filtered_cloud, Car_Matrix);
  std::cout<<"origen_points_size:"<<pcl_cloud->points.size()<<" , filter_size:"<<filtered_cloud->points.size()<<std::endl;

  sensor_msgs::PointCloud2 ros_msgs;
  pcl::toROSMsg(*filtered_cloud, ros_msgs);
  ros_msgs.header.frame_id = "velodyne";
  pub_vision_pointCloud.publish(ros_msgs);
}


int main(int argc, char* argv[]) 
{
    ros::init(argc, argv, "object_show");
    ros::NodeHandle nh;
    ros::Subscriber sub_car_matrix = nh.subscribe("car_matrix", 100, car_matrix_Callback);
    ros::Subscriber sub_car_info = nh.subscribe("/car_info", 100, car_info_Callback);
    ros::Subscriber sub = nh.subscribe("object_detection", 100, object_show_Callback);
  //视觉点云订阅
    ros::Subscriber sub_vision_pointCloud = nh.subscribe("/zed/point_cloud", 100, vision_pointCloud_Callback);

    pub_obj = nh.advertise<sensor_msgs::PointCloud2>("object_detection_watch", 100);
  //视觉点云发布
    pub_vision_pointCloud = nh.advertise<sensor_msgs::PointCloud2>("vision_pointCloud", 100);

    object_detection_local = nh.advertise<obj_msgs::ObstacleList>("object_detection_local", 100);
    marker_pub = nh.advertise<visualization_msgs::Marker>("visualization_marker_c", 10);

    ros::spin();
    return 0;
}
/*************************************
 * 文件名：ugv_position.cpp
 * 创建人：东北大学-UGV
 * 描 述：NDT
 * 日 期：2024.1.12
 * 版 本：1.0.0
 *************************************/
#include <ros/ros.h>
#include <string.h>
#include "std_msgs/String.h"
#include <sensor_msgs/Imu.h>
#include <sensor_msgs/NavSatFix.h>
#include <tf/transform_broadcaster.h>
#include <pcl/io/pcd_io.h>
#include <pcl/registration/ndt.h>//NDT配准类对应头文件
#include <pcl/visualization/pcl_visualizer.h>//可视化头文件
#include <boost/thread/thread.hpp>//多线程相关头文件
#include <pcl_conversions/pcl_conversions.h>
#include <pcl/point_types.h>
#include <pcl/conversions.h>
#include <pcl_ros/transforms.h>
#include <pcl/filters/extract_indices.h>
#include <sensor_msgs/PointCloud2.h>
#include <iostream>              //标准C++库中的输入输出的头文件
#include <pcl/visualization/cloud_viewer.h>  //点类型相关定义
#include "stdlib.h"
#include <pcl_ros/point_cloud.h>
#include <pcl/point_cloud.h>
#include <tf/transform_listener.h>
#include <pcl/filters/voxel_grid.h>
#include <pcl/filters/crop_box.h>
#include <pcl/filters/passthrough.h>
#include <eigen3/Eigen/Core>
#include <eigen3/Eigen/Dense>
#include <tf/transform_datatypes.h>
#include <nav_msgs/Odometry.h>
#include <nav_msgs/Path.h>
#include <pcl/filters/filter.h>
#include <sstream>
#include <fstream>
#include <string>
#include <chrono>
#include <std_msgs/Float32.h>
#include <std_msgs/String.h>
#include <std_msgs/Bool.h>
//#include <velodyne_pointcloud/point_types.h>
//#include <velodyne_pointcloud/rawdata.h>
#include <geometry_msgs/TwistStamped.h>
#include <geometry_msgs/PointStamped.h>
#include <geometry_msgs/PoseWithCovarianceStamped.h>
#include <geometry_msgs/Pose2D.h>
#include <planning_msgs/car_info.h>

#include <tf/tf.h>
#include <thread>
#include <pcl/io/io.h>
#include <pcl/registration/icp.h>
#include <pcl/filters/approximate_voxel_grid.h>
#include <vector>
#include <list>
#include <jsk_recognition_msgs/BoundingBox.h>
#include <jsk_recognition_msgs/BoundingBoxArray.h>
#include <pcl/segmentation/sac_segmentation.h>
#include <pcl/segmentation/extract_clusters.h>
#include <pcl/segmentation/conditional_euclidean_clustering.h>
#include <tf/transform_listener.h>
#include <pcl_ros/impl/transforms.hpp>
#include <sensor_msgs/point_cloud_conversion.h>
#include <pcl/io/pcd_io.h>
#include <sensor_msgs/Imu.h>
#include <ugv_position/spline.h>
#include "ugv_position/sensorData.h"
#include <ros/package.h>
#include <pclomp/ndt_omp.h>
#include <std_msgs/Float32MultiArray.h> 
#include <ugv_position/variable.h>
#include "yaml-cpp/yaml.h"
using namespace std;

#define ugv_half_disgonal 0.0 // 无人车质心到无人车边缘最远距离
#define ugv_safe_dis 0.0      // 安全距离
#define wheeldistance 0.65

#define MIN_DISTANCE 0.6
#define max_distance_ 15
#define CLIP_HEIGHT 1.0
#define remove_z -0.6
#define SENSOR_HEIGHT 0.8
#define min_height_threshold_ 0.05
#define Length 4.0
#define Width 1.8
#define L 3.85
#define err 0.00
#define danger_distance 12

float k_path=0;

string global_link = "velodyne";
string car_link = "car";
//底层控制start
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <pthread.h>
#include <time.h>
#include <ctime>
#include <cstdio>
#include <mutex>
#define msleep(ms)  usleep((ms)*1000)
#define min(a,b)  (((a) < (b)) ? (a) : (b))
#define MAX_CHANNELS  4
#define CHECK_POINT  20
#define RX_WAIT_TIME  100
#define RX_BUFF_SIZE  20
#define RADIN_43 0.75  //43/180*PI


std::mutex mtx;               // 定义互斥锁

int obs_frame = 20;

ofstream outfile;//创建文件
ofstream outfile_path;//
fstream file;

std::string FILE_NAME;
std::string FILE_NAME1;
fstream file_;
sensor_msgs::Imu imu_data_whole;

using Eigen::JacobiSVD;
using Eigen::MatrixXf;
using Eigen::VectorXf;

bool point_cmp(pcl::PointXYZI a, pcl::PointXYZI b)
{   
    return a.z < b.z;
}

//发布路线
pcl::PointCloud<pcl::PointXYZI>::Ptr camera_data(new pcl::PointCloud<pcl::PointXYZI>);
pcl::PointCloud<pcl::PointXYZI>::Ptr camera_data_back(new pcl::PointCloud<pcl::PointXYZI>);
pcl::PointCloud<pcl::PointXYZI>::Ptr radar_date_past(new pcl::PointCloud<pcl::PointXYZI>);
pcl::PointCloud<pcl::PointXYZI>::Ptr radar_obj(new pcl::PointCloud<pcl::PointXYZI>);
pcl::PointCloud<pcl::PointXYZI>::Ptr radar_barrier(new pcl::PointCloud<pcl::PointXYZI>);
pcl::PointCloud<pcl::PointXYZI>::Ptr radar_barrier_watch(new pcl::PointCloud<pcl::PointXYZI>);
pcl::PointCloud<pcl::PointXYZI>::Ptr line_global(new pcl::PointCloud<pcl::PointXYZI>);
pcl::PointCloud<pcl::PointXYZI>::Ptr line_global_(new pcl::PointCloud<pcl::PointXYZI>);
pcl::PointCloud<pcl::PointXYZI>::Ptr line_global_watch(new pcl::PointCloud<pcl::PointXYZI>);
pcl::PointCloud<pcl::PointXYZI>::Ptr line_global_watch_(new pcl::PointCloud<pcl::PointXYZI>);
pcl::PointCloud<pcl::PointXYZI>::Ptr line_record_sp(new pcl::PointCloud<pcl::PointXYZI>);
pcl::PointCloud<pcl::PointXYZI>::Ptr predict_danger_zone_l(new pcl::PointCloud<pcl::PointXYZI>);
pcl::PointCloud<pcl::PointXYZI>::Ptr predict_danger_zone_r(new pcl::PointCloud<pcl::PointXYZI>);
pcl::PointCloud<pcl::PointXYZI>::Ptr global_path(new pcl::PointCloud<pcl::PointXYZI>);//此处设置了z为0的点，方便rviz观察
pcl::PointCloud<pcl::PointXYZI>::Ptr set_line_point(new pcl::PointCloud<pcl::PointXYZI>); //选点
pcl::PointCloud<pcl::PointXYZI>::Ptr inflection_point(new pcl::PointCloud<pcl::PointXYZI>); //拐点

location_posture car_position_posture;
pcl::PointXYZI car_position_posture1;
float L1 = 1.15;
class ugv_position
{
  private:
    ros::NodeHandle nh;
    std_msgs::Header point_cloud_header_;
    ros::Subscriber sub_points, sub_Goal, sub_Start, sub_IMU ,sub_localization,sub_predict_l,sub_predict_r,sub_line_record, sub_radar,
                    sub_camera,sub_camera_back;
    ros::Publisher pub_map, pub_current_car, pub_bounding_boxs, pub_matching_points, pub_path_Astar, pub_obj_bound_map ,pub_obj_bound_new, pub_path_node,
                   pub_node, pub_min_dis_points, pub_centroid_points, pub_predicted_trajectory, pub_global_path, pub_sj,pub_car_position_posture, 
                   pub_radar_barrier_watch , pub_no_ground, pub_car_matrix, 
                   pub_car_outline_cloud, pub_stop_flag,line_pub,pub_best_path,pub_inflection_point,pub_danger_zone,pub_line,pub_radar_predict,pub_radar_barrier;
    tf::TransformListener *tf_listener;

    pcl::PointCloud<pcl::PointXYZI>::Ptr map_final;
    pcl::PointCloud<pcl::PointXYZI>::Ptr map_Astar;

    pcl::PointCloud<pcl::PointXYZI>::Ptr trajectory;
        
    std::vector<std::vector<int>> maze;

    pcl::PointCloud<pcl::PointXYZI>::Ptr path_Astar;
    pcl::PointCloud<pcl::PointXYZI>::Ptr grid_line;
    pcl::PointCloud<pcl::PointXYZI>::Ptr bound_new;
    pcl::PointCloud<pcl::PointXYZI>::Ptr bound_map;
    pcl::PointCloud<pcl::PointXYZI>::Ptr centroid_before;
    pcl::PointXYZI goal_point;
    pcl::PointXYZI initial_point;
    
    std::vector<pcl::PointIndices> local_indices;
    std::vector<double> h, vec_derta_d, s;

    int num_seg_ = 1;
    int num_iter_ = 3;
    int num_lpr_ = 20;
    double th_seeds_ = 0.05;
    double th_dist_ = 0.05;

    double obstacle_detection_angle = 60 * M_PI / 180;
    double collision_detection_radius_for_dynamic_barrier = 6.0;
    // Model parameter for ground plane fitting
    // The ground plane model is: ax+by+cz+d=0
    // Here normal:=[a,b,c], d=d
    // th_dist_d_ = threshold_dist - d
    float d_, th_dist_d_;
    MatrixXf normal_;
   

    int LOCK_setgoal=0, LOCK_setstart=0, LOCK_global_path=0, socket_fd, LOCK_trajectory=0;
    double grid_L, map_range_min_x, map_range_min_y, map_range_max_x, map_range_max_y;
    ros::Time time_1, time_2;
    tk::spline s1;
    tk::spline s2;
    //double sj = 0, d0_1;
    //int g_1=0, T_set=5, index_start=0;
    int index_start=0;
    int grid_num_x, grid_num_y;
    //std::shared_ptr<TrajectoryRecorder_pub> path_player = std::make_shared<TrajectoryRecorder_pub>();
    

    pcl::PointCloud<pcl::PointXYZI>::Ptr path_Astar_node;
    pcl::PointCloud<pcl::PointXYZI>::Ptr node;
    pcl::PointCloud<pcl::PointXYZI>::Ptr line;
    pcl::PointCloud<pcl::PointXYZI>::Ptr line_watch;
    pcl::PointCloud<pcl::PointXYZI>::Ptr spiral_node;

    struct Detected_Obj
    {
        // jsk_recognition_msgs::BoundingBox bounding_box_;
        pcl::PointXYZI dimensions;
        pcl::PointXYZI min_point_;
        pcl::PointXYZI max_point_;
        pcl::PointXYZI centroid_;
        pcl::PointXYZI nearest_point;
        float nearest_distance;
        pcl::PointXYZI leftmost_point;
        pcl::PointXYZI rightmost_point;
        pcl::PointCloud<pcl::PointXYZI>::Ptr between_left_right;
        float leftmost_point_angle;
        float rightmost_point_angle;
        // pcl::PointCloud<pcl::PointXYZI>::Ptr all_points;
        int is_fixed_obj;
        Detected_Obj()
        {
            pcl::PointCloud<pcl::PointXYZI>::Ptr temp(new pcl::PointCloud<pcl::PointXYZI>);
            between_left_right = temp;
        }
    };

    struct PointXYZIRTColor
     {
       pcl::PointXYZI point;
       float radius; //cylindric coords on XY Plane
       float theta;  //angle deg on XY plane
       size_t radial_div;     //index of the radial divsion to which this point belongs to
       size_t concentric_div; //index of the concentric division to which this points belongs to
       size_t original_index; //index of this point in the source pointcloud
     };
    typedef std::vector<PointXYZIRTColor> PointCloudXYZIRTColor;
    size_t radial_dividers_num_;
    size_t concentric_dividers_num_;

    
    planning_msgs::car_info car_position_posture_2d;
    //nav_msgs::Path car_path_;
    struct PointXYZIR
    {
    PCL_ADD_POINT4D;                // quad-word XYZ
    float intensity;                ///< laser intensity reading
    uint16_t ring;                  ///< laser ring number
    EIGEN_MAKE_ALIGNED_OPERATOR_NEW // ensure proper alignment
    } EIGEN_ALIGN16;

  public:
      ugv_position()
      {
        
        sub_points = nh.subscribe("/velodyne_points", 10, &ugv_position::scancallback, this);
        sub_Goal = nh.subscribe("/move_base_simple/goal", 1, &ugv_position::Goalcallback, this);
        sub_Start = nh.subscribe("/initialpose", 1, &ugv_position::Startcallback, this);
         //sub_IMU = nh.subscribe("/imu/data1", 1, &ugv_position::Imucallback, this);
        sub_predict_l = nh.subscribe("/predict_zone_l", 10, &ugv_position::callback_zone_l, this);
        sub_predict_r = nh.subscribe("/predict_zone_r", 10, &ugv_position::callback_zone_r, this);
        sub_line_record = nh.subscribe("/watch_line_Path_tra", 10, &ugv_position::callback2, this);
        sub_radar = nh.subscribe("/60B_radar_total", 10, &ugv_position::radarcallback, this);
        sub_camera = nh.subscribe("vision_pointCloud", 10, &ugv_position::camera_callback, this);
        sub_camera_back = nh.subscribe("point_cloud_inter_back", 10, &ugv_position::camera_back_callback, this);
        //pub_line = nh.advertise<nav_msgs::Path>("/car_line",10);
        pub_car_position_posture = nh.advertise<planning_msgs::car_info>("/car_pos", 10);
        pub_car_matrix = nh.advertise<std_msgs::Float32MultiArray>("/car_matrix", 10);
        //pub_car_position_posture =nh.advertise<planning_msgs::Pose2Dstamped>("/car_pos", 10);
        pub_map=nh.advertise<sensor_msgs::PointCloud2>("/map1", 10);
        pub_current_car = nh.advertise<sensor_msgs::PointCloud2>("/car_position1", 10);
        pub_matching_points = nh.advertise<sensor_msgs::PointCloud2>("/matching_point1", 10);
    //  pub_bounding_boxs = nh.advertise<jsk_recognition_msgs::BoundingBoxArray>("/barrier_box1", 10);
        pub_obj_bound_new = nh.advertise<sensor_msgs::PointCloud2>("/obj_bound1", 10);
    //  pub_min_dis_points = nh.advertise<sensor_msgs::PointCloud2>("/min_dis_points1", 10);
    //  pub_centroid_points = nh.advertise<sensor_msgs::PointCloud2>("/centroid_points1", 10);
    //  pub_predicted_trajectory = nh.advertise<sensor_msgs::PointCloud2>("/predicted_trajectory1", 10);
    //  pub_global_path = nh.advertise<sensor_msgs::PointCloud2>("/global_path1", 10);
        pub_no_ground = nh.advertise<sensor_msgs::PointCloud2>("/no_ground", 10);
        pub_car_outline_cloud = nh.advertise<sensor_msgs::PointCloud2>("/car_outline_cloud", 10);
        pub_stop_flag = nh.advertise<std_msgs::Float32>("/car_stop",10);
        pub_radar_predict = nh.advertise<sensor_msgs::PointCloud2>("/radar_predict",10);
        pub_radar_barrier_watch = nh.advertise<sensor_msgs::PointCloud2>("/radar_barrier_watch",10);
        pub_inflection_point = nh.advertise<sensor_msgs::PointCloud2>("/inflection_point",10);
        pub_radar_barrier = nh.advertise<radar::sensorData>("/radar_barrier",10);
        //line_pub = nh.advertise<sensor_msgs::PointCloud2>("line_Path_tra", 100);
    //  pub_path_Astar = nh.advertise<sensor_msgs::PointCloud2>("/path_Astar1", 10);
    //  pub_path_node = nh.advertise<sensor_msgs::PointCloud2>("/path_node1", 10);
    //  pub_node = nh.advertise<sensor_msgs::PointCloud2>("/node1", 10);
    //  pub_sj = nh.advertise<sensor_msgs::PointCloud2>("/sj1", 10);
        pub_best_path = nh.advertise<sensor_msgs::PointCloud2>("/best_path", 10);
        pub_danger_zone = nh.advertise<sensor_msgs::PointCloud2>("/danger_zone", 10);

        parameter_initialization();     //参数初始化
        environment_modeling();         //环境模型的建立
        //  OpenTCPClientSocket();
        cout<<"environment modeling successful!"<<endl;
        time_1= ros::Time::now();
        time_2= ros::Time::now();
        // ros::Rate loop_rate(10);
        // while (ros::ok()) {
        //    pub_cloud_2d(car_position_posture_2d,pub_car_position_posture);
        //    loop_rate.sleep();
        //  }
        recordData();
      }
    void car_outline(const location_posture &car_position_posture, pcl::PointCloud<pcl::PointXYZI>::Ptr car_outline_cloud);     //车的轮廓
    void calculation_of_car_orientation_cloud(const location_posture &car_position_posture,
                                          const double detection_angle, const double detection_radius,
                                          pcl::PointCloud<pcl::PointXYZI>::Ptr car_orientation_cloud);                          //车的朝向
    void estimate_plane_(pcl::PointCloud<pcl::PointXYZI>::Ptr g_ground_pc);

    void extract_initial_seeds_(const pcl::PointCloud<pcl::PointXYZI> &p_sorted ,pcl::PointCloud<pcl::PointXYZI>::Ptr g_seeds_pc);

    void remove_ground(const pcl::PointCloud<pcl::PointXYZI>::Ptr in_cloud_ptr,pcl::PointCloud<pcl::PointXYZI>::Ptr g_not_ground_pc);

    void read_path();

    void get_close_point(float x,float y,pcl::PointCloud<pcl::PointXYZI>::Ptr line,int &index);

    double direct_product(float x1,float y1,float x2,float y2,float x3,float y3);

    void get_danger_zone(pcl::PointCloud<pcl::PointXYZI>::Ptr line_record,pcl::PointCloud<pcl::PointXYZI>::Ptr line_danger_zone,
                        pcl::PointCloud<pcl::PointXYZI>::Ptr line_danger_zone_left,pcl::PointCloud<pcl::PointXYZI>::Ptr line_danger_zone_right);

    void barrier_in_danger_zone(std::vector<Detected_Obj> obj_list ,pcl::PointCloud<pcl::PointXYZI>::Ptr line_danger_zone_left,
                                pcl::PointCloud<pcl::PointXYZI>::Ptr line_danger_zone_right,std_msgs::Float32 &bar_dis, float flag);

    void recordData();

    void readData();

    void writeData();

    void parameter_initialization();

   
    //车辆初始位置
    void search_start(const pcl::PointCloud<pcl::PointXYZI>::Ptr in_cloud, const pcl::PointCloud<pcl::PointXYZI>::Ptr out);
    //去除上方的点
    void clip_above(double clip_height,double z_remove_height ,const pcl::PointCloud<pcl::PointXYZI>::Ptr in, const pcl::PointCloud<pcl::PointXYZI>::Ptr out);

    void down_sampling(double filter_size,double distance, const pcl::PointCloud<pcl::PointXYZI>::Ptr in, const pcl::PointCloud<pcl::PointXYZI>::Ptr out);

    void remove_nan_pt(const pcl::PointCloud<pcl::PointXYZI>::Ptr  in, const pcl::PointCloud<pcl::PointXYZI>::Ptr out);
    //去除最近点
    void remove_close_pt(double min_distance, const pcl::PointCloud<pcl::PointXYZI>::Ptr in, const pcl::PointCloud<pcl::PointXYZI>::Ptr out);

    void remove_close_pt_bus(double length, double width, pcl::PointCloud<pcl::PointXYZI>::Ptr  in, const pcl::PointCloud<pcl::PointXYZI>::Ptr out);

    void scancallback(const sensor_msgs::PointCloud2 &in_cloud);

    void callback_zone_l(const sensor_msgs::PointCloud2 &in_cloud);

    void callback_zone_r(const sensor_msgs::PointCloud2 &in_cloud);

    void callback2(const sensor_msgs::PointCloud2 &line_);

    void camera_callback(const sensor_msgs::PointCloud2 &in_cloud);

    void camera_back_callback(const sensor_msgs::PointCloud2 &in_cloud);

    void radarcallback(const radar::sensorData::ConstPtr &sensorData);
    //去除裁剪范围内的输入点云
    void cloudCliper(const pcl::PointCloud<pcl::PointXYZI>::Ptr in, const pcl::PointCloud<pcl::PointXYZI>::Ptr out, pcl::PointXYZI centerPos, int cliperSize);
    void NDT(const pcl::PointCloud<pcl::PointXYZI>::Ptr source,const pcl::PointCloud<pcl::PointXYZI>::Ptr target_in, location_posture in_pos, pcl::PointCloud<pcl::PointXYZI>::Ptr output_cloud);
    void pointcloudCliper(const pcl::PointCloud<pcl::PointXYZI>::Ptr in,pcl::PointCloud<pcl::PointXYZI>::Ptr out,
                            const location_posture &car_position_posture,const double cliperSizex ,const double cliperSizey , const int cliperAngle);
    void pointcloudCliper_original(const pcl::PointCloud<pcl::PointXYZI>::Ptr in, pcl::PointCloud<pcl::PointXYZI>::Ptr out,
                           const double cliperSizex ,const double cliperSizey , const int cliperAngle);
    void pointcloudCliper_low(const pcl::PointCloud<pcl::PointXYZI>::Ptr in,pcl::PointCloud<pcl::PointXYZI>::Ptr out,
                          const location_posture &car_position_posture,const double cliperSize, const int cliperAngle, const double height);   
    void pointcloudCliper_optim(const pcl::PointCloud<pcl::PointXYZI>::Ptr in,pcl::PointCloud<pcl::PointXYZI>::Ptr out,
                            const location_posture &car_position_posture,const double cliperSize, const int cliperAngle);                                    
    void obj_expansion(std::vector<Detected_Obj> &obj_list_map , pcl::PointCloud<pcl::PointXYZI>::Ptr bound);
    void environment_modeling();
    void pub_stop(std_msgs::Float32 &stop, ros::Publisher Publisher);
    void pub_cloud(pcl::PointCloud<pcl::PointXYZI>::Ptr in_cloud, ros::Publisher Publisher);
    void pub_nav_path(nav_msgs::Path &path, ros::Publisher Publisher);
    void pub_cloud_2d(planning_msgs::car_info &pose2d, ros::Publisher Publisher);
    void Global_path_planner(pcl::PointCloud<pcl::PointXYZI>::Ptr in_cloud);
     

    void Goalcallback(const geometry_msgs::PoseStamped::ConstPtr& end);
    void Startcallback(const geometry_msgs::PoseWithCovarianceStamped::ConstPtr& initial);

    ~ugv_position(){
        if (file_.is_open())
        {
           file_.close();
        }
        // outfile.close();
        // //rx_ctx.stop = 1;
        // VCI_CloseDevice(gDevType, gDevIdx);
        // printf("VCI_CloseDevice\n");
    }
};



double factorial(int n);
double C_n_i(int n,int i);
double B_i_n(int i,int n,double t);
pcl::PointXYZI bezierCommon(pcl::PointCloud<pcl::PointXYZI>::Ptr Ps, double t);
int get_aim_point(float distance, pcl::PointCloud<pcl::PointXYZI>::Ptr pc_local_line, int begin = 0, bool sequence = true);
int get_closest_point(pcl::PointXYZI base_pose, pcl::PointCloud<pcl::PointXYZI>::Ptr pc_local_line);
pcl::PointCloud<pcl::PointXYZI>::Ptr get_bezier(pcl::PointCloud<pcl::PointXYZI>::Ptr straight_line, float distant, pcl::PointCloud<pcl::PointXYZI>::Ptr total_node);
pcl::PointCloud<pcl::PointXYZI>::Ptr get_bezier_line(pcl::PointCloud<pcl::PointXYZI>::Ptr Ps, int num);
float get_dy(pcl::PointXYZI p0,pcl::PointXYZI p1);
float get_dyy(pcl::PointXYZI p0,pcl::PointXYZI p1,pcl::PointXYZI p2);


void ugv_position::car_outline(const location_posture &car_position_posture, pcl::PointCloud<pcl::PointXYZI>::Ptr car_outline_cloud)
{
    // 与原点在一侧的车尾部坐标
    pcl::PointXYZI outline_point;
    pcl::PointXYZI car_position_posture_forward;
    pcl::PointXYZI car_position_posture_back;
    car_position_posture_forward.x = car_position_posture.car_pos.x + 0.5 * cos(car_position_posture.yaw + err);
    car_position_posture_forward.y = car_position_posture.car_pos.y + 0.5 * sin(car_position_posture.yaw + err);
    car_position_posture_forward.z = 0;
    car_position_posture_back.x = car_position_posture.car_pos.x - 0.5 * cos(car_position_posture.yaw + err);
    car_position_posture_back.y = car_position_posture.car_pos.y - 0.5 * sin(car_position_posture.yaw + err);
    car_position_posture_back.z = 0;
    // 车前侧的坐标
    for (double i = -0.3; i < 0.3; i += 0.1)
    {
        outline_point.x = car_position_posture_forward.x + i * cos(car_position_posture.yaw - M_PI / 2 + err);
        outline_point.y = car_position_posture_forward.y + i * sin(car_position_posture.yaw - M_PI / 2 + err);
        outline_point.z = 0;
        car_outline_cloud->points.push_back(outline_point);
    }
    // 车尾部的坐标
    for (double i = -0.3; i < 0.3; i += 0.1)
    {
        outline_point.x = car_position_posture_back.x + i * cos(car_position_posture.yaw - M_PI / 2 + err);
        outline_point.y = car_position_posture_back.y + i * sin(car_position_posture.yaw - M_PI / 2 + err);
        outline_point.z = 0;
        car_outline_cloud->points.push_back(outline_point);
    }
    // 车两侧的坐标
    for (double i = -0.5; i < 0.5; i += 0.1)
    {
        outline_point.x = car_position_posture.car_pos.x + 0.3 * cos(car_position_posture.yaw - M_PI / 2 + err) + i * cos(car_position_posture.yaw + err);
        outline_point.y = car_position_posture.car_pos.y + 0.3 * sin(car_position_posture.yaw - M_PI / 2 + err) + i * sin(car_position_posture.yaw + err);
        outline_point.z = 0;
        car_outline_cloud->points.push_back(outline_point);
    }
    for (double i = -0.5; i < 0.5; i += 0.1)
    {
        outline_point.x = car_position_posture.car_pos.x - 0.3 * cos(car_position_posture.yaw - M_PI / 2 + err) + i * cos(car_position_posture.yaw + err);
        outline_point.y = car_position_posture.car_pos.y - 0.3 * sin(car_position_posture.yaw - M_PI / 2 + err) + i * sin(car_position_posture.yaw + err);
        outline_point.z = 0;
        car_outline_cloud->points.push_back(outline_point);
    }
}
void ugv_position::calculation_of_car_orientation_cloud(const location_posture &car_position_posture,
                                          const double detection_angle, const double detection_radius,
                                          pcl::PointCloud<pcl::PointXYZI>::Ptr car_orientation_cloud)
{
    pcl::PointXYZI path_point;
    for (double i = 0; i < detection_radius; i += 0.1)
    {
        path_point.x = car_position_posture.car_pos.x + i * cos(car_position_posture.yaw);
        path_point.y = car_position_posture.car_pos.y + i * sin(car_position_posture.yaw);
        path_point.z = 0;
        car_orientation_cloud->points.push_back(path_point);
    }
    pcl::PointXYZI arrow_vertex;
    arrow_vertex.x = car_position_posture.car_pos.x + detection_radius * cos(car_position_posture.yaw);
    arrow_vertex.y = car_position_posture.car_pos.y + detection_radius * sin(car_position_posture.yaw);
    arrow_vertex.z = 0;
    car_orientation_cloud->points.push_back(arrow_vertex);
    pcl::PointXYZI arrow_point;
    for (double i = 0; i < 0.2; i += 0.01)
    {
        arrow_point.x = arrow_vertex.x - i * cos(car_position_posture.yaw - M_PI / 4);
        arrow_point.y = arrow_vertex.y - i * sin(car_position_posture.yaw - M_PI / 4);
        arrow_point.z = 0;
        car_orientation_cloud->points.push_back(arrow_point);

        arrow_point.x = arrow_vertex.x + i * sin(car_position_posture.yaw - M_PI / 4);
        arrow_point.y = arrow_vertex.y - i * cos(car_position_posture.yaw - M_PI / 4);
        arrow_point.z = 0;
        car_orientation_cloud->points.push_back(arrow_point);
    }
    pcl::PointXYZI detection_angle_indication;
    for (double i = 0; i <= detection_radius; i += 0.1)
    {
        detection_angle_indication.x = car_position_posture.car_pos.x + i * cos(car_position_posture.yaw - detection_angle);
        detection_angle_indication.y = car_position_posture.car_pos.y + i * sin(car_position_posture.yaw - detection_angle);
        detection_angle_indication.z = 0;
        car_orientation_cloud->points.push_back(detection_angle_indication);

        detection_angle_indication.x = car_position_posture.car_pos.x + i * cos(car_position_posture.yaw + detection_angle);
        detection_angle_indication.y = car_position_posture.car_pos.y + i * sin(car_position_posture.yaw + detection_angle);
        detection_angle_indication.z = 0;
        car_orientation_cloud->points.push_back(detection_angle_indication);
    }
}

void ugv_position::estimate_plane_(pcl::PointCloud<pcl::PointXYZI>::Ptr g_ground_pc)
{
    // Create covarian matrix in single pass.
    // TODO: compare the efficiency.
    Eigen::Matrix3f cov;
    Eigen::Vector4f pc_mean;
    pcl::computeMeanAndCovarianceMatrix(*g_ground_pc, cov, pc_mean);
    // Singular Value Decomposition: SVD
    JacobiSVD<MatrixXf> svd(cov, Eigen::DecompositionOptions::ComputeFullU);
    // use the least singular vector as normal
    normal_ = (svd.matrixU().col(2));
    // mean ground seeds value
    Eigen::Vector3f seeds_mean = pc_mean.head<3>();

    // according to normal.T*[x,y,z] = -d
    d_ = -(normal_.transpose() * seeds_mean)(0, 0);
    // set distance threhold to `th_dist - d`
    th_dist_d_ = th_dist_ - d_;

    // return the equation parameters
}

void ugv_position::extract_initial_seeds_(const pcl::PointCloud<pcl::PointXYZI> &p_sorted ,pcl::PointCloud<pcl::PointXYZI>::Ptr g_seeds_pc)
{
    // LPR is the mean of low point representative
    double sum = 0;
    int cnt = 0;
    // Calculate the mean height value.
    for (int i = 0; i < p_sorted.points.size() && cnt < num_lpr_; i++)
    {
        sum += p_sorted.points[i].z;
        cnt++;
    }
    double lpr_height = cnt != 0 ? sum / cnt : 0; // in case divide by 0
    g_seeds_pc->clear();
    // iterate pointcloud, filter those height is less than lpr.height+th_seeds_
    for (int i = 0; i < p_sorted.points.size(); i++)
    {
        if (p_sorted.points[i].z < lpr_height + th_seeds_)
        {
            g_seeds_pc->points.push_back(p_sorted.points[i]);
        }
    }
    // return seeds points
}
//去地面
void ugv_position::remove_ground(const pcl::PointCloud<pcl::PointXYZI>::Ptr in_cloud_ptr,pcl::PointCloud<pcl::PointXYZI>::Ptr g_not_ground_pc)
{ 
    pcl::PointCloud<pcl::PointXYZI>::Ptr remove_nan(new pcl::PointCloud<pcl::PointXYZI>);
    remove_nan_pt(in_cloud_ptr,remove_nan);

    pcl::PointCloud<pcl::PointXYZI>::Ptr laserCloudIn(new pcl::PointCloud<pcl::PointXYZI>);
    // remove_close_pt(MIN_DISTANCE, remove_nan, laserCloudIn);
    remove_close_pt_bus(0.5, 0.3, remove_nan, laserCloudIn);
    // pcl::PointCloud<pcl::PointXYZI>::Ptr laserCloudIn(new pcl::PointCloud<pcl::PointXYZI>);
    // clip_above(CLIP_HEIGHT,remove_z, remove_close, laserCloudIn);
    pcl::PointCloud<pcl::PointXYZI>::Ptr laserCloudIn_org(new pcl::PointCloud<pcl::PointXYZI>);

    pcl::copyPointCloud(*laserCloudIn, *laserCloudIn_org);
    // // 1.Msg to pointcloud
    // pcl::PointCloud<pcl::PointXYZI> laserCloudIn;
    // pcl::fromROSMsg(*in_cloud_ptr, laserCloudIn);

    // pcl::PointCloud<pcl::PointXYZI> laserCloudIn_org;
    // pcl::fromROSMsg(*in_cloud_ptr, laserCloudIn_org);
    // // For mark ground points and hold all points

    pcl::PointCloud<pcl::PointXYZI>::Ptr g_seeds_pc(new pcl::PointCloud<pcl::PointXYZI>);
    pcl::PointCloud<pcl::PointXYZI>::Ptr g_ground_pc(new pcl::PointCloud<pcl::PointXYZI>);
    
    //std::vector<int> indices;
    //pcl::removeNaNFromPointCloud(laserCloudIn, laserCloudIn,indices);
    // 2.Sort on Z-axis value.
    sort(laserCloudIn->points.begin(), laserCloudIn->end(), point_cmp);
    // 3.Error point removal
    // As there are some error mirror reflection under the ground,
    // here regardless point under 2* sensor_height
    // Sort point according to height, here uses z-axis in default
    pcl::PointCloud<pcl::PointXYZI>::iterator it = laserCloudIn->points.begin();
    for (int i = 0; i < laserCloudIn->points.size(); i++)
    {
        if (laserCloudIn->points[i].z < -1.5 * SENSOR_HEIGHT)
        {
            it++;
        }
        else
        {
            break;
        }
    }
    laserCloudIn->points.erase(laserCloudIn->points.begin(), it);
    // 4. Extract init ground seeds.
    extract_initial_seeds_(*laserCloudIn,g_seeds_pc);
    g_ground_pc = g_seeds_pc;
    // 5. Ground plane fitter mainloop
    for (int i = 0; i < num_iter_; i++)
    {
        estimate_plane_(g_ground_pc);
        // g_ground_pc->clear();
        // g_not_ground_pc->clear();
        //pointcloud to matrix
        MatrixXf points(laserCloudIn_org->points.size(), 3);
        int j = 0;
        for (auto p : laserCloudIn_org->points)
        {
            points.row(j++) << p.x, p.y, p.z;
        }
        // ground plane model
        VectorXf result = points * normal_;
        // threshold filter
        
        for (int r = 0; r < result.rows(); r++)
        {
            if (result[r] < th_dist_d_)
            {
                g_ground_pc->points.push_back(laserCloudIn_org->points[r]);
            }
            else
            {
                g_not_ground_pc->points.push_back(laserCloudIn_org->points[r]);
            }
        }
    }
    
}


//划定危险区域
void ugv_position::get_danger_zone(pcl::PointCloud<pcl::PointXYZI>::Ptr line_record,pcl::PointCloud<pcl::PointXYZI>::Ptr line_danger_zone,pcl::PointCloud<pcl::PointXYZI>::Ptr line_danger_zone_left,pcl::PointCloud<pcl::PointXYZI>::Ptr line_danger_zone_right)
{

    float min_distance = FLT_MAX;
    int ID = 0;
    static float line_yaw = car_position_posture.yaw;
    double sum_dis = 0;
    for(int i = 0;i<line_record->size();i++)
    {
        float dx = car_position_posture.car_pos.x-line_record->points[i].x;
        float dy = car_position_posture.car_pos.y-line_record->points[i].y;
        float distance_ = sqrt(dx*dx+dy*dy);
        if(distance_<min_distance)
        {
            min_distance = distance_;
            ID = i;
        }
    }
    for(int i = ID;i<line_record->size();i++)
    {
        sum_dis += sqrt(pow((line_record->points[i+1].x-line_record->points[i].x),2)+pow((line_record->points[i+1].y-line_record->points[i].y),2));
        float dx = line_record->points[i+1].x-line_record->points[i].x;
        float dy = line_record->points[i+1].y-line_record->points[i].y;
        line_yaw = atan(dy/dx);
        pcl::PointXYZI points_left;
        pcl::PointXYZI points_right;
        if(sum_dis <= danger_distance)
        {
            points_left.x = line_record->points[i].x - 1.3 * cos(line_yaw - M_PI / 2);
            points_left.y = line_record->points[i].y - 1.3 * sin(line_yaw - M_PI / 2);
            points_left.z = 0;
            line_danger_zone_left->points.push_back(points_left);
            line_danger_zone->points.push_back(points_left);
            points_right.x = line_record->points[i].x + 1.3 * cos(line_yaw - M_PI / 2);
            points_right.y = line_record->points[i].y + 1.3 * sin(line_yaw - M_PI / 2);
            points_right.z = 0;
            line_danger_zone_right->points.push_back(points_right);
            line_danger_zone->points.push_back(points_right);
        } 
          
    }
    *line_danger_zone += *predict_danger_zone_l+*predict_danger_zone_r;
}
void ugv_position::get_close_point(float x,float y,pcl::PointCloud<pcl::PointXYZI>::Ptr line_,int &index)
{
    if(line_->empty())
    {
        cout<<"line无效数据！！！"<<endl;
        return; 
    }
       
    float distance_min = FLT_MAX;
    for (size_t i = 0; i < line_->size(); i++)
    {
        float dx = x-line_->points[i].x;
        float dy = y-line_->points[i].y;
        float distance_ = sqrt(dx*dx+dy*dy);
        if(distance_<distance_min)
        {
            distance_min = distance_;
            index = i;
        }
    }   
}
double ugv_position::direct_product(float xa,float ya,float xb,float yb,float xc,float yc)
{
    float dx1 = xb-xa; 
    float dy1 = yb-ya;
    float dx2 = xc-xa;
    float dy2 = yc-ya;
    return dx1*dx2+dy1*dy2;
}
void ugv_position::barrier_in_danger_zone(std::vector<Detected_Obj> obj_list ,pcl::PointCloud<pcl::PointXYZI>::Ptr line_danger_zone_left,
                                    pcl::PointCloud<pcl::PointXYZI>::Ptr line_danger_zone_right,std_msgs::Float32 &bar_dis, float number)
{
    if(obj_list.size() == 0|line_danger_zone_left->empty()|line_danger_zone_right->empty())
    {
        cout<<"无效数据！！！"<<endl;
        return;
    }
    bar_dis.data = number;   
    
    float min_x,min_y,max_x,max_y;
    float single_bar_dis = FLT_MAX;
    for(int i = 0;i<obj_list.size();i++)
    {
        min_x = obj_list[i].min_point_.x;
        min_y = obj_list[i].min_point_.y;
        max_x = obj_list[i].max_point_.x;
        max_y = obj_list[i].max_point_.y;
        int index1_l,index1_r,index2_l,index2_r,index3_l,index3_r,index4_l,index4_r;
        get_close_point(min_x,min_y,line_danger_zone_left,index1_l);
        get_close_point(min_x,min_y,line_danger_zone_right,index1_r);
        get_close_point(min_x,max_y,line_danger_zone_left,index2_l);
        get_close_point(min_x,max_y,line_danger_zone_right,index2_r);
        get_close_point(max_x,min_y,line_danger_zone_left,index3_l);
        get_close_point(max_x,min_y,line_danger_zone_right,index3_r);
        get_close_point(max_x,max_y,line_danger_zone_left,index4_l);
        get_close_point(max_x,max_y,line_danger_zone_right,index4_r);

        double direct_product1 = direct_product(min_x,min_y,line_danger_zone_left->points[index1_l].x,
                                                line_danger_zone_left->points[index1_l].y,line_danger_zone_right->points[index1_r].x,
                                                line_danger_zone_right->points[index1_r].y);
        double direct_product2 = direct_product(min_x,max_y,line_danger_zone_left->points[index2_l].x,
                                                line_danger_zone_left->points[index2_l].y,line_danger_zone_right->points[index2_r].x,
                                                line_danger_zone_right->points[index2_r].y);
        double direct_product3 = direct_product(max_x,min_y,line_danger_zone_left->points[index3_l].x,
                                                line_danger_zone_left->points[index3_l].y,line_danger_zone_right->points[index3_r].x,
                                                line_danger_zone_right->points[index3_r].y);
        double direct_product4 = direct_product(max_x,max_y,line_danger_zone_left->points[index4_l].x,
                                                line_danger_zone_left->points[index4_l].y,line_danger_zone_right->points[index4_r].x,
                                                line_danger_zone_right->points[index4_r].y);
        // cout<<"min_x = "<<min_x<<" "<<"min_y = "<<min_y<<" "<<"max_x = "<<" "<<max_x<<"max_y = "<<max_y<<endl; 
        // cout<<"line_danger_zone_left->points[index1_l].x = "<<line_danger_zone_left->points[index1_l].x<<" "
        //             <<"line_danger_zone_left->points[index1_l].y = "<<line_danger_zone_left->points[index1_l].y <<" "
        //             <<"line_danger_zone_left->points[index1_r].x = "<<line_danger_zone_left->points[index1_r].x<<" "
        //             <<"line_danger_zone_left->points[index1_r].y = "<<line_danger_zone_left->points[index1_r].y<<endl;               
        // cout<<"direct_product1 = "<<direct_product1<<endl;
        // cout<<"direct_product2 = "<<direct_product2<<endl;
        // cout<<"direct_product3 = "<<direct_product3<<endl;
        // cout<<"direct_product4 = "<<direct_product4<<endl;
        if(direct_product1<=0|direct_product2<=0|direct_product3<=0|direct_product4<=0)
        {
            float single_bar_dis_ = obj_list[i].nearest_distance;
            if(single_bar_dis_<single_bar_dis)
            {
                single_bar_dis = single_bar_dis_;
                bar_dis.data = single_bar_dis;
            }           
        }    
    }
}

//加载路径 
void ugv_position::read_path()
{
    pcl::PointCloud<pcl::PointXYZI>::Ptr line_record(new pcl::PointCloud<pcl::PointXYZI>);
    string line;
    file_.open(FILE_NAME,ios::in|ios::out);
    while (getline(file_, line))
    {
        pcl::PointXYZI points;
        std::istringstream iss(line);
        if (!(iss >> points.x >> points.y >> points.z >> points.intensity))
        {
            std::cout << "Error reading line: " << line << std::endl;
            continue;
        }
        points.z = 0;
        points.x = (float)points.x;
        points.y = (float)points.y;
        points.intensity = 0;
        line_record->points.push_back(points);
    }
    cout << "num:" << line_record->points.size() << endl;
    cout << "Successfully load path!" << endl;
/*三次样条插值*/
    line_record_sp->clear();
    vector<double> v_x;
    v_x.clear();
    vector<double> v_y;
    v_y.clear();
    s.clear();
    s.push_back(0);
    h.clear();
    h.push_back(0);
    vector<double> s_sequence;
    s_sequence.clear();
    s_sequence.push_back(0);

    double mark_points_x;
    double mark_points_y;
    double distance = 0;
    //pcl::PointXYZI point_whole_frist;
    v_x.push_back(line_record->points[0].x);
    v_y.push_back(line_record->points[0].y);

    pcl::PointXYZI point_whole;
    for (size_t j = 1; j < line_record->points.size(); j++)
     {
        mark_points_x = line_record->points[j].x ;
        mark_points_y = line_record->points[j].y ;
        v_x.push_back(mark_points_x);
        v_y.push_back(mark_points_y);

        double x_dif=line_record->points[j].x-line_record->points[j-1].x;
        double y_dif=line_record->points[j].y-line_record->points[j-1].y;
        distance += sqrt(pow(x_dif, 2)+pow(y_dif, 2));
        s.push_back(distance) ;
     }
    s1.set_points(s, v_x); //三次样条插值函数
    s2.set_points(s, v_y); //三次样条插值函数

    for(int i = 0 ; h[i] <= s[s.size()-1] ; i++)
    {
         h.push_back(h[i] + 0.1);
    }

    for(double t= 0 ; t < h.size() ; t++)
    {
        pcl::PointXYZI points;
        points.x  = s1( h[t]) ;
        points.y  = s2( h[t]) ;
        points.z = k_path;
        points.intensity=0;
        line_record_sp->points.push_back(points);
    
    }

}

void ugv_position::recordData()
{
     time_t nowtime;
    //首先创建一个time_t 类型的变量nowtime
    struct tm* p;
    //然后创建一个新时间结构体指针 p 
    time(&nowtime);
    //使用该函数就可得到当前系统时间，使用该函数需要将传入time_t类型变量nowtime的地址值。
    p = localtime(&nowtime);

    outfile.open("/home/qwe/Desktop/222222/catkin_workspace2/step_positive_0_6ms.txt", ios::binary | ios::app | ios::in | ios::out);
    outfile<<"vel=0.6m/s  数据采集   正向阶跃"<<p->tm_year+1900<<"-"<<p->tm_mon+1<<"-"<<p->tm_mday<<" "<<p->tm_hour<<":"<<p->tm_min<<":"<<p->tm_sec<<"\n";
      
    outfile<<"前进速度Vx  "<<"前轮转角Sw  "<<"侧向加速度ay  "<<"横摆角速度wr\n";
   
}

void ugv_position::readData()
{
     file.open(FILE_NAME1,ios::in | ios::out);
     if (file.is_open()) {
        
        file >> initial_point.x >> initial_point.y >> initial_point.z;

        file.close();
    } else {
        std::cout << "Unable to open file for reading." << std::endl;
    }
}


void ugv_position::writeData()
{
    file.open(FILE_NAME1, ios::trunc | ios::in | ios::out);
     if (file.is_open()) {
        file <<car_position_posture_2d.x<< std::endl;
        file <<car_position_posture_2d.y<< std::endl;
        file << car_position_posture_2d.yaw<< std::endl;
        file.close();
    } else {
        std::cout << "Unable to open file for writing." << std::endl;
    }
}



void ugv_position::Goalcallback(const geometry_msgs::PoseStamped::ConstPtr& end)
{
    // goal_point.x=end->pose.position.x;
    // goal_point.y=end->pose.position.y;
    // goal_point.z=tf::getYaw(end->pose.orientation);
    // set_line_point->push_back(goal_point);
    // cout<<"Start:x ,y,yaw  "<<set_line_point->points[set_line_point->size() - 2].x<<" "<<set_line_point->points[set_line_point->size() - 2].y
    // <<" "<<set_line_point->points[set_line_point->size() - 2].z<<endl;
    // cout<<"Goal:x ,y,yaw  "<<set_line_point->points[set_line_point->size() - 1].x<<" "<<set_line_point->points[set_line_point->size() - 1].y
    // <<" "<<set_line_point->points[set_line_point->size() - 1].z<<endl;

    // Astar(set_line_point->points[set_line_point->size() - 2], set_line_point->points[set_line_point->size() - 1]);
}

void ugv_position::Startcallback(const geometry_msgs::PoseWithCovarianceStamped::ConstPtr& initial)
{
//   car_position_posture.car_pos.x=initial->pose.pose.position.x;
//   car_position_posture.car_pos.y=initial->pose.pose.position.y;
//   car_position_posture.car_pos.z = tf::getYaw(initial->pose.pose.orientation);
//   std::cout<<"x y yaw: "<<car_position_posture.car_pos.x<<" "<<car_position_posture.car_pos.y
//            <<" "<<car_position_posture.car_pos.z<<std::endl;
    // initial_point.x = initial->pose.pose.position.x;
    // initial_point.y = initial->pose.pose.position.y;
    // initial_point.z = tf::getYaw(initial->pose.pose.orientation);
    // std::cout<<"initial_point : x y yaw: "<<initial_point.x<<" "<<initial_point.y
    //         <<" "<<initial_point.z<<std::endl;
    // set_line_point->clear();
    // line_global->clear();
    // line_global_->clear();
    // line_global_watch->clear();
    // line_global_watch_->clear();
    // inflection_point->clear();
    // trajectory->clear();

    // set_line_point->push_back(initial_point);
}


void ugv_position::parameter_initialization()
{
    pcl::PointCloud<pcl::PointXYZI>::Ptr temp (new pcl::PointCloud<pcl::PointXYZI>);
    map_final = temp;
    pcl::PointCloud<pcl::PointXYZI>::Ptr temp1 (new pcl::PointCloud<pcl::PointXYZI>);
    trajectory=temp1;
    pcl::PointCloud<pcl::PointXYZI>::Ptr temp2(new pcl::PointCloud<pcl::PointXYZI>);
    path_Astar=temp2;
    pcl::PointCloud<pcl::PointXYZI>::Ptr temp3 (new pcl::PointCloud<pcl::PointXYZI>);
    grid_line=temp3;
    pcl::PointCloud<pcl::PointXYZI>::Ptr temp4 (new pcl::PointCloud<pcl::PointXYZI>);
    bound_map = temp4;
    pcl::PointCloud<pcl::PointXYZI>::Ptr temp5 (new pcl::PointCloud<pcl::PointXYZI>);
    centroid_before=temp5;
    pcl::PointCloud<pcl::PointXYZI>::Ptr temp6(new pcl::PointCloud<pcl::PointXYZI>);
    path_Astar_node=temp6;
    pcl::PointCloud<pcl::PointXYZI>::Ptr temp7(new pcl::PointCloud<pcl::PointXYZI>);
    node=temp7;
    pcl::PointCloud<pcl::PointXYZI>::Ptr temp8(new pcl::PointCloud<pcl::PointXYZI>);
    line=temp8;
    pcl::PointCloud<pcl::PointXYZI>::Ptr temp9(new pcl::PointCloud<pcl::PointXYZI>);
    line_watch=temp9;
    pcl::PointCloud<pcl::PointXYZI>::Ptr temp10 (new pcl::PointCloud<pcl::PointXYZI>);
    spiral_node=temp10;
    pcl::PointCloud<pcl::PointXYZI>::Ptr temp11 (new pcl::PointCloud<pcl::PointXYZI>);
    bound_new= temp11;
    pcl::PointCloud<pcl::PointXYZI>::Ptr temp12 (new pcl::PointCloud<pcl::PointXYZI>);
    map_Astar = temp12;

    car_position_posture.car_pos.x=0;
    car_position_posture.car_pos.y=0;
    car_position_posture.car_pos.z=0;
    car_position_posture.yaw=0;
    car_position_posture.pitch=0;
    car_position_posture.roll=0;
    car_position_posture.transfer_matrix=Eigen::Matrix4f::Identity();

 
}

void ugv_position::environment_modeling()
{
    cout <<"地图初始化"<<endl;
    pcl::PointCloud<pcl::PointXYZ>::Ptr map_temp (new pcl::PointCloud<pcl::PointXYZ>);
    pcl::PointCloud<pcl::PointXYZI>::Ptr map (new pcl::PointCloud<pcl::PointXYZI>);

    char current_absolute_path[100000];
    if (NULL == realpath("./", current_absolute_path))
    {
        printf("***Error***\n");
        exit(-1);
    }
    strcat(current_absolute_path, "/");
    printf("current absolute path:%s\n", current_absolute_path);
    //////////////////////////////////////////////////////////////////////////////////////////////////////

    std::string ugv_path = ros::package::getPath("ugv_position");

    std::string yaml_path1 =ugv_path+"/config.yaml";
    YAML::Node config_path = YAML::LoadFile(yaml_path1);
    //pcl::io::loadPCDFile("/home/wj/Desktop/catkin_workspace2/src/ugv_position/include/map.pcd", *map_temp);
    FILE_NAME1 = ugv_path+"/txt_file/"+config_path["POS_PATH_"].as<std::string>();
    FILE_NAME = ugv_path+"/txt_file/"+config_path["TRAJECTORY_PATH_"].as<std::string>();
        //加载地图
    std::string pcd_path = ugv_path+"/"+config_path["PCD_PATH"].as<std::string>();
    std::string pcd_astar_path = ugv_path+"/"+config_path["OBSTACLE_PCD_PATH"].as<std::string>();
    cout<<"path::"<<pcd_path<<endl;
    pcl::io::loadPCDFile(pcd_path, *map_temp);
    pcl::io::loadPCDFile(pcd_astar_path, *map_Astar);
    pcl::copyPointCloud(*map_temp, *map_final);


}
    

void ugv_position::search_start(const pcl::PointCloud<pcl::PointXYZI>::Ptr in_cloud, const pcl::PointCloud<pcl::PointXYZI>::Ptr in_map)
{
    float min_score = std::numeric_limits<float>::max();
    location_posture loca_pos_error;
     
    readData();

    std::cout << "initial_point.x = " << initial_point.x << std::endl;
    std::cout << "initial_point.y = " << initial_point.y << std::endl;
    std::cout << "initial_point.z = " << initial_point.z << std::endl;
    float i,j=0;
        location_posture pos_temp;
        Eigen::Translation3f tf_trans(initial_point.x+i, initial_point.y+j, 0);
        Eigen::AngleAxisf rot_z(initial_point.z, Eigen::Vector3f::UnitZ());
        pos_temp.transfer_matrix = (tf_trans * rot_z).matrix();

        pcl::PointCloud<pcl::PointXYZI>::Ptr out_cloud(new pcl::PointCloud<pcl::PointXYZI>);
        for (size_t i = 0; i < 30; i++)
        {
            NDT(in_cloud, in_map, pos_temp, out_cloud);
            if(car_position_posture.fitness_score<min_score)
            {
                //cout<<"ij= "<<i<<","<<j<<endl;
                min_score=car_position_posture.fitness_score;
                loca_pos_error.transfer_matrix=car_position_posture.transfer_matrix;
            }
        }
            
    //     }
    // }
   car_position_posture.transfer_matrix=loca_pos_error.transfer_matrix;
   car_position_posture.fitness_score=min_score;
   cout<<"min_score:"<<car_position_posture.fitness_score<<endl;
}

void ugv_position::clip_above(double clip_height, double z_remove_height, const pcl::PointCloud<pcl::PointXYZI>::Ptr in,
                             const pcl::PointCloud<pcl::PointXYZI>::Ptr out)
{
    pcl::ExtractIndices<pcl::PointXYZI> cliper;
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

void ugv_position::down_sampling(double filter_size,double distance, const pcl::PointCloud<pcl::PointXYZI>::Ptr in, const pcl::PointCloud<pcl::PointXYZI>::Ptr out)
{
    pcl::ExtractIndices<pcl::PointXYZI> cliper;
    cliper.setInputCloud(in);
    pcl::VoxelGrid<pcl::PointXYZI> sor;
    sor.setInputCloud(in);
    pcl::PointIndices indices;
    pcl::PointCloud<pcl::PointXYZI>::Ptr clip(new pcl::PointCloud<pcl::PointXYZI>);
#pragma omp for
    for (size_t i = 0; i < in->points.size(); i++)
    {
        if (sqrt(in->points[i].x*in->points[i].x+in->points[i].y*in->points[i].y)>distance)
        {
            indices.indices.push_back(i);
        }
    }
    sor.setIndices(boost::make_shared<pcl::PointIndices>(indices)); 
    sor.setLeafSize(filter_size, filter_size, filter_size);
    sor.filter(*out);
    cliper.setIndices(boost::make_shared<pcl::PointIndices>(indices));
    cliper.setNegative(true); //ture to remove the indices
    cliper.filter(*clip);
    // cout<<"clip :"<<clip->size()<<endl;
    *out+=*clip;
}

void ugv_position::remove_nan_pt(const pcl::PointCloud<pcl::PointXYZI>::Ptr  in, const pcl::PointCloud<pcl::PointXYZI>::Ptr out)
{
    pcl::ExtractIndices<pcl::PointXYZI> cliper;
    cliper.setInputCloud(in);
    pcl::PointIndices indices;
#pragma omp for
    for (size_t i = 0; i < in->points.size(); i++)
    {
        if (std::isnan(in->points[i].x) || std::isinf(in->points[i].x) ||
        std::isnan(in->points[i].y) || std::isinf(in->points[i].y) ||
        std::isnan(in->points[i].z) || std::isinf(in->points[i].z))
    {
        indices.indices.push_back(i);
    }
    }
    cliper.setIndices(boost::make_shared<pcl::PointIndices>(indices));
    cliper.setNegative(true); //ture to remove the indices
    cliper.filter(*out);
}

void ugv_position::remove_close_pt(double min_distance, const pcl::PointCloud<pcl::PointXYZI>::Ptr  in, const pcl::PointCloud<pcl::PointXYZI>::Ptr out)
{
    pcl::ExtractIndices<pcl::PointXYZI> cliper;
    cliper.setInputCloud(in);
    pcl::PointIndices indices;
#pragma omp for
    for (size_t i = 0; i < in->points.size(); i++)
    {
        double distance = sqrt((in->points[i].x + 3.0)* (in->points[i].x + 3.0)+ in->points[i].y * in->points[i].y);

        if (distance < min_distance || distance > max_distance_)
        {
            indices.indices.push_back(i);
        }
    }
    cliper.setIndices(boost::make_shared<pcl::PointIndices>(indices));
    cliper.setNegative(true); //ture to remove the indices
    cliper.filter(*out);
}
void ugv_position::remove_close_pt_bus(double length, double width, pcl::PointCloud<pcl::PointXYZI>::Ptr  in, const pcl::PointCloud<pcl::PointXYZI>::Ptr out)
{
    pcl::ExtractIndices<pcl::PointXYZI> cliper;
    cliper.setInputCloud(in);
    pcl::PointIndices indices;
#pragma omp for
    for (size_t i = 0; i < in->points.size(); i++)
    {
       if(abs(in->points[i].x)<length && abs(in->points[i].y)<width)
       {
          indices.indices.push_back(i);
       }
    }
    cliper.setIndices(boost::make_shared<pcl::PointIndices>(indices));
    cliper.setNegative(true); //ture to remove the indices
    cliper.filter(*out);
}


void ugv_position::cloudCliper(const pcl::PointCloud<pcl::PointXYZI>::Ptr in, const pcl::PointCloud<pcl::PointXYZI>::Ptr out, pcl::PointXYZI centerPos, int cliperSize)
{
    pcl::ExtractIndices<pcl::PointXYZI> cliper;
    cliper.setInputCloud(in);
    pcl::PointIndices indices;
#pragma omp for
    for (size_t i = 0; i < in->points.size(); i++)
    {
        if(in->points[i].x>centerPos.x+cliperSize||in->points[i].y>centerPos.y+cliperSize
                ||in->points[i].x<centerPos.x-cliperSize||in->points[i].y<centerPos.y-cliperSize)
        {
            indices.indices.push_back(i);
        }
    }
    cliper.setIndices(boost::make_shared<pcl::PointIndices>(indices));
    cliper.setNegative(true); //ture to remove the indices
    cliper.filter(*out);
}

void ugv_position::NDT(const pcl::PointCloud<pcl::PointXYZI>::Ptr input_cloud, const pcl::PointCloud<pcl::PointXYZI>::Ptr target_in,
                       location_posture in_pos, pcl::PointCloud<pcl::PointXYZI>::Ptr output_cloud)
{
    pcl::PointCloud<pcl::PointXYZI>::Ptr targetClipered(new pcl::PointCloud<pcl::PointXYZI>);
    cloudCliper(target_in, targetClipered, car_position_posture.car_pos, max_distance_);//裁减map
    pcl::PointCloud<pcl::PointXYZI>::Ptr inClipered(new pcl::PointCloud<pcl::PointXYZI>);
    pcl::PointXYZI O;
    O.x=0;
    O.y=0;
    cloudCliper(input_cloud, inClipered, O, max_distance_);//裁减matching_cloud
    
    // pcl::NormalDistributionsTransform<pcl::PointXYZI, pcl::PointXYZI> ndt;
    // ndt.setTransformationEpsilon(0.0005); // 两次变换之间允许的最大值,用于判断是否收敛,作为迭代计算完成的阈值; =0.01
    // ndt.setMaximumIterations(100); // 最大迭代次数,超过则停止计算; =30
    // ndt.setStepSize(0.2); // 牛顿法优化的最大步长; =0.1
    // ndt.setResolution(1.5); // voxel的边长大小,过小造成内存占用过高,过大会导致误差偏大; =1.0
    // ndt.setInputSource(inClipered);  // 输入source点云
    // ndt.setInputTarget (targetClipered);
    // ndt.align (*output_cloud, in_pos.transfer_matrix);
    // if(!ndt.hasConverged())
    // {
    //     ROS_INFO("meiyou shoulian\n");
    // }
    // for(int i = 0;i<inClipered->points.size();i++)
    // {
    //     inClipered->points[i].z = 0;
    // }
    //omp-ndt对象创建
     pclomp::NormalDistributionsTransform<pcl::PointXYZI, pcl::PointXYZI> ndt;
    // 两次变换之间允许的最大值,用于判断是否收敛,作为迭代计算完成的阈值,设为0.05
    ndt.setTransformationEpsilon(0.001);
    // 最大迭代步长，设为0.1
    ndt.setStepSize(0.2);
    ndt.setNumThreads(2);
    // 分辨率，设为2.0
    ndt.setResolution(1.5);
    // 最大迭代速度，设为100
    ndt.setMaximumIterations(100);
    // 配准方法，设为pclomp::DIRECT7
    ndt.setNeighborhoodSearchMethod(pclomp::DIRECT7);
    ndt.setInputSource(inClipered); // 输入source点云
    ndt.setInputTarget(targetClipered);
    ndt.align(*output_cloud, in_pos.transfer_matrix);

    car_position_posture.fitness_score=ndt.getFitnessScore ();
    car_position_posture.transfer_matrix= ndt.getFinalTransformation();
    tf::Matrix3x3 mat_l;
    mat_l.setValue(static_cast<double>(car_position_posture.transfer_matrix(0, 0)), static_cast<double>(car_position_posture.transfer_matrix(0, 1)), static_cast<double>(car_position_posture.transfer_matrix(0, 2)),
                   static_cast<double>(car_position_posture.transfer_matrix(1, 0)), static_cast<double>(car_position_posture.transfer_matrix(1, 1)), static_cast<double>(car_position_posture.transfer_matrix(1, 2)),
                   static_cast<double>(car_position_posture.transfer_matrix(2, 0)), static_cast<double>(car_position_posture.transfer_matrix(2, 1)), static_cast<double>(car_position_posture.transfer_matrix(2, 2)));

    mat_l.getRPY(car_position_posture.roll, car_position_posture.pitch, car_position_posture.yaw);

    car_position_posture.car_pos.x = car_position_posture.transfer_matrix(0, 3);
    car_position_posture.car_pos.y = car_position_posture.transfer_matrix(1, 3);
    car_position_posture.car_pos.z = 0;

    car_position_posture1.x = car_position_posture.car_pos.x-L1*cos(car_position_posture.yaw);
    car_position_posture1.y = car_position_posture.car_pos.y-L1*sin(car_position_posture.yaw);
    car_position_posture1.z = 0;
    
    car_position_posture_2d.x = car_position_posture.car_pos.x ;
    car_position_posture_2d.y = car_position_posture.car_pos.y ;
    car_position_posture_2d.yaw = car_position_posture.yaw ;
    
    // tf::Quaternion quaternion;
    // mat_l.getRotation(quaternion);

    // car_path_.header = point_cloud_header_;
    // car_path_.header.frame_id = "velodyne";
    // geometry_msgs::PoseStamped pose;
    // pose.header = car_path_.header;
    // pose.pose.orientation.w = quaternion.w();
    // pose.pose.orientation.x = quaternion.x();
    // pose.pose.orientation.y = quaternion.y();
    // pose.pose.orientation.z = quaternion.z();

    // pose.pose.position.x = car_position_posture.car_pos.x;
    // pose.pose.position.y = car_position_posture.car_pos.y;
    // pose.pose.position.z = 0;
    
    
    if(LOCK_setstart==2)
        //car_path_.poses.push_back(pose);
        if(trajectory->points.size()<100)
        trajectory->points.push_back(car_position_posture.car_pos);
        else
        {
            float dis = sqrt(pow(car_position_posture.car_pos.x-trajectory->points.back().x,2)
                            +pow(car_position_posture.car_pos.y-trajectory->points.back().y,2));
            if (dis>0.1)
            {
                cout<<"dis:"<<dis<<endl;
                trajectory->points.push_back(car_position_posture.car_pos);
                trajectory->points.erase(trajectory->points.begin(), trajectory->points.begin() + 1);
            // Update the width and height
                trajectory->width = 100;
                trajectory->height = 1;  // Set height to 1 if it's a single row
                trajectory->is_dense = true;  // Set to true if no invalid points
            }
            
        }
        
    pcl::transformPointCloud (*input_cloud, *output_cloud, car_position_posture.transfer_matrix);
//    pcl::io::savePCDFileASCII ("/home/wxz/Desktop/room_scan2_transformed.pcd", *output_cloud);
}


/////////////////// Barrier Avoidance Start ///////////////////
void ugv_position::pointcloudCliper(const pcl::PointCloud<pcl::PointXYZI>::Ptr in,
                      pcl::PointCloud<pcl::PointXYZI>::Ptr out,
                      const location_posture &car_position_posture,
                      const double cliperSizex ,const double cliperSizey , const int cliperAngle)
{
    pcl::PointXYZI centerPoint;
    centerPoint.x = car_position_posture.car_pos.x;
    centerPoint.y = car_position_posture.car_pos.y;
    pcl::ExtractIndices<pcl::PointXYZI> cliper;
    cliper.setInputCloud(in);
    pcl::PointIndices indices;
#pragma omp for
    for (size_t i = 0; i < in->points.size(); i++)
    {
        double delta_y_barrier_car = centerPoint.y - in->points[i].y;
        double delta_x_barrier_car = in->points[i].x - centerPoint.x;
        double angle_barrier_car = atan2(-delta_y_barrier_car, delta_x_barrier_car);
        double barrierAngleDis=angle_barrier_car-car_position_posture.yaw;
        if (in->points[i].x > centerPoint.x + cliperSizex || in->points[i].y > centerPoint.y + cliperSizey ||
            in->points[i].x < centerPoint.x - cliperSizex || in->points[i].y < centerPoint.y - cliperSizey ||
            fabs(angle_barrier_car - car_position_posture.yaw) > (cliperAngle * M_PI / 180))
        {
            indices.indices.push_back(i);
        }
    }
    cliper.setIndices(boost::make_shared<pcl::PointIndices>(indices));
    cliper.setNegative(true); //ture to remove the indices
    cliper.filter(*out);
    
}

void ugv_position::pointcloudCliper_original(const pcl::PointCloud<pcl::PointXYZI>::Ptr in,
                      pcl::PointCloud<pcl::PointXYZI>::Ptr out,
                      const double cliperSizex ,const double cliperSizey , const int cliperAngle)
{
    pcl::ExtractIndices<pcl::PointXYZI> cliper;
    cliper.setInputCloud(in);
    pcl::PointIndices indices;
#pragma omp for
    for (size_t i = 0; i < in->points.size(); i++)
    {
        double angle_barrier_car = atan2(in->points[i].y, in->points[i].x);
        double barrierAngleDis=angle_barrier_car-car_position_posture.yaw;
        if (in->points[i].x > cliperSizex || in->points[i].y > cliperSizey ||
            in->points[i].x < - cliperSizex || in->points[i].y < - cliperSizey ||
            fabs(angle_barrier_car) > (cliperAngle * M_PI / 180))
        {
            indices.indices.push_back(i);
        }
    }
    cliper.setIndices(boost::make_shared<pcl::PointIndices>(indices));
    cliper.setNegative(true); //ture to remove the indices
    cliper.filter(*out);
}

void ugv_position::pointcloudCliper_low(const pcl::PointCloud<pcl::PointXYZI>::Ptr in,
                          pcl::PointCloud<pcl::PointXYZI>::Ptr out,
                          const location_posture &car_position_posture,
                          const double cliperSize, const int cliperAngle, const double height)
{
    pcl::PointXYZI centerPoint;
    centerPoint.x = car_position_posture.car_pos.x;
    centerPoint.y = car_position_posture.car_pos.y;
    for (int i = 0; i < in->points.size(); i++)
    {
        if ((centerPoint.x - cliperSize < in->points[i].x && in->points[i].x < centerPoint.x + cliperSize) &&
            (centerPoint.y - cliperSize < in->points[i].y && in->points[i].y < centerPoint.y + cliperSize) &&
            in->points[i].z < height)
        {
            double delta_y_barrier_car = centerPoint.y - in->points[i].y;
            double delta_x_barrier_car = in->points[i].x - centerPoint.x;
            double angle_barrier_car = atan2(-delta_y_barrier_car, delta_x_barrier_car);
            double barrierAngleDis = angle_barrier_car - car_position_posture.yaw;
            if (fabs(barrierAngleDis) > M_PI)
            {
                barrierAngleDis = 2 * M_PI - fabs(barrierAngleDis);
            }
            if (fabs(barrierAngleDis) < (cliperAngle * M_PI / 180))
            {
                out->points.push_back(in->points[i]);
            }
        }
    }
}

void ugv_position::pointcloudCliper_optim(const pcl::PointCloud<pcl::PointXYZI>::Ptr in,
                            pcl::PointCloud<pcl::PointXYZI>::Ptr out,
                            const location_posture &car_position_posture,
                            const double cliperSize, const int cliperAngle)
{
    pcl::PointXYZI centerPoint;
    centerPoint.x = car_position_posture.car_pos.x;
    centerPoint.y = car_position_posture.car_pos.y;
    for (int i = 0; i < in->points.size(); i++)
    {
        if ((centerPoint.x - cliperSize < in->points[i].x && in->points[i].x < centerPoint.x + cliperSize) &&
            (centerPoint.y - cliperSize < in->points[i].y && in->points[i].y < centerPoint.y + cliperSize))
        {

            double delta_y_barrier_car = centerPoint.y - in->points[i].y;
            double delta_x_barrier_car = in->points[i].x - centerPoint.x;
            double dis = sqrt(pow(delta_y_barrier_car, 2) + pow(delta_x_barrier_car, 2));
            if (dis < 1.5)
            {
                out->points.push_back(in->points[i]);
                continue;
            }
            double angle_barrier_car = atan2(-delta_y_barrier_car, delta_x_barrier_car);
            double barrierAngleDis = angle_barrier_car - car_position_posture.yaw;
            if (fabs(barrierAngleDis) > M_PI)
            {
                barrierAngleDis = 2 * M_PI - fabs(barrierAngleDis);
            }
            if (fabs(barrierAngleDis) < (cliperAngle * M_PI / 180))
            {
                out->points.push_back(in->points[i]);
            }
        }
    }
}

void ugv_position::obj_expansion(std::vector<Detected_Obj> &obj_list_map , pcl::PointCloud<pcl::PointXYZI>::Ptr bound)
{
    for(int i=0; i<obj_list_map.size(); i++)//遍历每个障碍物
    {
        float expansion_size=ugv_half_disgonal+ugv_safe_dis;//扩大的尺寸=无人车质心到无人车边缘距离+无人车安全距离；0.2+0.2
        obj_list_map[i].max_point_.x+=expansion_size;
        obj_list_map[i].min_point_.x-=expansion_size;
        obj_list_map[i].max_point_.y+=expansion_size;
        obj_list_map[i].min_point_.y-=expansion_size;      //对每个障碍物进行膨胀处理

        int num_obj_x=(obj_list_map[i].max_point_.x-obj_list_map[i].min_point_.x)*100;
        int num_obj_y=(obj_list_map[i].max_point_.y-obj_list_map[i].min_point_.y)*100;
        //以cm为精度，将障碍物画成长方形，障碍物已经过膨胀
        for (int j=0; j<num_obj_x; j++)//画障碍物的上下两条边
        {
           pcl::PointXYZI temp;
           temp.x=obj_list_map[i].min_point_.x+0.01*j;
           temp.y=obj_list_map[i].min_point_.y;
           bound->points.push_back(temp);
           pcl::PointXYZI temp1;
           temp1.x=obj_list_map[i].min_point_.x+0.01*j;
           temp1.y=obj_list_map[i].max_point_.y;
           bound->points.push_back(temp1);
        }
        for (int j=0; j<num_obj_y; j++)//画障碍物的左右两条边
        {
           pcl::PointXYZI temp;
           temp.x=obj_list_map[i].min_point_.x;
           temp.y=obj_list_map[i].min_point_.y+0.01*j;
           bound->points.push_back(temp);
           pcl::PointXYZI temp1;
           temp1.x=obj_list_map[i].max_point_.x;
           temp1.y=obj_list_map[i].min_point_.y+0.01*j;
           bound->points.push_back(temp1);
        }
    }
    //pcl::copyPointCloud(*bound, *bound_1);
}

float get_dy(pcl::PointXYZI p0,pcl::PointXYZI p1)
{
    return (p1.y-p0.y)/(p1.x-p0.x);
}

float get_dyy(pcl::PointXYZI p0,pcl::PointXYZI p1,pcl::PointXYZI p2)
{
    double h0 = p1.x - p0.x;
    double h1 = p2.x - p1.x;

    double d0 = get_dy(p0,p1);  // 一阶导数差分
    double d1 = get_dy(p1,p2);

    // 二阶导数估算
    double d2 = 2 * (d1 - d0) / (h0 + h1);

    return d2;
}

double factorial(int n)
{
    if (n <= 1)
        return 1;
    return factorial(n - 1) * n;
}

double C_n_i(int n,int i)
{
    return factorial(n) / (factorial(i) * factorial(n - i));
}

double B_i_n(int i,int n,double t)
{
    return C_n_i(n,i)*pow(t,i)*pow(1-t,n-i);
}

// Ps为节点集合，t为一个步长
pcl::PointXYZI bezierCommon(pcl::PointCloud<pcl::PointXYZI>::Ptr Ps, double t)
{

    if (Ps->points.size() == 1)
        return Ps->points[0];
    vector<Eigen::Vector2d> points_xy;//ps
    
    for (size_t i = 0; i < Ps->size(); ++i)
    {
        Eigen::Vector2d point_xy_temp;
        point_xy_temp << Ps->points[i].x, Ps->points[i].y;
        points_xy.push_back(point_xy_temp);
    }
    Eigen::Vector2d p_t(0.0, 0.0);
    Eigen::Vector2d p_t_k(0.0, 0.0);
    Eigen::Vector2d p_t_kk(0.0, 0.0);
    pcl::PointXYZI p_t_pcl;
    double curvature=0;

    int n = points_xy.size() - 1;
    for (int i = 0; i < points_xy.size(); i++)
    {
        p_t += C_n_i(n,i) * pow((1 - t), (n - i)) * pow(t, i) * points_xy[i];
    }

    p_t_pcl.x=p_t(0);
    p_t_pcl.y=p_t(1);
    p_t_pcl.z=0.0;
    p_t_pcl.intensity=1;

    return p_t_pcl;
}

//  pc_local_line为所有点集合
// 找到路线中，符合离目标点一定距离的点的下标,distance想要的距离点，begin从那个点开始遍历，sequence顺查，倒查
int get_aim_point(float distance, pcl::PointCloud<pcl::PointXYZI>::Ptr pc_local_line, int begin , bool sequence )
{
    float num_dis = 0;
    int index = 0;
    if (sequence)
    {
        for (int i = begin; i < pc_local_line->points.size() - 1; i++)
        {
            num_dis += sqrt(pow((pc_local_line->points[i + 1].x - pc_local_line->points[i].x), 2) + pow((pc_local_line->points[i + 1].y - pc_local_line->points[i].y), 2));
            if (num_dis >= distance)
            {
                index = i + 1;
                break;
            }
        }
        if (num_dis < distance)
        {
            index = pc_local_line->points.size() - 1;
        }
        return index;
    }
    else
    {
        for (int i = begin; i > 0; i--)
        {
            num_dis += sqrt(pow((pc_local_line->points[i].x - pc_local_line->points[i - 1].x), 2) + pow((pc_local_line->points[i].y - pc_local_line->points[i - 1].y), 2));
            if (num_dis >= distance)
            {
                index = i - 1;
                break;
            }
        }
        if (num_dis < distance)
        {
            index = 0;
        }
        return index;
    }
}

// pc_local_line所有点集合
//  获得离目标点在路径上最近的点下标,base_pose为目标点,pc_local_line为路径，d为偏置项（d为正数）代表寻找车前d米的点
int get_closest_point(pcl::PointXYZI base_pose, pcl::PointCloud<pcl::PointXYZI>::Ptr pc_local_line)
{
    float min_distance = std::numeric_limits<float>::max();
    int index = 0;

    for (int i = 0; i < pc_local_line->points.size(); i++)
    {
        float dx = (base_pose.x) - pc_local_line->points[i].x;
        float dy = (base_pose.y) - pc_local_line->points[i].y;
        float distance = sqrt(dx * dx + dy * dy);
        if (distance < min_distance)
        {
            min_distance = distance;
            index = i;
        }
    }
    return index;
}
// straight_line直线点，diatant前后距离，base_pose，基准点，以此点查找前后distant的点;次函数得到弯道处的三个点
pcl::PointCloud<pcl::PointXYZI>::Ptr get_bezier(pcl::PointCloud<pcl::PointXYZI>::Ptr straight_line, float distant, pcl::PointCloud<pcl::PointXYZI>::Ptr total_node)
{
    cout<<"get_bezier"<<endl;
    pcl::PointCloud<pcl::PointXYZI>::Ptr  curve(new pcl::PointCloud<pcl::PointXYZI>);
    for(int i=total_node->points.size()-2;i<total_node->points.size()-1;i++)
    {
        pcl::PointCloud<pcl::PointXYZI>::Ptr bezier_node_new(new pcl::PointCloud<pcl::PointXYZI>);
        int index_base, index_forword, index_back;
        index_base = get_closest_point(total_node->points[i], straight_line);
        index_forword = get_aim_point(distant, straight_line, index_base,true);
        index_back = get_aim_point(distant, straight_line, index_base, false);
        bezier_node_new->points.push_back(straight_line->points[index_back]);
        bezier_node_new->points.push_back(straight_line->points[index_base]);
        bezier_node_new->points.push_back(straight_line->points[index_forword]);

        curve= get_bezier_line(bezier_node_new,index_forword-index_back-1);
        cout<<"index_forword:"<<index_forword<<" "<<"index_back:"<<index_back<<" " <<"base:"<<index_base<<endl;
        straight_line->points.erase(straight_line->points.begin() + index_back+1,straight_line->points.begin()+index_forword);
        straight_line->points.insert(straight_line->points.begin() + index_back+1,curve->points.begin(),curve->points.end());
        cout<<"successful insert!"<<endl;
        curve->points.clear();
        bezier_node_new->points.clear();
        
    }
    

    return straight_line;
}

pcl::PointCloud<pcl::PointXYZI>::Ptr get_bezier_line(pcl::PointCloud<pcl::PointXYZI>::Ptr Ps, int num)
{
    cout<<"get_bezier_line"<<endl;
    pcl::PointXYZI temp;
    pcl::PointCloud<pcl::PointXYZI>::Ptr bezier_line_output(new pcl::PointCloud<pcl::PointXYZI>);
    temp.x = 0;
    temp.y = 0;
    for (int t = 0; t < num; t++)
    {
        temp = bezierCommon(Ps, (double)t / num);
        bezier_line_output->points.push_back(temp);
    }
    return bezier_line_output;
}

//*******************************************************

void ugv_position::pub_cloud(pcl::PointCloud<pcl::PointXYZI>::Ptr in_cloud, ros::Publisher Publisher)
{
    sensor_msgs::PointCloud2 ros_msgs;
    pcl::toROSMsg(*in_cloud, ros_msgs);
    ros_msgs.header =point_cloud_header_ ;
    ros_msgs.header.frame_id = "velodyne";
    ros_msgs.header.stamp = ros::Time::now();
    Publisher.publish(ros_msgs);
}
void ugv_position::pub_nav_path(nav_msgs::Path &path, ros::Publisher Publisher)
{
    path.header =point_cloud_header_ ;
    path.header.frame_id = "velodyne";
    path.header.stamp = ros::Time::now();
    Publisher.publish(path);
}

void ugv_position::pub_cloud_2d(planning_msgs::car_info &pose2d, ros::Publisher Publisher)
{
    pose2d.header = point_cloud_header_;
    pose2d.header.frame_id = "velodyne";
    pose2d.header.stamp = ros::Time::now();
    Publisher.publish(pose2d);
    //printf("pose.x = %f   pose.y = %f  pose.thera = %g\n",pose2d.x ,pose2d.y,pose2d.theta);
}

void ugv_position::pub_stop(std_msgs::Float32 &stop, ros::Publisher Publisher)
{

    Publisher.publish(stop);
    //printf("pose.x = %f   pose.y = %f  pose.thera = %g\n",pose2d.x ,pose2d.y,pose2d.theta);
}
void ugv_position::Global_path_planner(pcl::PointCloud<pcl::PointXYZI>::Ptr in_cloud)
{
    if(0==LOCK_setstart)
    {
        
            search_start(in_cloud, map_final);

        LOCK_setstart=2;

        cout<<"end search_start"<<endl;
    }
}

void ugv_position::callback_zone_l(const sensor_msgs::PointCloud2 &zone)
{
    
   predict_danger_zone_l->clear();
   pcl::fromROSMsg(zone, *predict_danger_zone_l);

}

void ugv_position::callback_zone_r(const sensor_msgs::PointCloud2 &zone)
{
    
   predict_danger_zone_r->clear();
   pcl::fromROSMsg(zone, *predict_danger_zone_r);

}

void ugv_position::callback2(const sensor_msgs::PointCloud2 &line_)
{
    
   line_global->clear();
   pcl::fromROSMsg(line_, *line_global);

}

void ugv_position::camera_callback(const sensor_msgs::PointCloud2 &in_cloud)
{
    std::lock_guard<std::mutex> lock(mtx);  // 上锁
    pcl::PointCloud<pcl::PointXYZ>::Ptr camera_data_temp(new pcl::PointCloud<pcl::PointXYZ>);
    camera_data->clear();
    pcl::fromROSMsg(in_cloud, *camera_data_temp);
    cout<<"11camera_data_temp:"<<camera_data_temp->size()<<endl;
    for (const auto& point : camera_data_temp->points) {
        pcl::PointXYZI new_point;
        new_point.x = point.x;
        new_point.y = point.y;
        new_point.z = point.z;
        new_point.intensity = 0.0f; // 将 intensity 设置为0

        // 将新点添加到 camera_data 中
        camera_data->points.push_back(new_point);
    }
        cout<<"camera_callback:"<<camera_data->size()<<endl;

}

void ugv_position::camera_back_callback(const sensor_msgs::PointCloud2 &in_cloud)
{
    std::lock_guard<std::mutex> lock(mtx);  // 上锁
    pcl::PointCloud<pcl::PointXYZ>::Ptr camera_data_temp(new pcl::PointCloud<pcl::PointXYZ>);
    camera_data_back->clear();
    pcl::fromROSMsg(in_cloud, *camera_data_temp);
    cout<<"11camera_data_temp:"<<camera_data_temp->size()<<endl;
    for (const auto& point : camera_data_temp->points) {
        pcl::PointXYZI new_point;
        new_point.x = point.x;
        new_point.y = point.y;
        new_point.z = point.z;
        new_point.intensity = 0.0f; // 将 intensity 设置为0

        // 将新点添加到 camera_data 中
        camera_data_back->points.push_back(new_point);
    }
        cout<<"camera_back_callback:"<<camera_data_back->size()<<endl;

}


void ugv_position::radarcallback(const radar::sensorData::ConstPtr &sensorData)
{
    cout<<"again"<<endl;
    static bool flag = false;
    uint8_t id = 0;
    radar_barrier->clear();
    radar_barrier_watch->clear();
    radar::sensorData::Ptr radar_date;
    
    radar_date->sensorType = sensorData->sensorType;
    radar_date->timestamp = sensorData->timestamp;
    pcl::PointCloud<pcl::PointXYZI>::Ptr radar_predict(new pcl::PointCloud<pcl::PointXYZI>);
    for(int i = 0;i<sensorData->obj_ID.size();i++)
    {
        float x = sensorData->X[i]*cos(car_position_posture.yaw)-sensorData->Y[i]*sin(car_position_posture.yaw)+car_position_posture.car_pos.x;
        float y = sensorData->X[i]*sin(car_position_posture.yaw)+sensorData->Y[i]*cos(car_position_posture.yaw)+car_position_posture.car_pos.y;
        float vx = sensorData->Vx[i]*cos(car_position_posture.yaw)-sensorData->Vy[i]*sin(car_position_posture.yaw);
        float vy = sensorData->Vx[i]*sin(car_position_posture.yaw)+sensorData->Vy[i]*cos(car_position_posture.yaw);
        float vvx = sensorData->VVx[i]*cos(car_position_posture.yaw)-sensorData->VVy[i]*sin(car_position_posture.yaw);
        float vvy = sensorData->VVx[i]*sin(car_position_posture.yaw)+sensorData->VVy[i]*cos(car_position_posture.yaw);

        radar_date->obj_ID.push_back(id);
        radar_date->X.push_back(x);
        radar_date->Y.push_back(y);
        radar_date->Vx.push_back(vx);
        radar_date->Vy.push_back(vy);
        radar_date->VVx.push_back(vvx);
        radar_date->VVy.push_back(vvx);
        radar_date->DynProp.push_back(sensorData->DynProp[i]);
        radar_date->RCS.push_back(sensorData->RCS[i]);
        radar_date->rLength.push_back(sensorData->rLength[i]);
        radar_date->rWidth.push_back(sensorData->rWidth[i]);
        id++;  
    }
    int num = sensorData->obj_ID.size();
    float time = 5.0;
    for(int i = 0; i<num ; i++)
    {
        pcl::PointXYZI points;
        float vx = sensorData->Vx[i];
        float vy = sensorData->Vy[i];
        float vvx = sensorData->VVx[i];
        float vvy = sensorData->VVy[i];
        float v = sqrt(vx*vx+vy*vy);
        float r_yaw = atan2(vy,vx);
        float x = sensorData->X[i];
        float y = sensorData->Y[i];
        float s = sqrt(x*x+y*y);
        points.x = sensorData->X[i];
        points.y = sensorData->Y[i];
        points.z = v;
        points.intensity = r_yaw;
        radar_barrier->push_back(points);
        points.z = 0;
        points.intensity = 0;
        radar_barrier_watch->push_back(points);

        for(float t = 0 ; t<time ; t = t+0.1)
        {
            pcl::PointXYZI points_p;
            points_p.x = sensorData->X[i]+vx*t;
            points_p.y = sensorData->Y[i]+vy*t;
            points_p.z = 0;
            radar_predict->push_back(points_p);
        }
    }
    pcl::transformPointCloud (*radar_predict, *radar_predict, car_position_posture.transfer_matrix);
    pcl::transformPointCloud (*radar_barrier, *radar_barrier, car_position_posture.transfer_matrix);
    pcl::transformPointCloud (*radar_barrier_watch, *radar_barrier_watch, car_position_posture.transfer_matrix);
    pub_radar_barrier.publish(*radar_date);
    pub_cloud(radar_predict,pub_radar_predict);
    pub_cloud(radar_barrier_watch,pub_radar_barrier_watch);
    
}

void ugv_position::scancallback(const sensor_msgs::PointCloud2 &in_cloud_ptr)
{
    ros::Time start_time = ros::Time::now();
    point_cloud_header_=in_cloud_ptr.header;
    pcl::PointCloud<pcl::PointXYZI>::Ptr current_pc_ptr(new pcl::PointCloud<pcl::PointXYZI>);
    pcl::fromROSMsg(in_cloud_ptr, *current_pc_ptr);
    pcl::PointCloud<pcl::PointXYZI>::Ptr current_pc_cliped(new pcl::PointCloud<pcl::PointXYZI>);
    clip_above(CLIP_HEIGHT,remove_z, current_pc_ptr, current_pc_cliped); //去Z轴高度
    /************去地面*************/
    pcl::PointCloud<pcl::PointXYZI>::Ptr g_not_ground_pc(new pcl::PointCloud<pcl::PointXYZI>);
    remove_ground(current_pc_cliped,g_not_ground_pc); //去nan点，去最近点
    /************降采样*************/
    pcl::PointCloud<pcl::PointXYZI>::Ptr no_ground_cloud_ptr_filtered_ndt(new pcl::PointCloud<pcl::PointXYZI>);
    down_sampling(0.4,0.0, g_not_ground_pc, no_ground_cloud_ptr_filtered_ndt);
    /************第一次配准*************/
    Global_path_planner(no_ground_cloud_ptr_filtered_ndt);
    //cout<<"LOCK_setstart="<<LOCK_setstart<<endl;
    pcl::PointCloud<pcl::PointXYZI>::Ptr matching_point_ndt(new pcl::PointCloud<pcl::PointXYZI>); //匹配点云
    // ros::Time start_time = ros::Time::now();
    if(2==LOCK_setstart) 
    NDT(no_ground_cloud_ptr_filtered_ndt, map_final, car_position_posture, matching_point_ndt);
    // ros::Time end_time = ros::Time::now();
    // ros::Duration duration = end_time - start_time;
    // double seconds = duration.toSec();
    // cout<<"time = "<<seconds<<endl;
    
    /************NDT配准效果*************/
    static int ndt_score_counter = 0;
    if (ndt_score_counter < 100 && car_position_posture.fitness_score > 2)
    {
        ndt_score_counter++;
    }
    else
    {
        if (ndt_score_counter >= 100)
        {
            cout <<"[Warning for BUS stopping] Inaccurate LiDAR localization " << endl;
        }
        ndt_score_counter = 0;
    }

    /************降采样*************/
    pcl::PointCloud<pcl::PointXYZI>::Ptr no_ground_cloud_ptr_filtered(new pcl::PointCloud<pcl::PointXYZI>);
    down_sampling(0.1,2.0, g_not_ground_pc, no_ground_cloud_ptr_filtered);
    pcl::PointCloud<pcl::PointXYZI>::Ptr no_ground_track(new pcl::PointCloud<pcl::PointXYZI>); //匹配点云
    pointcloudCliper_original(no_ground_cloud_ptr_filtered,no_ground_track,6,6,180);
    *no_ground_track += *camera_data + *camera_data_back;
     /************画出车的轮廓*************/
    pcl::PointCloud<pcl::PointXYZI>::Ptr car_outline_cloud(new pcl::PointCloud<pcl::PointXYZI>);
    car_outline(car_position_posture,car_outline_cloud);
    std_msgs::Float32 stop_flag;
    bool forward_stop = false;
    bool back_stop = false;
    for (size_t i = 0; i < no_ground_track->size(); i++)
    {
        // cout<<"x ,y :"<<no_ground_track->points[i].x<<" "<<no_ground_track->points[i].y<<endl;
        if(no_ground_track->points[i].x<1.0&&no_ground_track->points[i].x>0.5
        &&abs(no_ground_track->points[i].y)<0.4)
        {
            forward_stop = true;
        }else if(no_ground_track->points[i].x<-0.5&&no_ground_track->points[i].x>-1.0
           &&abs(no_ground_track->points[i].y)<0.4)
        {
            back_stop = true;
        }
           
    }
    if(forward_stop)
    {
        stop_flag.data = 1.0;
        if(back_stop)
        {
            stop_flag.data = 3.0;
        }
    }else{
        if(back_stop)
        {
            stop_flag.data = 2.0;
        }
    }
    if(stop_flag.data)
    {
        cout<<"stop_flag.data = "<<stop_flag.data<<endl;
    }
    /************加入相机*************/
    cout<<"no_ground_track1:"<<no_ground_track->size()<<endl;

    // clip_above(-0.2,-0.8, camera_data, camera_data); //去Z轴高度
    
    cout<<"camera_data:"<<camera_data->size()<<endl;
    cout<<"camera_data_back:"<<camera_data_back->size()<<endl;
        cout<<"no_ground_track2:"<<no_ground_track->size()<<endl;

    pcl::PointCloud<pcl::PointXYZI>::Ptr matching_point(new pcl::PointCloud<pcl::PointXYZI>); //匹配点云
    pcl::transformPointCloud (*no_ground_track, *matching_point, car_position_posture.transfer_matrix);

    /************发布话题*************/
    std_msgs::Float32MultiArray array_msg;
    for(int i = 0;i<car_position_posture.transfer_matrix.rows();i++)
    {
        for(int j = 0;j<car_position_posture.transfer_matrix.cols();j++)
        {
            array_msg.data.push_back(car_position_posture.transfer_matrix(i,j));
        }
    }
    pub_car_matrix.publish(array_msg);
    //pub_cloud(matching_point_ndt, pub_matching_points);
    pub_cloud(map_final, pub_map);
    //pub_nav_path(car_path_,pub_line);
    pub_cloud(trajectory, pub_current_car);
    pub_cloud(no_ground_track, pub_no_ground);
    pub_cloud(matching_point, pub_matching_points);
    pub_cloud(car_outline_cloud, pub_car_outline_cloud);
    pub_stop(stop_flag,pub_stop_flag);
    pub_cloud_2d(car_position_posture_2d, pub_car_position_posture);
    ros::Time end_time = ros::Time::now();
    ros::Duration duration = end_time - start_time;
    static double time_max = 0;
    static int num = 0;
  
//     //发布车身和世界坐标系的TF变换
//   static tf::TransformBroadcaster br;
//   geometry_msgs::TransformStamped tfs;
//     //  |----头设置
//     tfs.header.frame_id = global_link;
//     tfs.header.stamp = ros::Time::now();
//     // cout<<"stamp:"<<input_time<<endl;
//     //  |----坐标系 ID
//     cout<<"time11111111111111111111111111111:"<<tfs.header.stamp<<endl;
//     tfs.child_frame_id = car_link;

//     //  |----坐标系相对信息设置
//     tfs.transform.translation.x = car_position_posture.car_pos.x;
//     tfs.transform.translation.y = car_position_posture.car_pos.y;
//     tfs.transform.translation.z = 0.0; 
//     //  |--------- 四元数设置
//     tf2::Quaternion qtn;
//     qtn.setRPY(0,0,car_position_posture.yaw);
//     tfs.transform.rotation.x = qtn.getX();
//     tfs.transform.rotation.y = qtn.getY();
//     tfs.transform.rotation.z = qtn.getZ();
//     tfs.transform.rotation.w = qtn.getW();
//     //  5-3.广播器发布数据
//     br.sendTransform(tfs);

    // 打印程序运行时间
    if(duration.toSec()>time_max&&num>5)
    {
       time_max =  duration.toSec();
    }
    cout<<"程序运行时间:"<<duration.toSec()<<" "<<"最大时间："<<time_max<<endl;
    num++;
    // static int num = 0;
    // if(num%20 == 0)
    // {
    //     num = 0;   
    //     writeData();
    // }
    // num++;
}

int main(int argc, char** argv)
{

  ros::init(argc, argv, "ugv_position");
  ugv_position start_detec;
                  
  ros::MultiThreadedSpinner spinner(4);
 
  spinner.spin();
  outfile_path.close();

  return 0;
}
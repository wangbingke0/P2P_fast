#ifndef __BASIC_CONTROL_H
#define __BASIC_CONTRIL_H
#include <iostream>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <net/if.h>
#include <sys/ioctl.h>
#include <sys/socket.h>
#include <linux/can.h>
#include <linux/can/raw.h>
#include "yaml-cpp/yaml.h"
#include <thread>
#include <pthread.h>
#include <linux/input.h> // input_event
#include <fcntl.h>       // open()
#include <limits.h>
#include <cfloat>
#include <cmath>
#include <vector>
#include <Eigen/Dense>
#include <Eigen/Eigen>
#include <ros/ros.h>
#include <message_filters/subscriber.h>
#include <sensor_msgs/PointCloud2.h>
#include <sensor_msgs/Imu.h>
#include <vector>
#include <cmath>
#include <pcl_conversions/pcl_conversions.h>
#include <pcl/point_cloud.h>
#include <pcl/point_types.h>
#include <geometry_msgs/Pose2D.h>
#include <planning_msgs/car_path.h>
#include <planning_msgs/car_info.h>
#include <std_msgs/Float32.h>
using namespace std;

//////////队列///////////////////////////
std::vector<double> speed;
std::vector<double> timer;


int car_status;
int model_control;
int car_breakdown;
float get_car_speed;
float get_car_turn;
float set_car_speed ;
float set_car_turn ;
int   SWC; // 遥控器SWC
int   flash_light=0;

bool set_model_control = true;
bool car_stop_flag = false;
bool turn_init_flag = false;
double car_yawrate = 0.0;


void init_parameter(string &inpath);
int init_can0();
int can0_get_status(int can0_fd);
void can0_writeUC1_status(int can0_fd);


class pureNode
{
private:
public:
    ros::Subscriber sub1; // 订阅规划路线信息
    ros::Subscriber sub2; // 订阅车位置姿态
    ros::Subscriber sub3; // 订阅车位置姿态
    ros::Subscriber sub4; // 订阅车位置姿态速度car_path信息
    ros::Subscriber sub5; // 订阅车位置姿态速度car_path信息
    ros::Subscriber sub_imu;

    ros::Publisher pub1;
    ros::Publisher pub2; //发布车辆信息
    ros::Publisher pub3;
    ros::Publisher pub4;

    pureNode(ros::NodeHandle &nh);
    // 雷达回调函数，接收AStar的路径信息
    void callBack1(const planning_msgs::car_path::ConstPtr &path);
    void callBack2(const planning_msgs::car_info::ConstPtr &car_pose);
    void callBack3(const std_msgs::Float32::ConstPtr& flag_car_stop);
    void callBack_car_info(const planning_msgs::car_info::ConstPtr& carInfo);
    void ImuCallback(const sensor_msgs::ImuConstPtr& imu_msg_ptr);
    ~pureNode();
};


//*********   LQR参数 ************   
Eigen::MatrixXd Q_L(3,3);
Eigen::MatrixXd R_L(2,2);
float Q_x;
float Q_y;
float Q_yaw;
float R_v;
float R_theta;

int max_epochs=1000;
float min_threshold=0.0001;
Eigen::MatrixXd P_new;
Eigen::MatrixXd P_old;
Eigen::MatrixXd K_LQR;
Eigen::MatrixXd u_LQR_res;
float yaw_offset=0;

//************   LQR部分结束  ************

//车辆真实状态
float x;
float y;
float phi;
float v;
float theta;
float theta_front=0;   //前轮转角


float x_middle;
float y_middle;

//预测状态
float x_k;
float y_k;
float phi_k;
float v_k;
float delta_front_k=0;  
float x_right;
float y_right;
float x_left;
float y_left;
float x_furture;
float y_furture;
float phi_furture;

float predict_time_control=1.0;

pcl::PointCloud<pcl::PointXYZI>::Ptr pc_local_line_predict_l(new pcl::PointCloud<pcl::PointXYZI>());
pcl::PointCloud<pcl::PointXYZI>::Ptr pc_local_line_predict_r(new pcl::PointCloud<pcl::PointXYZI>());

float car_stop=0.0;

//车辆参数
float L = 0.65;//车轴
float L_mid =0.325;//车轴中点到车前
float L_head=0.49;
float T = 0.1;
float L_width=0.75;//车宽

float Car_front_angle=0;


int Nx = 3;
int Nu = 2;
int Np;
int Nc;
float row;

float u_bound1;
float u_bound2;
float delta1;
float delta2;
float Q_a;
float R_a;

float x_r;//x坐标参考
float y_r;
float phi_r;
float V_r=0.5;// 参考速度m/s
float theta_r;

int index_car_head;
float heading_offset=0;
float delta_offset=0;

int flag_solve=1;
float Tf=10;
float steer_pre=0;
float vel_pre=0;
float max_err=0;

Eigen::MatrixXd X_real(Nx-1, 1);
Eigen::MatrixXd X_r(Nx-1, 1);//总状态量参考
Eigen::MatrixXd X_d(Nx, 1);//状态量差值

Eigen::VectorXd kesi(Nx + Nu);

double initValue = 0.0;
Eigen::VectorXd U = Eigen::VectorXd::Constant(Nu, initValue);

Eigen::VectorXd u_dot(Nu);
Eigen::VectorXd u_real(Nu);

float distance_stop_;

float LowPassFilter(float x, float &y_pre,float alpha=0.5);
Eigen::Vector2d LQR_Controler(Eigen::MatrixXd a,Eigen::MatrixXd b);
Eigen::Vector2d MPC_Controler(Eigen::MatrixXd a,Eigen::MatrixXd b);


// 得到两点之间距离
int get_closest_point(float x,float y, const planning_msgs::car_path &path_);
int get_aim_point(float distance,const planning_msgs::car_path &path_, int begin = 0, bool sequence = true);
float crossProduct(float Ax, float Ay, float Bx, float By, float Cx, float Cy);
Eigen::MatrixXd calc_power(const Eigen::MatrixXd &A, int n, int d);
geometry_msgs::Pose2D::Ptr Car_Pose(new geometry_msgs::Pose2D);                 // 车辆位姿信息(车后轮点的坐标)
geometry_msgs::Pose2D::Ptr Car_forward_pose(new geometry_msgs::Pose2D);         // 车前轴
geometry_msgs::Pose2D::Ptr Car_head_pose(new geometry_msgs::Pose2D);         // 车头
geometry_msgs::Pose2D::Ptr Car_back_pose(new geometry_msgs::Pose2D);         // 车头
sensor_msgs::Imu imu;

float min_point = std::numeric_limits<float>::max(); // E点
float num_dis = 0;                                   // 近似的LD的累加值，即EF的距离值
int flag = 0;                                        // 判断Car_Pose是否接收，防止出现指针内存越界引起的核心转储问题
float Stop_Distance = 0.6;
float delta_theta = 0;
geometry_msgs::Pose2D chase_point;
planning_msgs::car_info Car_info;

//yuntai 
typedef  enum{connect_NONE = 0,
			connect_ING,
			connect_OK,
			connect_BAD,           /* 连接不稳定 */
			connect_CLOSED} status;

struct http_auth_st
{
	char* serverIP;
	char* user;
	char* pass;
	char* realm;
	char* nonce;
} ;
typedef struct http_auth_st *http_auth_t;


struct httpclient_st
{
	http_auth_t auth;
	char* method;
	char* header;//1024
	char* body;//1024
	char* httpBuf;//4096
	status httpST;//http status
	int httpFD;
};
typedef struct httpclient_st *httpclient_t;


int generate_auth(httpclient_t ct,char *uri);
httpclient_t 	httpClientCreat(char *ip,char *user,char *passwd);// 1
int 	httpClientPut(httpclient_t ct,char *uri,char *content);// 2
int 	httpClientPuttest(httpclient_t ct,char *uri,char *contents);
int 	httpClientGet(httpclient_t ct,char *uri);
int 	httpSend(httpclient_t ct);
int     httpclientFree(httpclient_t ct);
int 	httpParse(httpclient_t ct);
int 	httpClearConn(httpclient_t ct);
int     init_http(struct sockaddr_in & servaddr, int sock_fd, httpclient_t & ct);

// 开灯
void light_on(httpclient_t ct);

// 关灯
void light_off(httpclient_t ct);

bool LightTurnOn=false;

#endif

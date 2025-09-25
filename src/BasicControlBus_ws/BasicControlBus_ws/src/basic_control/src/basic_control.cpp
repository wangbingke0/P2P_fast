#include "basic_control/basic_control.h"
#include <eigen3/unsupported/Eigen/KroneckerProduct> //视情况自己选择
#include "OsqpEigen/OsqpEigen.h"
// 写入参数
void init_parameter(string &inpath)
{
    YAML::Node config = YAML::LoadFile(inpath); // 这个地方注意这两个..
    /////////////////MPC//////////////////////////////
    T = config["T"].as<float>();
    Np = config["Np"].as<int>();
    Nc = config["Nc"].as<int>();
    row = config["row"].as<int>();
    u_bound1 = config["u_bound1"].as<float>();
    u_bound2 = config["u_bound2"].as<float>();
    delta1 = config["delta1"].as<float>();
    delta2 = config["delta2"].as<float>();
    Q_a = config["Q_a"].as<float>();
    R_a = config["R_a"].as<float>();
    // LQR

    Q_x = config["Q_x"].as<float>();
    Q_y = config["Q_y"].as<float>();
    Q_yaw = config["Q_yaw"].as<float>();
    R_v = config["R_v"].as<float>();
    R_theta = config["R_theta"].as<float>();
    predict_time_control=config["predict_time_control"].as<float>();
}
// 初始化can0
int init_can0()
{
    // // 防止出现RTNETLINK answers: Device or resource busy 先关闭can
    system("sudo ip link set down can0");
    // //加载can设备驱动
    system("sudo modprobe can");
    system("sudo modprobe can_raw");
    system("sudo modprobe mttcan");
    system("sudo modprobe gs_usb");
    // 设置波特率 500Kbs
    system("sudo ip link set can0 type can bitrate 500000");
    // 使能can
    system("sudo ip link set up can0");
    struct sockaddr_can addr;
    struct ifreq ifr;
    struct can_frame frame[1] = {{0}};
    int can_fd = socket(PF_CAN, SOCK_RAW, CAN_RAW); // 创建套接字
    strcpy(ifr.ifr_name, "can0");
    ioctl(can_fd, SIOCGIFINDEX, &ifr);
    addr.can_family = AF_CAN;
    addr.can_ifindex = ifr.ifr_ifindex;
    bind(can_fd, (struct sockaddr *)&addr, sizeof(addr));
    /********************* 过滤规则设置 *********************/
    // CAN_EFF_MASK 0x1FFFFFFFU
    // 此处设置三组过滤规则，只接收 ID 为 1、2、3 的三种数据帧
    // struct can_filter rfilter[3];
    // rfilter[0].can_id = 1;
    // rfilter[0].can_mask = CAN_EFF_MASK; // 扩展帧 (EFF: extend frame format)

    // rfilter[1].can_id = 2;
    // rfilter[1].can_mask = CAN_EFF_MASK; // 扩展帧

    // rfilter[2].can_id = 3;
    // rfilter[2].can_mask = CAN_EFF_MASK; // 扩展帧
    // setsockopt(can_fd, SOL_CAN_RAW, CAN_RAW_FILTER, &rfilter, sizeof(rfilter));
    return can_fd;
}

////////////////////////////得到域控制器的状态//////////////////////////////////////
int can0_get_status(int can0_fd)
{
    struct can_frame frame;
    double num = 0;
    while (1)
    {
        int nbytes = read(can0_fd, &frame, sizeof(frame)); // 接收报文
        if (nbytes > 0 && frame.can_id == 0x211)
        {
            car_status = frame.data[0];
            model_control = frame.data[1];
            int count = frame.data[7];
        }
       
        if (nbytes > 0 && frame.can_id == 0x221)
        {
            
            int16_t get_car_speed_ = (frame.data[0]<<8)+frame.data[1];
            get_car_speed = (float)get_car_speed_/1000;
            int16_t get_car_turn_ = (frame.data[6]<<8)+frame.data[7];
            get_car_turn = float(get_car_turn_)/1000;

        }

        if (nbytes > 0 && frame.can_id == 0x241)
        {
            uint8_t byte = frame.data[0];
            uint8_t bits_4_and_5 = (byte >> 4) & 0x03; 

            switch (bits_4_and_5) {
                case 0b10:
                    SWC = 2; // 上档
                    break;
                case 0b01:
                    SWC = 1; // 中档
                    break;
                case 0b11:
                    SWC = 3; // 下档
                    break;
                default:
                    SWC = -1; // 未知档位或错误
                    break;
            }
        }
      
        if (nbytes > 0 && frame.can_id == 0x43A)
        {
            if(frame.data[0] == 0xEE)
            {
                 cout<<"设置当前位置为零点成功!!!"<<endl;
            }
        }
        // usleep(10000); // 中门状态读的速率太慢
        //usleep(10000);
    }
}
//////////////////////////////////////////////////////////////////////////////////
// 域控制器->整车控制器
void can0_writeUC1_status(int can0_fd)
{
    struct can_frame frame[4];

    frame[0].can_id = 0x421; //控制模式设定指令
    frame[0].can_dlc = 1;

    frame[1].can_id = 0x131;//驻车控制指令
    frame[1].can_dlc = 1;

    frame[2].can_id = 0x111; //运动控制指令控制帧
    frame[2].can_dlc = 8;
 
    frame[3].can_id = 0x431; //修改零点
    frame[3].can_dlc = 1;
    while (1)
    {
        frame[0].data[0] = set_model_control;
       
        int nbytes = write(can0_fd, &frame[0], sizeof(frame[0])); // 发送 frame[1]
        if (nbytes != sizeof(frame[0]))
        {
            printf("控制模式 Error !\n");
            // break; // 发送错误，退出
        }

        frame[1].data[0] = car_stop_flag; // 

        nbytes = write(can0_fd, &frame[1], sizeof(frame[1])); // 发送 frame[2]
        if (nbytes != sizeof(frame[1]))
        {
            printf("驻车 Error !\n");
            // break; // 发送错误，退出
        }

        int set_car_speed_ = set_car_speed*1000;
        frame[2].data[1] = set_car_speed_;
        frame[2].data[0] = set_car_speed_>>8;
        int set_car_turn_ = set_car_turn*1000;

        frame[2].data[7] = set_car_turn_;
        frame[2].data[6] = set_car_turn_>>8;
        // printf("%x\n", frame[0].data[7]);
        nbytes = write(can0_fd, &frame[2], sizeof(frame[2])); // 发送 frame[0]
        if (nbytes != sizeof(frame[2]))
        {
            printf("速度角度设定 Error !\n");
            // break; // 发送错误，退出
        }
         
        if(turn_init_flag)
        {
            frame[3].data[0] = 0xAA; // 
            nbytes = write(can0_fd, &frame[2], sizeof(frame[2])); // 发送 frame[2]
            if (nbytes != sizeof(frame[2]))
            {
                printf("turn_init_flag Error !\n");
                // break; // 发送错误，退出
            }
        } 
        usleep(20000); // 频率
    }
    // close(can0_fd);
}

// 开灯
void light_on(httpclient_t ct)
{
    char *stat_point5 = (char *)"<?xml version=\"1.0\" encoding=\"UTF-8\"?>\r\n<PTZAuxList version=\"2.0\" xmlns=\"http://www.isapi.org/ver20/XMLSchema\"><PTZAux><id>1</id><type>LIGHT</type><status>on</status></PTZAux>\r\n</PTZAuxList >";
    if (httpClientPut(ct, (char *)"/ISAPI/PTZCtrl/channels/1/auxcontrols", stat_point5))
    {
        // printf("%s\r\n", ct->httpBuf);
        httpClearConn(ct);
    }
}
// 关灯
void light_off(httpclient_t ct)
{
    char *stat_point5 = (char *)"<?xml version=\"1.0\" encoding=\"UTF-8\"?>\r\n<PTZAuxList version=\"2.0\" xmlns=\"http://www.isapi.org/ver20/XMLSchema\"><PTZAux><id>1</id><type>LIGHT</type><status>off</status></PTZAux>\r\n</PTZAuxList >";
    if (httpClientPut(ct, (char *)"/ISAPI/PTZCtrl/channels/1/auxcontrols", stat_point5))
    {
        // printf("%s\r\n", ct->httpBuf);
        httpClearConn(ct);
    }
}

using namespace std;

pureNode::pureNode(ros::NodeHandle &nh)
{
    pureNode::sub2 = nh.subscribe<planning_msgs::car_info>("/car_pos", 100, &pureNode::callBack2, this); // 订阅车位置姿态
    pureNode::sub1 = nh.subscribe<planning_msgs::car_path>("QP_Path", 100, &pureNode::callBack1, this);
    pureNode::sub3 = nh.subscribe<std_msgs::Float32>("/car_stop", 100, &pureNode::callBack3, this);
    // pureNode::sub4 = nh.subscribe<planning_msgs::car_info>("/car_info", 100, &pureNode::callBack_car_info, this);
    pureNode::sub_imu = nh.subscribe("/imu", 100,  &pureNode::ImuCallback, this);

    pureNode::pub1 = nh.advertise<sensor_msgs::PointCloud2>("/chase_point", 100);
    pureNode::pub2 = nh.advertise<planning_msgs::car_info>("/car_info", 100);
    pureNode::pub3 = nh.advertise<sensor_msgs::PointCloud2>("/predict_zone_l", 100);
    pureNode::pub4 = nh.advertise<sensor_msgs::PointCloud2>("/predict_zone_r", 100);
    ros::spin();

}

void pureNode::ImuCallback(const sensor_msgs::ImuConstPtr& imu_msg_ptr)
{
    imu.header.stamp = imu_msg_ptr->header.stamp;
    imu.angular_velocity.x = imu_msg_ptr->angular_velocity.x;
    imu.angular_velocity.y = imu_msg_ptr->angular_velocity.y;
    imu.angular_velocity.z = imu_msg_ptr->angular_velocity.z;
    car_yawrate = imu.angular_velocity.z;
    imu.linear_acceleration.x = imu_msg_ptr->linear_acceleration.x;
    imu.linear_acceleration.y = imu_msg_ptr->linear_acceleration.y;
    imu.linear_acceleration.z = imu_msg_ptr->linear_acceleration.z;
}

pureNode::~pureNode()
{
    set_car_speed=0.0;
    char *Device_IP = (char *)"192.168.2.64";
    char *admin = (char *)"admin";
    char *password = (char *)"neu312312";
    httpclient_t httpClient;

    // 使用函数初始化这个变量
    httpClient = httpClientCreat(Device_IP, admin, password);
    // httpclient_t 	httpClientCreat(Device_IP,admin,password);
    light_off(httpClient);
}

void pureNode::callBack3(const std_msgs::Float32::ConstPtr& flag_car_stop)
{
    car_stop = flag_car_stop->data;
}

// void pureNode::callBack_car_info(const planning_msgs::car_info::ConstPtr& carInfo)
// {
//    get_car_speed = carInfo->speed;
//    get_car_turn = carInfo->turnAngle*180/3.1415;
//    cout<<"car_info!!!!!!!!!!!!!!!!"<<get_car_speed<<","<<get_car_turn<<endl;
// }


// 主要回调函数，实现路径接受，与寻线
void pureNode::callBack1(const planning_msgs::car_path::ConstPtr &path)
{
    cout<<"SWC:"<<SWC<<endl;
    if(!LightTurnOn&&SWC==1)
    {
        char *Device_IP = (char *)"192.168.2.64";
        char *admin = (char *)"admin";
        char *password = (char *)"neu312312";
        httpclient_t httpClient;

        // 使用函数初始化这个变量
        httpClient = httpClientCreat(Device_IP, admin, password);
        // httpclient_t 	httpClientCreat(Device_IP,admin,password);
        light_on(httpClient);
        LightTurnOn=true;
    }

    if(LightTurnOn&&SWC==2)
    {
        char *Device_IP = (char *)"192.168.2.64";
        char *admin = (char *)"admin";
        char *password = (char *)"neu312312";
        httpclient_t httpClient;

        // 使用函数初始化这个变量
        httpClient = httpClientCreat(Device_IP, admin, password);
        // httpclient_t 	httpClientCreat(Device_IP,admin,password);
        light_off(httpClient);
        LightTurnOn=false;
    }
    if(SWC==3)
    {
        if (flash_light<2)
        {
            char *Device_IP = (char *)"192.168.2.64";
            char *admin = (char *)"admin";
            char *password = (char *)"neu312312";
            httpclient_t httpClient;

            // 使用函数初始化这个变量
            httpClient = httpClientCreat(Device_IP, admin, password);
            // httpclient_t 	httpClientCreat(Device_IP,admin,password);
            light_on(httpClient);
            LightTurnOn=true;
            flash_light++;
        }
        else if(flash_light<4)
        {
            char *Device_IP = (char *)"192.168.2.64";
            char *admin = (char *)"admin";
            char *password = (char *)"neu312312";
            httpclient_t httpClient;

            // 使用函数初始化这个变量
            httpClient = httpClientCreat(Device_IP, admin, password);
            // httpclient_t 	httpClientCreat(Device_IP,admin,password);
            light_off(httpClient);
            LightTurnOn=false;
            flash_light++;
        }
        else if(flash_light>=4)
        {
            flash_light=0;
        }

    }

    //  **参数读取部分**
    int index_car = 0; // 车辆前轮车轴中心点坐标
    int index_car_furture = 0; // 车辆qian车轴中心点坐标
    int index_car_middle = 0;
    int index_car_forward=0;
    int index_car_back=0;
     
    //  车辆真实定位与真实状态量
    x = Car_forward_pose->x;
    y = Car_forward_pose->y;
    phi = Car_forward_pose->theta;
    // cout<<"xy yaw:"<<x<<","<<y<<phi<<endl;
    v = get_car_speed;// m/s
    theta =  get_car_turn; //弧度
    
    X_real << x, y;

    index_car = get_closest_point(x, y, *path);  //车前轴定位点
    index_car_head = get_closest_point(Car_head_pose->x, Car_head_pose->y, *path);
    index_car_middle = get_closest_point(Car_Pose->x, Car_Pose->y, *path);
    index_car_back = get_closest_point(Car_back_pose->x, Car_back_pose->y, *path);
    // cout<<"index:"<<index_car<<" index:"<<index_car_middle<<endl;
    // // *****  车辆状态预测部分    *****    //
    float predict_dt = 0.01;
    
    x_furture=x;
    y_furture=y;
    phi_furture=phi;
    for (float i = 0.0; i < predict_time_control; i = i + predict_dt)
    {
        x_furture = x_furture + v  * cos(phi_furture) * predict_dt;
        y_furture = y_furture + v  * sin(phi_furture) * predict_dt;
        phi_furture = phi_furture + v  * tan(theta) / L * predict_dt;
    }
    //////////////////////

    //  *****   车辆行驶预测区域    *****   //
    x_k = x;
    y_k = y;
    phi_k = phi;
    pc_local_line_predict_l->points.clear();
    pc_local_line_predict_r->points.clear();
    float predict_time=3.0;
    for (float i = 0; i < predict_time; i = i + 0.05)
    {
        delta_theta = (v  / L) * tan(Car_front_angle / 180 * M_PI);
        x_k += v  * cos(phi_k) * 0.05;
        y_k += v  * sin(phi_k) * 0.05;
        phi_k += delta_theta * 0.05;
        x_left = x_k - L_width / 2 * sin(phi_k);
        y_left = y_k + L_width / 2 * cos(phi_k);
        x_right = x_k + L_width / 2 * sin(phi_k);
        y_right = y_k - L_width / 2 * cos(phi_k);
        pcl::PointXYZI predict_point;
        pcl::PointXYZI predict_point_l;
        pcl::PointXYZI predict_point_r;
        predict_point.x = x_k;
        predict_point.y = y_k;
        predict_point.z = 0;
        predict_point_l.x = x_left;
        predict_point_l.y = y_left;
        predict_point_l.z = 0;
        predict_point_r.x = x_right;
        predict_point_r.y = y_right;
        predict_point_r.z = 0;
        pc_local_line_predict_l->points.push_back(predict_point_l);
        pc_local_line_predict_r->points.push_back(predict_point_r);
    }
    sensor_msgs::PointCloud2 ros_msgs_l;
    pcl::toROSMsg(*pc_local_line_predict_l, ros_msgs_l);
    ros_msgs_l.header.frame_id = "velodyne";
    pub3.publish(ros_msgs_l);
    sensor_msgs::PointCloud2 ros_msgs_r;
    pcl::toROSMsg(*pc_local_line_predict_r, ros_msgs_r);
    ros_msgs_r.header.frame_id = "velodyne";
    pub4.publish(ros_msgs_r);
    
    //   **  车辆轨迹预测模块结束    **  //

    // 遍历出离车身最近的点
    index_car_furture = get_closest_point(x_furture, y_furture, *path);
    // index_car_head = get_closest_point(Car_forward_pose, pc_local_line);//这里要改，改为车前轴的坐标，并非车头的 2、回调函数优化，你的

    //车辆参考状态量
    x_r = path->points[index_car].x;
    y_r = path->points[index_car].y;
    phi_r = path->points[index_car_middle].yaw;
    cout<<"phi_r:"<<phi_r<<" car_direct:"<< path->car_direct<<endl;
    V_r = path->V_straight;  //测试改
    cout<<"V_r1111111:"<<V_r<<endl;
    // V_r = 0.5;


    if(path->car_direct==1)
    {
        theta_r = path->points[index_car_furture].yaw-path->points[index_car_middle].yaw;
    }
    else if(path->car_direct==-1)
    {
        theta_r = path->points[index_car_middle].yaw-path->points[index_car_back].yaw;
    }

    cout<<"index_car_furture:"<<index_car_furture<<" index_car_middle:"<<index_car_middle<<endl;
    // cout<<"phi_r:"<<phi_r<<" ,theta_r:"<<theta_r<<" ,V_r:"<<V_r<<endl;
    // cout<<"phi:"<<phi<<" theta:"<<theta<<" v:"<<v<<endl;

    heading_offset = phi - phi_r;
    if (heading_offset < -M_PI)
    {
        heading_offset = heading_offset + 2 * M_PI;
    }
    if (heading_offset > M_PI)
    {
        heading_offset = heading_offset - 2 * M_PI;
    }



    // if(index_car==0)
    // {
    //     theta_r = (path->points[ ].yaw);
    // }
    if ((theta_r) > M_PI)
    {
        theta_r -=  2 * M_PI;
    }
    if ((theta_r) < -M_PI)
    {
        theta_r+= 2 * M_PI;
    }


    X_r << x_r, y_r;    //  x y参考量
    delta_offset = theta - theta_r; //前轮转角误差
    U << v - V_r, delta_offset; //  输入量差值 
    kesi << X_real - X_r, heading_offset,U; //  输入量差值和状态量差值
    cout<<"状态量："<<x<<" "<<y<<" "<<phi<<" "<< v<<" "<<theta<<" "<<endl;
    cout<<"参考值："<<x_r<<" "<<y_r<<" "<<phi_r<<" "<< V_r<<" "<<theta_r<<" "<<endl;
    cout<<"chazhi:"<<kesi(0)<<" "<<kesi(1)<<" "<<kesi(2)<<" "<<kesi(3)<<" "<<kesi(4)<<" | theta:"<< theta<<" theta_r:"<< theta_r<<endl;

    //车辆运动学模型
    Eigen::MatrixXd a(3, 3);
    Eigen::MatrixXd b(3, 2);
    a << 1, 0, -V_r * std::sin(phi_r) * T,
        0, 1, V_r * std::cos(phi_r) * T,
        0, 0, 1;
    b << std::cos(phi_r) * T, 0,
        std::sin(phi_r) * T, 0,
        std::tan(theta_r) * T / L, V_r * T / (L * std::pow(std::cos(theta_r), 2));


//     //***************************************   LQR部分    *************************************


    // //***************************************   LQR结束    *************************************

    // //***************************************   MPC部分    *************************************

    // // cout<<"kesi:"<<kesi<<endl;


    // ************************  MPC结束  ****************************//

    // Eigen::Vector2d control_res = MPC_Controler(a,b);
    Eigen::Vector2d control_res = LQR_Controler(a,b);
    theta_front = control_res(1);

    if (theta_front > 36)
    {
        theta_front = 36;
    }
    if (theta_front < -36)
    {
        theta_front = -36;
    }
    // theta_front = LQR_Controler(a,b);

    theta_front = LowPassFilter(theta_front, steer_pre, 0.05);
    set_car_turn=theta_front;
    cout<<"qianlun theta_front:"<<theta_front*180/3.14<<endl;
    
    set_car_speed =LowPassFilter(path->V_straight, vel_pre, 0.65);
    if(path->car_direct==1&&set_car_speed<0)
    {
        set_car_speed=0;
        vel_pre=set_car_speed;
    }
    if(path->car_direct==0)
    {
        set_car_speed=0;
        vel_pre=set_car_speed;
    }
    if(path->car_wait==1)  //等待停车
    {
        set_car_speed=0;
        vel_pre=set_car_speed;
        cout<<"等待停车！！"<<endl;
    }
    // if(path->car_direct<=0)
    // {
    //     set_car_speed=-0.5;
    // }

    cout<<"set_car_speed:"<<set_car_speed<<" car_direct:"<<path->car_direct<<" car_stop:"<<car_stop<<" path->car_wait:"<<path->car_wait<<endl;
    // cout<<"lqr_set_car_speed:"<<set_car_speed<<endl;
    // cout<<"lqr_set_car_turn:"<<set_car_turn<<endl;
    // 到终点停车
    if (path->ReachTarget)
    {
        cout << "end stop!" << endl;
        set_car_speed=0;
        set_car_turn=0;
    }
    else if(car_stop==1&&path->car_direct==1)
    {
        cout << "forward stop!" << endl;
        set_car_speed=0;
    }
    else if(car_stop==2&&path->car_direct==-1)
    {
        cout << "back stop!" << endl;
        set_car_speed=0;
    }
    else if (car_stop==3)
    {
        cout << "forward and back stop!" << endl;
        set_car_speed=0;
    }

}

Eigen::Vector2d MPC_Controler(Eigen::MatrixXd a,Eigen::MatrixXd b)
{
    std::vector<std::vector<Eigen::MatrixXd>> A_cell(2, std::vector<Eigen::MatrixXd>(2));
    std::vector<std::vector<Eigen::MatrixXd>> B_cell(2, std::vector<Eigen::MatrixXd>(1));
    std::vector<std::vector<Eigen::MatrixXd>> C_cell(1, std::vector<Eigen::MatrixXd>(2));

    A_cell[0][0] = a;
    A_cell[0][1] = b;
    A_cell[1][0] = Eigen::MatrixXd::Zero(Nu, Nx);
    A_cell[1][1] = Eigen::MatrixXd::Identity(Nu, Nu);

    B_cell[0][0] = b;
    B_cell[1][0] = Eigen::MatrixXd::Identity(Nu, Nu);

    C_cell[0][0] = Eigen::MatrixXd::Identity(Nx, Nx);
    C_cell[0][1] = Eigen::MatrixXd::Zero(Nx, Nu);
    // 转换为 Eigen::MatrixXd
    Eigen::MatrixXd A(Nu + Nx, Nx + Nu); // 5*5
    A << A_cell[0][0], A_cell[0][1],
        A_cell[1][0], A_cell[1][1];

    Eigen::MatrixXd B(Nu + Nx, Nu); // 5*2
    B << B_cell[0][0],
        B_cell[1][0];

    Eigen::MatrixXd C(Nx, Nu + Nx); // 3*5
    C << C_cell[0][0],
        C_cell[0][1];

    std::vector<std::vector<Eigen::MatrixXd>> PHI_cell(Np, std::vector<Eigen::MatrixXd>(1));
    std::vector<std::vector<Eigen::MatrixXd>> THETA_cell(Np, std::vector<Eigen::MatrixXd>(Nc));

    for (int i = 0; i < Np; i++)
    {
        PHI_cell[i][0] = C * calc_power(A, i + 1, 5);
        for (int j = 0; j < Nc; j++)
        {
            if (i < j)
            {
                THETA_cell[i][j] = Eigen::MatrixXd::Zero(Nx, Nu);
            }
            else
            {
                THETA_cell[i][j] = C * calc_power(A, i - j, 5) * B;
            }
        }
    }

    Eigen::MatrixXd PHI(Nx * Np, Nx + Nu);   //(Nx * Np, Nx+Nu)
    Eigen::MatrixXd THETA(Np * Nx, Nc * Nu); //(Np * Nx, Nc * Nu)
    for (int i = 0; i < Np; ++i)
    {
        PHI.block(i * Nx, 0, Nx, Nx + Nu) = PHI_cell[i][0]; // block参数：(起始行，起始列，共几行，共几列)
        for (int j = 0; j < Nc; ++j)
        {
            THETA.block(i * Nx, j * Nu, Nx, Nu) = THETA_cell[i][j];
        }
    }
    // cout<<"PHI："<<endl;
    // cout<<PHI<<endl;
    // cout<<"theta："<<endl;
    // cout<<THETA<<endl;
    Eigen::MatrixXd error(Nx * Np, 1);   //(Nx * Np, 1)
    Eigen::MatrixXd Q(Nx * Np, Nx * Np); //(Nx * Np, Nx * Np)
    Eigen::MatrixXd R(Nu * Nc, Nu * Nc); //(Nu * Nc, Nu * Nc)
    Q = Q_a * Eigen::MatrixXd::Identity(Nx * Np, Nx * Np);
    R = R_a * Eigen::MatrixXd::Identity(Nu * Nc, Nu * Nc);
    error = PHI * kesi;

    std::vector<std::vector<Eigen::MatrixXd>> H_cell(2, std::vector<Eigen::MatrixXd>(2));
    Eigen::MatrixXd Row(1, 1);
    Row = Eigen::MatrixXd::Identity(1, 1);
    Row = row * Row;

    H_cell[0][0] = THETA.transpose() * Q * THETA + R;
    H_cell[0][1] = Eigen::MatrixXd::Zero(Nu * Nc, 1);
    H_cell[1][0] = Eigen::MatrixXd::Zero(1, Nu * Nc);
    H_cell[1][1] = Row;

    Eigen::MatrixXd H = Eigen::MatrixXd::Zero(Nu * Nc + 1, Nu * Nc + 1);
    H.block(0, 0, Nu * Nc, Nu * Nc) = H_cell[0][0];
    H.block(Nu * Nc, Nu * Nc, 1, 1) = H_cell[1][1];

    // std::cout << "H 矩阵:\n" << H << std::endl;
    // std::cout << "ROw 矩阵:\n" << Row << std::endl;

    std::vector<std::vector<Eigen::MatrixXd>> F_cell(1, std::vector<Eigen::MatrixXd>(2));

    F_cell[0][0] = 2 * error.transpose() * Q * THETA;

    F_cell[0][1] = Eigen::MatrixXd::Zero(1, 1);
    // int matrixRows = F_cell[0][1].rows();
    // int matrixCols = F_cell[0][1].cols();

    // std::cout << "F_cell[0][0] 的行数: " << matrixRows << std::endl;
    // std::cout << "F_cell[0][0] 的列数: " << matrixCols << std::endl;
    Eigen::MatrixXd F = Eigen::MatrixXd::Zero(1, Nu * Nc + 1);
    F.block(0, 0, 1, Nu * Nc) = F_cell[0][0];
    F.block(0, Nu * Nc, 1, 1) = F_cell[0][1];
    // std::cout << "F 矩阵:\n" << F << std::endl;
    Eigen::MatrixXd A_t = Eigen::MatrixXd::Identity(Nu, Nu);
    Eigen::MatrixXd A_zero = Eigen::MatrixXd::Zero(Nu, Nu);
    std::vector<std::vector<Eigen::MatrixXd>> A_I_cell(Nc, std::vector<Eigen::MatrixXd>(Nc));
    for (int i = 0; i < Nc; i++)
    {
        for (int j = 0; j < Nc; j++)
        {
            if (i < j)
            {
                A_I_cell[i][j] = A_zero;
            }
            else
            {
                A_I_cell[i][j] = A_t;
            }
        }
    }
    Eigen::MatrixXd A_I = Eigen::MatrixXd::Zero(Nu * Nc, Nu * Nc); //(Nu * Nc, Nu * Nc)
    for (int i = 0; i < Nc; i++)
    {
        for (int j = 0; j < Nc; j++)
        {
            A_I.block(Nu * i, Nu * j, Nu, Nu) = A_I_cell[i][j];
        }
    }
    // std::cout<< A_I << std::endl;
    Eigen::MatrixXd Ut = Eigen::MatrixXd::Zero(Nu * Nc, 1); // Ut(Nu*Nc, 1);
    Ut = Eigen::kroneckerProduct(Eigen::MatrixXd::Ones(Nc, 1), U);
    Eigen::MatrixXd umin = Eigen::MatrixXd::Zero(2, 1); // umin(2, 1)
    umin << -u_bound1, -u_bound2;
    // cout<< umin << std::endl;
    Eigen::MatrixXd umax = Eigen::MatrixXd::Zero(2, 1); // umax(2, 1)
    umax << u_bound1, u_bound2;
    // cout<< umax << std::endl;

    Eigen::MatrixXd delta_umin = Eigen::MatrixXd::Zero(2, 1);
    delta_umin << -delta1, -delta2;
    Eigen::MatrixXd delta_umax = Eigen::MatrixXd::Zero(2, 1);
    delta_umax << delta1, delta2;
    // std::cout << "delta_umin:" << delta_umin << " "
    //           << "delta_umax:" << delta_umax << std::endl;
    Eigen::MatrixXd delta_Umin = Eigen::MatrixXd::Zero(Nc * Nu, 1);
    Eigen::MatrixXd delta_Umax = Eigen::MatrixXd::Zero(Nc * Nu, 1);
    delta_Umin = Eigen::kroneckerProduct(Eigen::MatrixXd::Ones(Nc, 1), delta_umin);
    delta_Umax = Eigen::kroneckerProduct(Eigen::MatrixXd::Ones(Nc, 1), delta_umax);
    Eigen::MatrixXd lb = Eigen::MatrixXd::Zero(Nc * Nu + 1, 1); //(Nc*Nu+1, 1)
    Eigen::MatrixXd ub = Eigen::MatrixXd::Zero(Nc * Nu + 1, 1); //(Nc*Nu+1, 1)
    lb.block(0, 0, Nc * Nu, 1) = delta_Umin;
    ub.block(0, 0, Nc * Nu, 1) = delta_Umax;
    ub.block(Nc * Nu, 0, 1, 1) = Row;
    // std::cout << "lb:" << std::endl;
    // std::cout << lb << std::endl;
    // std::cout << "ub:" << std::endl;
    // std::cout << ub << std::endl;

    // A_cons
    Eigen::MatrixXd A_cons = Eigen::MatrixXd::Zero(2 * Nu * Nc + 1, Nu * Nc + 1); // A_cons(3*Nu*Nc, Nu*Nc+1)
    A_cons.block(0, 0, Nu * Nc, Nu * Nc) = A_I;
    A_cons.block(Nu * Nc, 0, Nu * Nc + 1, Nu * Nc + 1) = Eigen::MatrixXd::Identity(Nu * Nc + 1, Nu * Nc + 1);

    // std::cout << "A_cons:"  <<std::endl;
    // std::cout << A_cons << std::endl;

    Eigen::MatrixXd Umin = Eigen::MatrixXd::Zero(Nu * Nc, 1);
    Eigen::MatrixXd Umax = Eigen::MatrixXd::Zero(Nu * Nc, 1);
    Umin = Eigen::kroneckerProduct(Eigen::MatrixXd::Ones(Nc, 1), umin); // Umin(2*Nc,1)
    Umax = Eigen::kroneckerProduct(Eigen::MatrixXd::Ones(Nc, 1), umax); // Umax(2*Nc,1)
    Eigen::MatrixXd b_max = Eigen::MatrixXd::Zero(2 * Nu * Nc + 1, 1);  // b_cons(3*Nu*Nc, 1)
    Eigen::MatrixXd b1 = Eigen::MatrixXd::Zero(Nu * Nc, 1);
    Eigen::MatrixXd b2 = Eigen::MatrixXd::Zero(Nu * Nc, 1);
    b1 = Umax - Ut;
    b2 = Umin - Ut;
    b_max.block(0, 0, Nu * Nc, 1) = b1;
    b_max.block(Nu * Nc, 0, Nu * Nc + 1, 1) = ub;
    // std::cout << "b_max:" << b_max << std::endl;

    Eigen::MatrixXd b_min = Eigen::MatrixXd::Zero(2 * Nu * Nc + 1, 1); // b_cons(3*Nu*Nc, 1)
    b_min.block(0, 0, Nu * Nc, 1) = b2;
    // b_min.setConstant(-100);
    b_min.block(Nu * Nc, 0, Nu * Nc + 1, 1) = lb;
    // std::cout << "b_min:" << b_min << std::endl;

    // osqp求解
    int NumberOfVariables = Nu * Nc + 1;       // A矩阵的列数
    int NumberOfConstraints = 2 * Nu * Nc + 1; // A矩阵的行数

    // 求解部分
    OsqpEigen::Solver solver;
    Eigen::SparseMatrix<double> H_osqp = H.sparseView();
    // H_sparse.makeCompressed();  // 压缩稀疏行 (CSR) 格式
    // H_sparse.reserve(H.nonZeros());  // 预分配非零元素数量

    Eigen::VectorXd f_osqp = F.row(0).transpose();
    Eigen::SparseMatrix<double> linearMatrix = A_cons.sparseView();
    Eigen::VectorXd lb_osqp = b_min.col(0);
    Eigen::VectorXd ub_osqp = b_max.col(0);
    // lb_osqp.setConstant(-OsqpEigen::INFTY);
    // ub_osqp.setConstant(+OsqpEigen::INFTY);

    // settings
    solver.settings()->setVerbosity(false);
    // solver.settings()->setWarmStart(true);

    // set the initial data of the QP solver
    // 矩阵A为m*n矩阵
    solver.data()->setNumberOfVariables(NumberOfVariables);     // 设置A矩阵的列数，即n
    solver.data()->setNumberOfConstraints(NumberOfConstraints); // 设置A矩阵的行数，即m

    if (!solver.data()->setHessianMatrix(H_osqp))
        // return 1; //设置P矩阵
        cout << "error1" << endl;
    if (!solver.data()->setGradient(f_osqp))
        // return 1; //设置q or f矩阵。当没有时设置为全0向量
        cout << "error2" << endl;
    if (!solver.data()->setLinearConstraintsMatrix(linearMatrix))
        // return 1; //设置线性约束的A矩阵
        cout << "error3" << endl;
    if (!solver.data()->setLowerBound(lb_osqp))
    { // return 1; //设置下边界
        cout << "error4" << endl;
    }
    if (!solver.data()->setUpperBound(ub_osqp))
    { // return 1; //设置上边界
        cout << "error5" << endl;
    }

    // instantiate the solver
    if (!solver.initSolver())
        // return 1;
        cout << "error6" << endl;
    // cout<<"lb,ub"<<lb_osqp<< " "<<ub_osqp<<endl;
    Eigen::VectorXd QPSolution;

    // solve the QP problem
    if (!solver.solve())
    {
        flag_solve = 0;
        cout << "error_slove" << endl;
    }
    else
    {
        flag_solve = 1;
    }

    // get the controller input
    // clock_t time_start = clock();
    // clock_t time_end = clock();
    // time_start = clock();
    QPSolution = solver.getSolution();
    // time_end = clock();
    // std::cout << "time use:" << 1000 * (time_end - time_start) / (double)CLOCKS_PER_SEC << "ms" << std::endl;

    // std::cout << "QPSolution:" << std::endl
    //             << QPSolution << std::endl;
    u_dot(0) = QPSolution(0);
    u_dot(1) = QPSolution(1);
    U(0) = kesi(3) + u_dot(0); // 用于存储上一个时刻的控制量
    U(1) = kesi(4) + u_dot(1);
    // cout << "QPSolution(0):" << QPSolution(0) << endl;
    // cout << "QPSolution(1):" << QPSolution(1) << endl;
    // cout<<"kesi(4):"<<kesi(4)<<endl;

    // cout<<"kesi:"<<kesi<<endl;
    u_real(0) = U(0) + V_r;
    u_real(1) = U(1) + theta_r;

    // cout<<"theta_r:"<<theta_r*180/3.14<<endl;
    // cout<<"vel:"<<U(0)<<endl;
    // cout<<"U(1):"<<U(1)<<endl;
    // cout<<"u_real(1):"<<u_real(1)<<endl;
    // if (flag_solve == 1)
    // {
    //     // target_car_speed = u_real(0)*3.6; // 实际车速
    //     theta_front = u_real(1);
    // }
    // delta_front = LowPassFilter(delta_front, steer_pre, 0.4);
    // cout << "theta_front:" << theta_front << endl;
    // if(abs(theta_front)>90)
    // {
    //     theta_front=0;
    // }
    // else if(theta_front>45)
    // {
    //     theta_front=45;
    // }
    // else if(theta_front< -45)
    // {
    //     theta_front=-45;
    // }
    // else
    // {
    //     // cout << "前轮转角在正常范围内！" << endl;
    // }

    // cout<<"kesi(5):"<<kesi(5)<<endl;
    // cout<<"U(0):"<<U(0)<<endl;
    // cout<<"U(1):"<<U(1)<<endl;
    // cout<<"delta_r:"<<delta_r<<endl;
    // cout<<"速度："<<wheel_speedometer_speed<<endl;
    // cout<<"方向转角："<<delta_front<<endl;
    Eigen::Vector2d result(u_real(0),u_real(1));
    return result;
}

Eigen::Vector2d LQR_Controler(Eigen::MatrixXd a,Eigen::MatrixXd b)
{
        Q_L << Q_x, 0, 0,
            0, Q_y, 0,
            0, 0, Q_yaw;
        R_L << R_v, 0,
            0, R_theta;
        yaw_offset = phi - phi_r;
        if (yaw_offset < -M_PI)
        {
            yaw_offset = yaw_offset + 2 * M_PI;
        }
        if (yaw_offset > M_PI)
        {
            yaw_offset = yaw_offset - 2 * M_PI;
        }
        X_d << x - x_r, y - y_r, yaw_offset;

        P_old = Q_L;
        for (int i = 0; i < max_epochs; i++)
        {
            P_new = a.transpose() * P_old * a - (a.transpose() * P_old * b) * (R_L + b.transpose() * P_old * b).inverse() * b.transpose() * P_old * a + Q_L;
            if ((P_new - P_old).maxCoeff() < min_threshold && (P_old - P_new).maxCoeff() < min_threshold)
            {
                cout << "求次循环次数i:" << i << "  ";
                break;
            }
            P_old = P_new;
        }
        K_LQR = ((R_L + b.transpose() * P_new * b).inverse()) * (b.transpose() * P_new * a);
        u_LQR_res = -K_LQR * X_d;
        // u_real(0) = U(0) + V_r;
        // u_real(1) = U(1) + delta_r;
        // target_car_speed = u_LQR_res(0) + V_r;
        // if (distance_stop_ > 0)
        // {
        //     if (distance_stop_ < target_car_speed * 2)
        //     {
        //         fordward_UP = 2;
        //     }
        //     else
        //     {
        //         target_car_speed = V_r * ((distance_stop_ - 1) / 8);
        //     }
        // }
        // else
        // {

       // }
        
        // cout << "vel:: " << LowPassFilter(target_car_speed, vel_pre, 0.95) << endl;
        
        double theta_front = (u_LQR_res(1) + theta_r);
        double v_res= u_LQR_res(0) + V_r;
        Eigen::Vector2d result_lqr(v_res,theta_front);
        return result_lqr;
}



// 低通滤波
float LowPassFilter(float x, float &y_pre, float alpha)
{
    float y = alpha * y_pre + (1.0 - alpha) * x;
    y_pre = y;
    return y;
}

// 实现接受NDT车辆位置信息,不断更新
void pureNode::callBack2(const planning_msgs::car_info::ConstPtr &car_pose)
{
    flag = 1;
    Car_Pose.reset(new geometry_msgs::Pose2D());
    Car_forward_pose.reset(new geometry_msgs::Pose2D());

    Car_Pose->x = car_pose->x;
    Car_Pose->y = car_pose->y;
    Car_Pose->theta = car_pose->yaw;
    Car_forward_pose->x = ((car_pose->x) + L_mid * cos(car_pose->yaw)); // 车前轴
    Car_forward_pose->y = ((car_pose->y) + L_mid * sin(car_pose->yaw)); // 车前轴
    Car_forward_pose->theta = car_pose->yaw;
    Car_head_pose->x = ((car_pose->x) + L_head * cos(car_pose->yaw)); // 车前轴
    Car_head_pose->y = ((car_pose->y) + L_head * sin(car_pose->yaw)); // 车前轴
    Car_head_pose->theta = car_pose->yaw;
    Car_back_pose->x = ((car_pose->x) - L_head * cos(car_pose->yaw)); // 车前轴
    Car_back_pose->y = ((car_pose->y) - L_head * sin(car_pose->yaw)); // 车前轴
    Car_back_pose->theta = car_pose->yaw;

    Car_info.x = Car_Pose->x;
        Car_info.y = Car_Pose->y;
        Car_info.yaw = Car_Pose->theta;
        Car_info.turnAngle = get_car_turn;
        Car_info.speedDrietion = 1;
        Car_info.speed = get_car_speed; //m/s
        Car_info.yawrate = car_yawrate*180/M_PI;   //deg/s
        pub2.publish(Car_info);
    
}

// 找到路线中，符合离目标点一定距离的点的下标,distance想要的距离点，begin从那个点开始遍历，sequence顺查，倒查
int get_aim_point(float distance,const planning_msgs::car_path &path_, int begin, bool sequence)
{
    float num_dis = 0;
    int index = 0;
    if (sequence)
    {
        for (int i = begin; i < path_.points.size() - 1; i++)
        {
            num_dis += sqrt(pow((path_.points[i + 1].x - path_.points[i].x), 2) + pow((path_.points[i + 1].y - path_.points[i].y), 2));
            if (num_dis >= distance)
            {
                index = i + 1;
                break;
            }
        }
        if (num_dis < distance)
        {
            index = path_.points.size() - 1;
        }
        return index;
    }
    else
    {
        for (int i = begin; i > 0; i--)
        {
            num_dis += sqrt(pow((path_.points[i].x - path_.points[i - 1].x), 2) + pow((path_.points[i].y - path_.points[i - 1].y), 2));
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

float crossProduct(float Ax, float Ay, float Bx, float By, float Cx, float Cy)
{
    return (Bx - Ax) * (Cy - Ay) - (By - Ay) * (Cx - Ax);
}

int get_closest_point(float x, float y,const planning_msgs::car_path &path_)
{
    float min_distance = std::numeric_limits<float>::max();
    int index = 0;

    for (int i = 0; i < path_.points.size(); i++)
    {
        float dx = x - path_.points[i].x;
        float dy = y - path_.points[i].y;
        float distance = sqrt(dx * dx + dy * dy);
        if (distance < min_distance)
        {
            min_distance = distance;
            index = i;
        }
    }
    return index;
}


Eigen::MatrixXd calc_power(const Eigen::MatrixXd &A, int n, int d)
{
    Eigen::MatrixXd B = Eigen::MatrixXd::Zero(d, d);
    B = A;
    if (n == 0)
    {
        return Eigen::MatrixXd::Identity(d, d);
        ;
    }
    else if (n == 1)
    {
        return A;
    }
    else
    {
        Eigen::MatrixXd result = A;
        for (int i = 1; i < n; ++i)
        {
            result = result * A;
        }
        return result;
    }
}

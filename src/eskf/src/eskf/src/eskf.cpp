#include "eskf/eskf.h"

ImuNDTLocalization::ImuNDTLocalization(ros::NodeHandle& nh)
{
    // Load configs.
    double acc_noise, gyro_noise, acc_bias_noise, gyro_bias_noise;
    nh.param("acc_noise",       acc_noise, 1e-2);//加速度计噪声
    nh.param("gyro_noise",      gyro_noise, 1e-4);//陀螺仪噪声
    nh.param("acc_bias_noise",  acc_bias_noise, 1e-6);//加速度计偏差噪声
    nh.param("gyro_bias_noise", gyro_bias_noise, 1e-8);//陀螺仪偏差噪声
    acc_noise_ = acc_noise;
    gyro_noise_ = gyro_noise;
    acc_bias_noise_ = acc_bias_noise;    
    gyro_bias_noise_ = gyro_bias_noise;
    double x, y, z;
    nh.param("I_p_ndt_x", x, 0.);
    nh.param("I_p_ndt_y", y, 0.);
    nh.param("I_p_ndt_z", z, 0.);
    Eigen::Vector3d I_p_ndt(x, y, z);
    I_p_ndt_ = I_p_ndt;
    cout<<"参数更新完成!!!"<<endl;
    // Subscribe topics.
    imu_sub_ = nh.subscribe("/imu", 10,  &ImuNDTLocalization::ImuCallback, this);
    ndt_sub_ = nh.subscribe("/car_pos", 10,  &ImuNDTLocalization::NDTCallback, this);
    pos_pub = nh.advertise<sensor_msgs::PointCloud2>("/car_position_eskf",10);
}

void ImuNDTLocalization::AddImuData(const ImuDataPtr imu_data_ptr) {
    imu_buffer_.push_back(imu_data_ptr);

    if (imu_buffer_.size() > kImuDataBufferLength) {
        imu_buffer_.pop_front();
    }
}

bool ImuNDTLocalization::AddNdtPositionData(const NdtPositionDataPtr ndt_data_ptr, State* state){
    if (imu_buffer_.size() < kImuDataBufferLength) {
        std::cout<< "[AddGpsPositionData]: No enought imu data(没有足够的IMU数据)!"<<std::endl;;
        return false;
    }
    
    const ImuDataPtr last_imu_ptr = imu_buffer_.back();
    // TODO: synchronize all sensors.
    if (std::abs(ndt_data_ptr->timestamp - last_imu_ptr->timestamp) > 0.5) {
        std::cout << "[AddGpsPositionData]: Gps and imu timestamps are not synchronized!(GPS和IMU的时间辍未同步)"<<std::endl;
        return false;
    }

    // Set timestamp and imu date.
    state->timestamp = last_imu_ptr->timestamp;
    state->imu_data_ptr = last_imu_ptr;

    // Set initial mean.
    state->G_p_I.setZero();

    // We have no information to set initial velocity. 
    // So, just set it to zero and given big covariance.
    state->G_v_I.setZero();

    // We can use the direction of gravity to set roll and pitch. 
    // But, we cannot set the yaw. 
    // So, we set yaw to zero and give it a big covariance.
    if (!ComputeG_R_IFromImuData(&state->G_R_I)) {
        std::cout << "[AddGpsPositionData]: Failed to compute G_R_I!"<<endl;
        return false;
    }

    // Set bias to zero.
    state->acc_bias.setZero();
    state->gyro_bias.setZero();

    // Set covariance.
    state->cov.setZero();
    state->cov.block<3, 3>(0, 0) = 0.04 * Eigen::Matrix3d::Identity(); // position std: 10 m
    state->cov.block<3, 3>(3, 3) = 1/3.6 * Eigen::Matrix3d::Identity(); // velocity std: 10 m/s
    // roll pitch std 10 degree.
    state->cov.block<2, 2>(6, 6) = 10. * kDegreeToRadian * 10. * kDegreeToRadian * Eigen::Matrix2d::Identity();
    state->cov(8, 8)             = 100. * kDegreeToRadian * 100. * kDegreeToRadian; // yaw std: 100 degree.
    // Acc bias.
    state->cov.block<3, 3>(9, 9) = 0.0004 * Eigen::Matrix3d::Identity();
    // Gyro bias.
    state->cov.block<3, 3>(12, 12) = 0.0004 * Eigen::Matrix3d::Identity();

    return true;
}
bool ImuNDTLocalization::ComputeG_R_IFromImuData(Eigen::Matrix3d* G_R_I) {
    // Compute mean and std of the imu buffer.
    Eigen::Vector3d sum_acc(0., 0., 0.);
    for (const auto imu_data : imu_buffer_) {
        sum_acc += imu_data->acc;
    }
    const Eigen::Vector3d mean_acc = sum_acc / (double)imu_buffer_.size();

    Eigen::Vector3d sum_err2(0., 0., 0.);
    for (const auto imu_data : imu_buffer_) {
        sum_err2 += (imu_data->acc - mean_acc).cwiseAbs2();
    }
    const Eigen::Vector3d std_acc = (sum_err2 / (double)imu_buffer_.size()).cwiseSqrt();

    if (std_acc.maxCoeff() > kAccStdLimit) {
        std::cout << "[ComputeG_R_IFromImuData]: Too big acc std: " << std_acc.transpose()<<endl;
        return false;
    }

    // Compute rotation.
    // Please refer to 
    // https://github.com/rpng/open_vins/blob/master/ov_core/src/init/InertialInitializer.cpp
    
    // Three axises of the ENU frame in the IMU frame.
    // z-axis.
    const Eigen::Vector3d& z_axis = mean_acc.normalized(); 

    // x-axis.
    Eigen::Vector3d x_axis = 
        Eigen::Vector3d::UnitX() - z_axis * z_axis.transpose() * Eigen::Vector3d::UnitX();
    x_axis.normalize();

    // y-axis.
    Eigen::Vector3d y_axis = z_axis.cross(x_axis);
    y_axis.normalize();

    Eigen::Matrix3d I_R_G;
    I_R_G.block<3, 1>(0, 0) = x_axis;
    I_R_G.block<3, 1>(0, 1) = y_axis;
    I_R_G.block<3, 1>(0, 2) = z_axis;

    *G_R_I = I_R_G.transpose();

    return true;
}

inline Eigen::Matrix3d ImuNDTLocalization::GetSkewMatrix(const Eigen::Vector3d& v) {
    Eigen::Matrix3d w;
    w <<  0.,   -v(2),  v(1),
          v(2),  0.,   -v(0),
         -v(1),  v(0),  0.;

    return w;
}

void ImuNDTLocalization::pub_cloud(pcl::PointCloud<pcl::PointXYZI>::Ptr in_cloud, ros::Publisher Publisher)
{
    sensor_msgs::PointCloud2 ros_msgs;
    pcl::toROSMsg(*in_cloud, ros_msgs);
    ros_msgs.header =point_cloud_header_ ;
    ros_msgs.header.frame_id = "velodyne";
    Publisher.publish(ros_msgs);
}

void ImuNDTLocalization::ImuCallback(const sensor_msgs::ImuConstPtr& imu_msg_ptr)
{
    cout<<"222"<<endl;
    ImuDataPtr imu_data_ptr;
    imu_data_ptr->timestamp = imu_msg_ptr->header.stamp.toSec();
    imu_data_ptr->acc << imu_msg_ptr->linear_acceleration.x, 
                        imu_msg_ptr->linear_acceleration.y,
                        imu_msg_ptr->linear_acceleration.z;
    imu_data_ptr->gyro << imu_msg_ptr->angular_velocity.x,
                        imu_msg_ptr->angular_velocity.y,
                        imu_msg_ptr->angular_velocity.z;
    static bool init = false;
    if(!init)
    {
        AddImuData(imu_data_ptr);
        init = true;
        return;
    }
    imuPredict(state_.imu_data_ptr,imu_data_ptr,&state_);
}

void ImuNDTLocalization::NDTCallback(const play_path::Pose2Dstamped pose)
{
    cout<<"111"<<endl;
    NdtPositionDataPtr ndt_data_ptr = std::make_shared<NdtPositionData>();
    ndt_data_ptr->timestamp = pose.header.stamp.toSec();
    ndt_data_ptr->ndt_data <<pose.x,pose.y,0;
    ndt_data_ptr->cov <<0.01,0.01,0;
    static bool init = false;
    if(!init)
    {
        if(!AddNdtPositionData(ndt_data_ptr, &state_))
        {
            return;
        }
        init = true;
        std::cout<<"System initialized!!!"<<endl;
        return;
    }
    UpdateState(ndt_data_ptr,&state_);
    pcl::PointXYZI points;
    points.x = state_.G_p_I[0];
    points.y = state_.G_p_I[1];
    points.z = 0;
    trajectory->push_back(points);
    pub_cloud(trajectory,pos_pub);

}

void ImuNDTLocalization::imuPredict(const ImuDataPtr last_imu, const ImuDataPtr cur_imu, State* state)
{
    // 时间间隔
    const double delta_t = cur_imu->timestamp - last_imu->timestamp;
    const double delta_t2 = delta_t * delta_t;

    // 设置上一个状态
    State last_state = *state;

    // 加速度和陀螺仪
    const Eigen::Vector3d acc_unbias = 0.5 * (last_imu->acc + cur_imu->acc) - last_state.acc_bias;
    const Eigen::Vector3d gyro_unbias = 0.5 * (last_imu->gyro + cur_imu->gyro) - last_state.gyro_bias;

    //状态模型
    state->G_p_I = last_state.G_p_I + last_state.G_v_I * delta_t + 
                0.5 * (last_state.G_R_I * acc_unbias + gravity_) * delta_t2;
    state->G_v_I = last_state.G_v_I + (last_state.G_R_I * acc_unbias + gravity_) * delta_t;
    const Eigen::Vector3d delta_angle_axis = gyro_unbias * delta_t;
    if (delta_angle_axis.norm() > 1e-12) {
        state->G_R_I = last_state.G_R_I * Eigen::AngleAxisd(delta_angle_axis.norm(), delta_angle_axis.normalized()).toRotationMatrix();
    }
      // 状态误差不需要

    // 误差状态的协方差
    Eigen::Matrix<double, 15, 15> Fx = Eigen::Matrix<double, 15, 15>::Identity();
    Fx.block<3, 3>(0, 3)   = Eigen::Matrix3d::Identity() * delta_t;
    Fx.block<3, 3>(3, 6)   = - state->G_R_I * GetSkewMatrix(acc_unbias) * delta_t;
    Fx.block<3, 3>(3, 9)   = - state->G_R_I * delta_t;
    if (delta_angle_axis.norm() > 1e-12) {
        Fx.block<3, 3>(6, 6) = Eigen::AngleAxisd(delta_angle_axis.norm(), delta_angle_axis.normalized()).toRotationMatrix().transpose();
    } else {
        Fx.block<3, 3>(6, 6).setIdentity();
    }
    Fx.block<3, 3>(6, 12)  = - Eigen::Matrix3d::Identity() * delta_t;

    Eigen::Matrix<double, 15, 12> Fi = Eigen::Matrix<double, 15, 12>::Zero();
    Fi.block<12, 12>(3, 0) = Eigen::Matrix<double, 12, 12>::Identity();

    Eigen::Matrix<double, 12, 12> Qi = Eigen::Matrix<double, 12, 12>::Zero();
    Qi.block<3, 3>(0, 0) = delta_t2 * acc_noise_ * Eigen::Matrix3d::Identity();
    Qi.block<3, 3>(3, 3) = delta_t2 * gyro_noise_ * Eigen::Matrix3d::Identity();
    Qi.block<3, 3>(6, 6) = delta_t * acc_bias_noise_ * Eigen::Matrix3d::Identity();
    Qi.block<3, 3>(9, 9) = delta_t * gyro_bias_noise_ * Eigen::Matrix3d::Identity();

    state->cov = Fx * last_state.cov * Fx.transpose() + Fi * Qi * Fi.transpose();

    // imu的时间戳和信息
    state->timestamp = cur_imu->timestamp;
    state->imu_data_ptr = cur_imu;
}

void ImuNDTLocalization::UpdateState(NdtPositionDataPtr ndt_data_ptr, State* state)
{
    const Eigen::Vector3d& G_p_I   = state->G_p_I;
    const Eigen::Matrix3d& G_R_I   = state->G_R_I;
    const Eigen::Matrix3d& V = ndt_data_ptr->cov;
    //计算雅可比
    Eigen::Matrix<double, 3, 15> H = Eigen::Matrix<double, 3, 15>::Zero();
    H.block<2,2>(0,0) = Eigen::Matrix2d::Identity();
    H.block<3,3>(0,6) = - G_R_I * GetSkewMatrix(I_p_ndt_);
    //计算残差
    Eigen::Vector3d residual;
    residual = ndt_data_ptr->ndt_data - (G_p_I + G_R_I * I_p_ndt_);

    // EKF.
    const Eigen::MatrixXd& P = state->cov;
    const Eigen::MatrixXd K = P * H.transpose() * (H * P * H.transpose() + V).inverse();
    const Eigen::VectorXd delta_x = K * residual;

    //更新状态矩阵
    state->G_p_I     += delta_x.block<3, 1>(0, 0);
    state->G_v_I     += delta_x.block<3, 1>(3, 0);
    state->acc_bias  += delta_x.block<3, 1>(9, 0);
    state->gyro_bias += delta_x.block<3, 1>(12, 0);

    if (delta_x.block<3, 1>(6, 0).norm() > 1e-12) {
        state->G_R_I *= Eigen::AngleAxisd(delta_x.block<3, 1>(6, 0).norm(), delta_x.block<3, 1>(6, 0).normalized()).toRotationMatrix();
    }

    //更新协方差矩阵
    const Eigen::MatrixXd I_KH = Eigen::Matrix<double, 15, 15>::Identity() - K * H;
    state->cov = I_KH * P * I_KH.transpose() + K * V * K.transpose();
    

}
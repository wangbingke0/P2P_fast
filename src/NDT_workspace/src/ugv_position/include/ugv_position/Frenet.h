#pragma once
#include <iostream>
#include <cmath>
#include <string>

#include "yaml-cpp/yaml.h"
#include "ugv_position/variable.h"
#include "ugv_position/Reference_line.h"
#include "ugv_position/Sp.h"

using namespace std;

typedef pcl::PointXYZI PointType;

double curve_angle = 30;
double spiral_step = 0.8;

void globalpath_generating(const pcl::PointCloud<PointType>::Ptr record_path, pcl::PointCloud<PointType>::Ptr global_path,
                           VEC_1D &referenceline_x, VEC_1D &referenceline_y);
void generate_reference_line(Spline2D &Trajectory, std::shared_ptr<ReferenceLine> reference_line, pcl::PointCloud<PointType>::Ptr global_path);
class Frenet
{
public:
    Frenet();

    void FrenetPathPlan(double T_set, double T_MAX, int stop_num, std::vector<ugv_stop_node> &ugv_stop_nodes, std::shared_ptr<ReferenceLine> reference_line,
                        VEC_1D &referenceline_x, VEC_1D &referenceline_y, int given_vehicle_speed, int pursuit_point_index,
                        std::vector<double> &vec_derta_d, location_posture &car_position_posture, bool &LOCK_reset_frenet, State_type car_state,
                        pcl::PointCloud<pcl::PointXYZI>::Ptr in_path_line,
                        pcl::PointCloud<pcl::PointXYZI>::Ptr fixed_barrier, pcl::PointCloud<pcl::PointXYZI>::Ptr dynamic_barrier,
                        double obstacle_detection_angle, pcl::PointCloud<pcl::PointXYZI>::Ptr autocharge_nodes,
                        pcl::PointCloud<pcl::PointXYZI>::Ptr out_path_line, bool &frenet_arrive, bool &frenet_over, double boundary_offset);

    void FrenetAvoidPathPlan(double T_set, double T_MAX, int stop_num, std::vector<ugv_stop_node> &ugv_stop_nodes, std::shared_ptr<ReferenceLine> reference_line_avoid,
                             VEC_1D &referenceline_avoid_barrier_x, VEC_1D &referencereferenceline_avoid_barrier_xline_y, int given_vehicle_speed, int pursuit_point_index,
                             std::vector<double> &vec_derta_d_avoid_barrier,
                             location_posture &car_position_posture, bool &LOCK_reset_frenet, int &LOCK_global_path, State_type car_state,
                             pcl::PointCloud<pcl::PointXYZI>::Ptr in_path_line,
                             pcl::PointCloud<pcl::PointXYZI>::Ptr fixed_barrier, pcl::PointCloud<pcl::PointXYZI>::Ptr dynamic_barrier,
                             double obstacle_detection_angle, pcl::PointXYZI &end_point, pcl::PointCloud<pcl::PointXYZI>::Ptr out_path_line);
    void FrenetPathPlan1(double T_set, double T_MAX, std::shared_ptr<ReferenceLine> reference_line,
                            Spline2D &Trajectory, int given_vehicle_speed, int pursuit_point_index,
                            std::vector<double> &vec_derta_d, location_posture &car_position_posture, 
                            pcl::PointCloud<pcl::PointXYZI>::Ptr in_path_line,
                            pcl::PointCloud<pcl::PointXYZI>::Ptr fixed_barrier, pcl::PointCloud<pcl::PointXYZI>::Ptr dynamic_barrier,
                            double obstacle_detection_angle, 
                            pcl::PointCloud<pcl::PointXYZI>::Ptr out_path_line, bool &frenet_arrive, bool &frenet_over, double boundary_offset);

    double get_time();

    double init_time = 0;
    double seconds_2 = 0;
    double lateral_error = 0.0;
    double lateral_error_barrier = 0.0;
    double T_set_max;
    double T_set_mid;
    double T_set_min;
    double T_set_avoid;
    int pursuit_point_index_min;
    int pursuit_point_index_mid;
    int pursuit_point_index_max;

private:
    YAML::Node config_frenet;
    const string path = "../config.yaml";

    double min_road_width_;
    double max_road_width_;
    double road_width_step;
    double road_width_step_avoid;
    double time_step;
    double max_turning_angle;
    double max_curvature;
    double collision_detection_radius_for_fixed_barrier;
    double collision_detection_radius_for_dynamic_barrier;
    double collision_detection_radius_for_dynamic_barrier_avoid;
    double collision_detection_radius_for_fixed_barrier_avoid;
};

struct Frenet_path
{
    std::vector<float> d; // 定义向量存放每条路径上每个路径点的d坐标
    std::vector<float> s; // 定义向量存放每条路径上每个路径点的s坐标
    std::vector<float> x; // 定义向量存放每条路径上每个路径点的x坐标
    std::vector<float> y; // 定义向量存放每条路径上每个路径点的y坐标
    std::vector<float> yaw;
    std::vector<float> ds;
    std::vector<float> curvature;
    double max_curvature;
    float cost; // 定义变量来记录每条路径的性能指标
};

void calc_global_paths(std::vector<Frenet_path> &path_list, Spline2D &trajectory);
// {
//     for (std::vector<Frenet_path>::iterator current_path = path_list.begin(); current_path != path_list.end(); current_path++)
//     {
//         for (size_t i = 0; i < current_path->s.size(); i++)
//         {
//             if (current_path->s[i] >= trajectory.s.back())
//             {
//                 break;
//             }
//             std::array<double, 2> poi = trajectory.calc_postion(current_path->s[i]);
//             double di = current_path->d[i];
//             double yaw = trajectory.calc_yaw(current_path->s[i]);
//             double x = poi[0] + di * std::cos(yaw + M_PI / 2.0);
//             double y = poi[1] + di * std::sin(yaw + M_PI / 2.0);
//             current_path->x.emplace_back(x);
//             current_path->y.emplace_back(y);
//         }

//         for (size_t i = 0; i < current_path->x.size() - 1; i++)
//         {
//             double dx = current_path->x[i + 1] - current_path->x[i];
//             double dy = current_path->y[i + 1] - current_path->y[i];
//             current_path->yaw.emplace_back(std::atan2(dy, dx));
//             current_path->ds.emplace_back(std::sqrt(dx * dx + dy * dy));
//         }
//         current_path->yaw.emplace_back(current_path->yaw.back());
//         current_path->ds.emplace_back(current_path->ds.back());

//         current_path->max_curvature = std::numeric_limits<double>::min();
//         for (size_t i = 0; i < current_path->x.size() - 1; i++)
//         {
//             current_path->curvature.emplace_back((current_path->yaw[i + 1] - current_path->yaw[i]) / current_path->ds[i]);
//             if (current_path->curvature.back() > current_path->max_curvature)
//             {
//                 current_path->max_curvature = current_path->curvature.back();
//             }
//         }
//     }
// }
#include <ros/ros.h>
#include <ros/package.h>
#include "ugv_position/Frenet.h"
#include <pcl/io/pcd_io.h>
void calc_global_paths(std::vector<Frenet_path> &path_list, Spline2D &trajectory)
{
    for (std::vector<Frenet_path>::iterator current_path = path_list.begin(); current_path != path_list.end(); current_path++)
    {
        for (size_t i = 0; i < current_path->s.size(); i++)
        {
            if (current_path->s[i] >= trajectory.s.back())
            {
                break;
            }
            std::array<double, 2> poi = trajectory.calc_postion(current_path->s[i]);
            double di = current_path->d[i];
            double yaw = trajectory.calc_yaw(current_path->s[i]);

            double x = poi[0] + di * std::cos(yaw + M_PI / 2.0);
            double y = poi[1] + di * std::sin(yaw + M_PI / 2.0);

            // double x1 = poi[0] - sin(yaw) * di;
            // double y1 = poi[1] + cos(yaw) * di;
            // if ((abs(x - x1) > 1e-3) || (abs(y - y1) > 1e-3))
            // {
            //     std::cout << " " << x << " " << y << " " << x1 << " " <<  y1 << std::endl;
            // }

            current_path->x.emplace_back(x);
            current_path->y.emplace_back(y);
        }
    }
}

Frenet::Frenet()
{
    std::string yaml_path = ros::package::getPath("ugv_position");
    yaml_path=yaml_path+"/config.yaml";
    config_frenet = YAML::LoadFile(yaml_path);
    T_set_max = config_frenet["T_SET_MAX_"].as<double>();
    T_set_mid = config_frenet["T_SET_MID_"].as<double>();
    T_set_min = config_frenet["T_SET_MIN_"].as<double>();
    T_set_avoid = config_frenet["T_SET_AVOID_"].as<double>();
    pursuit_point_index_max = config_frenet["PURSUIT_POINT_INDEX_MAX_"].as<int>();
    pursuit_point_index_mid = config_frenet["PURSUIT_POINT_INDEX_MID_"].as<int>();
    pursuit_point_index_min = config_frenet["PURSUIT_POINT_INDEX_MIN_"].as<int>();
    collision_detection_radius_for_fixed_barrier = config_frenet["FIXED_BARRIER_RADIUS_"].as<double>();
    collision_detection_radius_for_dynamic_barrier = config_frenet["DYNAMIC_BARRIER_RADIUS_"].as<double>();
    collision_detection_radius_for_fixed_barrier_avoid = config_frenet["FIXED_BARRIER_RADIUS_AVOID_"].as<double>();
    collision_detection_radius_for_dynamic_barrier_avoid = config_frenet["DYNAMIC_BARRIER_RADIUS_AVOID_"].as<double>();
    max_turning_angle = config_frenet["MAX_TURNING_ANGLE_"].as<double>();
    max_curvature = config_frenet["MAX_CURVATURE_"].as<double>();

    min_road_width_ = config_frenet["MIN_ROAD_WIDTH_"].as<double>();
    max_road_width_ = config_frenet["MAX_ROAD_WIDTH_"].as<double>();
    road_width_step = config_frenet["ROAD_WIDTH_STEP_"].as<double>();
    road_width_step_avoid = config_frenet["ROAD_WIDTH_STEP_AVOID_"].as<double>();
    time_step = config_frenet["TIME_STEP_"].as<double>();

    init_time = get_time();
    seconds_2 = get_time();
}

double Frenet::get_time()
{
    timespec time_second;
    clock_gettime(CLOCK_REALTIME, &time_second);
    double seconds = time_second.tv_sec + (time_second.tv_nsec / 1e9);
    return seconds;
}

void Frenet::FrenetPathPlan(double T_set, double T_MAX, int stop_num, std::vector<ugv_stop_node> &ugv_stop_nodes, std::shared_ptr<ReferenceLine> reference_line,
                            VEC_1D &referenceline_x, VEC_1D &referenceline_y, int given_vehicle_speed, int pursuit_point_index,
                            std::vector<double> &vec_derta_d, location_posture &car_position_posture, bool &LOCK_reset_frenet, State_type car_state,
                            pcl::PointCloud<pcl::PointXYZI>::Ptr in_path_line,
                            pcl::PointCloud<pcl::PointXYZI>::Ptr fixed_barrier, pcl::PointCloud<pcl::PointXYZI>::Ptr dynamic_barrier,
                            double obstacle_detection_angle, pcl::PointCloud<pcl::PointXYZI>::Ptr autocharge_nodes,
                            pcl::PointCloud<pcl::PointXYZI>::Ptr out_path_line, bool &frenet_arrive, bool &frenet_over, double boundary_offset)
{
    static double sj = 0, last_d = 0;
    static int last_nearest_index = 0;
    static double Drem;
    static int switchNum = 0;
    static int cnst = 0, LOCK_sec = 0;
    ///////////////////////////////////////
    // 使用car_state != ST_CHOOSEPOINT当车的状态为选点是,Frenet不会重新复位，能够继续画点规划路径。
    // 其他状态把Frenet参数清空,保证每次为全新的Frenet
    if (LOCK_reset_frenet && car_state != ST_CHOOSEPOINT)
    {
        sj = 0, last_d = 0, Drem = 0; // double
        last_nearest_index = 0;       // int
        LOCK_sec = 0;
        switchNum = 0;
        cnst = 0;
        LOCK_reset_frenet = false;
        return;
    }

    pcl::PointCloud<pcl::PointXYZI>::Ptr cliped_obstacle(new pcl::PointCloud<pcl::PointXYZI>);
    for (int i = 0; i < dynamic_barrier->points.size(); i++) // 获得车角度80以内的障碍物
    {
        double a_barrier_car = car_position_posture.car_pos.y - dynamic_barrier->points[i].y;
        double b_barrier_car = dynamic_barrier->points[i].x - car_position_posture.car_pos.x;
        double ang_barrier_car = atan2(-a_barrier_car, b_barrier_car);
        double barrierAngleDis = ang_barrier_car - car_position_posture.yaw;
        // 针对车头过+-pi情况,需要特殊计算点云
        if (fabs(barrierAngleDis) > M_PI)
        {
            barrierAngleDis = 2 * M_PI - fabs(barrierAngleDis);
        }
        if (fabs(barrierAngleDis) < obstacle_detection_angle)
            cliped_obstacle->points.push_back(dynamic_barrier->points[i]);
    }

    double vehicle_x = car_position_posture.car_pos.x;
    double vehicle_y = car_position_posture.car_pos.y;
    double ptr_s, ptr_d;
    ReferencePoint Target_point = reference_line->QueryNearestPointByPosition(vehicle_x, vehicle_y);
    reference_line->cartesian_to_frenet(Target_point, vehicle_x, vehicle_y, ptr_s, ptr_d);
    sj = ptr_s;
    // cout << "sj " << ptr_s << " d " << ptr_d << endl;

    double derta_d;
    double seconds = get_time();
    // double derta_d_temp = (ptr_d-last_d)/((time-time_1).toSec());
    double derta_d_temp = (ptr_d - last_d) / ((seconds - seconds_2));

    if (LOCK_sec == 0)
    {
        for (int i = 0; i < 16; i++)
        {
            vec_derta_d.push_back(0);
        }
        LOCK_sec = 1;
    }
    vec_derta_d[15] = vec_derta_d[14];
    vec_derta_d[14] = vec_derta_d[13];
    vec_derta_d[13] = vec_derta_d[12];
    vec_derta_d[12] = vec_derta_d[11];
    vec_derta_d[11] = vec_derta_d[10];
    vec_derta_d[10] = vec_derta_d[9];
    vec_derta_d[9] = vec_derta_d[8];
    vec_derta_d[8] = vec_derta_d[7];
    vec_derta_d[7] = vec_derta_d[6];
    vec_derta_d[6] = vec_derta_d[5];
    vec_derta_d[5] = vec_derta_d[4];
    vec_derta_d[4] = vec_derta_d[3];
    vec_derta_d[3] = vec_derta_d[2];
    vec_derta_d[2] = vec_derta_d[1];
    vec_derta_d[1] = vec_derta_d[0];
    vec_derta_d[0] = derta_d_temp;
    if (cnst < vec_derta_d.size())
    {
        cnst++;
        derta_d = 0.0;
        // derta_d = derta_d_temp;
    }
    else
    {
        std::vector<double> vec_derta_d1;
        for (int i = 0; i < vec_derta_d.size(); i++)
        {
            vec_derta_d1.push_back(vec_derta_d[i]);
        }
        for (int i = 0; i < vec_derta_d1.size(); i++)
        {
            for (int j = 0; j < vec_derta_d1.size() - i; j++)
            {
                if (vec_derta_d1[j] > vec_derta_d1[j + 1])
                {
                    double temp = vec_derta_d1[j];
                    vec_derta_d1[j] = vec_derta_d1[j + 1];
                    vec_derta_d1[j + 1] = temp;
                }
            }
        }

        double sum = 0;
        for (int i = 2; i < vec_derta_d1.size() - 2; i++)
        {
            sum += vec_derta_d1[i];
        }
        derta_d = sum / (vec_derta_d1.size() - 4);
    }
    if (fabs(derta_d) > 0.87)
    {
        double sig = 0;
        if (derta_d >= 0)
            sig = 1;
        else
            sig = -1;
        derta_d = 0.87 * sig;
    }
    // derta_d = derta_d_temp;
    last_d = ptr_d;
    lateral_error = last_d;
    // cout << " lateral_error: " << lateral_error << endl;
    seconds_2 = seconds;
    std::vector<Frenet_path> path_list;
    path_list.clear();
    std::vector<Frenet_path> path_list_no_crash;
    path_list_no_crash.clear();

    double dis_car_to_inspection;
    if (car_state == ST_AUTOCHARGE)
    {
        dis_car_to_inspection = sqrt(pow(car_position_posture.car_pos.x - autocharge_nodes->points[0].x, 2) +
                                     pow(car_position_posture.car_pos.y - autocharge_nodes->points[0].y, 2));
    }
    else if (car_state == ST_INSPECTION)
    {
        dis_car_to_inspection = sqrt(pow(car_position_posture.car_pos.x - ugv_stop_nodes[stop_num].inspection_point(0), 2) +
                                     pow(car_position_posture.car_pos.y - ugv_stop_nodes[stop_num].inspection_point(1), 2));
    }
    ReferencePoint Forward_point = reference_line->QueryFrontPointByPosition(vehicle_x, vehicle_y);
    double current_kappa = abs(Forward_point.curvature);
    double current_speed = given_vehicle_speed;
    if (current_kappa > 0.1 || abs(Target_point.curvature) > 0.1) {
        current_speed = 400;
    }
    double s_step = current_speed / 1000.0;
    double terminal = reference_line->trajectory_points.back().s;
    double T_current = (terminal - sj) * 1000.0 / current_speed;
    T_current = max(1.0, min(T_current, (double)T_set));
    double min_road_width, max_road_width;
    if (ugv_stop_nodes.size() > stop_num && car_state != ST_AUTOCHARGE)
    {
        min_road_width = -boundary_offset;
        max_road_width = boundary_offset;
    }
    else
    {
        min_road_width = min_road_width_;
        max_road_width = max_road_width_;
    }
    for (double x = min_road_width; x <= max_road_width; x += ((max_road_width - min_road_width) / 4.0))
    {
        for (float T = T_current; T <= T_current + 1; T += time_step)
        {
            double alpha_0 = ptr_d;
            double alpha_1 = 0;
            double alpha_2 = (3 * x - 3 * alpha_0 - 2 * T * alpha_1) / (T * T);
            double alpha_3 = (-alpha_1 - 2 * alpha_2 * T) / (3 * T * T);

            Frenet_path path;
            path.d.clear();
            path.s.clear();

            double d_element;
            // double d_sum = 0;
            // for(int t=0; t<=T; t++)
            for (float t = 0; t <= T; t += time_step)
            {
                int d_element_temp = (alpha_0 + alpha_1 * t + alpha_2 * t * t + alpha_3 * t * t * t) * 1000000;
                d_element = (double)(d_element_temp / 1000000.0);
                // 解决局部路径规划线超出巡检点
                // if (given_vehicle_speed / 1000 * t > dis_car_to_inspection && dis_car_to_inspection <= 10)
                // {
                //     break; // debug
                // }
                path.d.push_back(d_element);
                // d_sum += d_element * d_element;
                path.s.push_back(sj + s_step * t);
                // if ((path.s.back() - path.s.front()) > T * 0.4 || path.s.back() > terminal)
                if (path.s.back() > terminal)
                {
                    break;
                }
            }

            path.cost = 1 * d_element * d_element;
            // if (path.d.size() >= 3)
            // {
            //     double tracing_d = path.d[2];
            //     path.cost += 3 * tracing_d * tracing_d;
            // }
            // path.cost = d_element * d_element;
            // path.cost = 0.0001 * T + d_element * d_element; // todo zcm
            // path.cost =(0.4*0.4) / T + d_element * d_element;
            path_list.push_back(path);
        }
    }
    Spline2D Trajectory;
    Trajectory.spline2D(referenceline_x, referenceline_y);
    calc_global_paths(path_list, Trajectory);
    // cout << "start" << endl;

    // cout << "spline success";
    // cout << " path_list.size(): " << path_list.size() << std::endl;

    vector<Frenet_path> path_list_no_crash_left, path_list_no_crash_right, path_list_no_crash_middle;
    int m, n, l, l_2;
    for (m = 0; m < path_list.size(); m++)
    {
        // cout << m << "path_list[m].d.size()" << path_list[m].d.size();
        // cout << m;
        // if (path_list[m].d.size() <= 1)
        // {
        //     continue;
        // }
        for (n = 0; n < path_list[m].d.size(); n++)
        {

            for (l = 0; l < cliped_obstacle->points.size(); l++)
            {
                if (isnan(path_list[m].x[n]) || isnan(path_list[m].y[n]))
                {
                    break;
                }
                float derta_x = cliped_obstacle->points[l].x - path_list[m].x[n];
                float derta_y = cliped_obstacle->points[l].y - path_list[m].y[n];
                float dis_barrier = sqrt(derta_x * derta_x + derta_y * derta_y);
                if (dis_barrier < collision_detection_radius_for_dynamic_barrier) // 0.8
                    break;
            }
            if (l < cliped_obstacle->points.size())
                break;

            for (l_2 = 0; l_2 < fixed_barrier->points.size(); l_2++)
            {
                if (isnan(path_list[m].x[n]) || isnan(path_list[m].y[n]))
                {
                    break;
                }
                float derta_x = fixed_barrier->points[l_2].x - path_list[m].x[n];
                float derta_y = fixed_barrier->points[l_2].y - path_list[m].y[n];
                float dis_barrier = sqrt(derta_x * derta_x + derta_y * derta_y);
                if (dis_barrier < collision_detection_radius_for_fixed_barrier)
                    break;
            }
            if (l_2 < fixed_barrier->points.size())
                break;
        }

        if (n < path_list[m].d.size())
        {
            continue;
        }
        path_list_no_crash.push_back(path_list[m]);
        if (path_list[m].d.back() >= 0)
        {
            path_list_no_crash_left.push_back(path_list[m]);
            // cout << "left" << endl;
        }
        else if (path_list[m].d.back() < 0)
        {
            path_list_no_crash_right.push_back(path_list[m]);
            // cout << "right" << endl;
        }
    }

    // cout << "end" << endl;

    double min_cost = std::numeric_limits<double>::max();
    int index;
    if (path_list_no_crash.size() > 0)
    {
        Frenet_path FinalPath;
        for (int i = 0; i < path_list_no_crash.size(); i++)
        {
            if (path_list_no_crash[i].cost <= min_cost)
            {
                min_cost = path_list_no_crash[i].cost;
                index = i;
            }
        }
        if (Drem * path_list_no_crash[index].d[path_list_no_crash[index].d.size() - 1] < 0)
        {
            switchNum++;
            if (switchNum <= 200)
            {
                double min_cost_temp = std::numeric_limits<double>::max();
                int indd;
                if (Drem > 0 && path_list_no_crash_left.size() > 0)
                {
                    for (int i = 0; i < path_list_no_crash_left.size(); i++)
                    {
                        if (path_list_no_crash_left[i].cost <= min_cost_temp)
                        {
                            min_cost_temp = path_list_no_crash_left[i].cost;
                            indd = i;
                        }
                    }
                    FinalPath = path_list_no_crash_left[indd];
                }
                else if (Drem < 0 && path_list_no_crash_right.size() > 0)
                {
                    for (int i = 0; i < path_list_no_crash_right.size(); i++)
                    {
                        if (path_list_no_crash_right[i].cost <= min_cost_temp)
                        {
                            min_cost_temp = path_list_no_crash_right[i].cost;
                            indd = i;
                        }
                    }
                    FinalPath = path_list_no_crash_right[indd];
                }
                else
                {
                    FinalPath = path_list_no_crash[index];
                }
            }
            else
            {
                FinalPath = path_list_no_crash[index];
                switchNum = 0;
            }
        }
        else
        {
            switchNum = 0;
            FinalPath = path_list_no_crash[index];
        }
        Drem = FinalPath.d.front();
        // stopping
        double destination = reference_line->trajectory_points.back().s;
        
        int length_line = in_path_line->points.size();
        if (length_line == 0)
        {
            cout << "length_line == 0" << endl;
        }
        double dis_error_x = in_path_line->points[length_line - 1].x - car_position_posture.car_pos.x;
        double dis_error_y = in_path_line->points[length_line - 1].y - car_position_posture.car_pos.y;
        double dis_error = sqrt(pow(dis_error_x, 2) + pow(dis_error_y, 2));
        // cout << "destination - sj " << destination - sj << endl;
        if ((destination > sj) && fabs(destination - sj) > 0.1)
        {
            for (int i = 0; i < FinalPath.x.size(); i++)
            {
                pcl::PointXYZI path_point;
                path_point.x = FinalPath.x[i];
                path_point.y = FinalPath.y[i];
                out_path_line->points.push_back(path_point);
            }
            // 上面线的可变长度的，这里追踪点也是可变的
            if (dis_car_to_inspection <= 3 && dis_car_to_inspection > 0) // debug
            {
                int i = out_path_line->points.size();
                pursuit_point_index = (i > 3) ? (i - 3) : i;
            }
        }
        else if  (fabs(destination - sj) <= 0.1)
        {
            // cout << "---------- sj: " << sj << "  destination: " << destination << endl;
            frenet_over = true;
            cout << "frenet_over = true" << endl;
        }
    }
}

void Frenet::FrenetPathPlan1(double T_set, double T_MAX, std::shared_ptr<ReferenceLine> reference_line,
                            Spline2D &Trajectory, int given_vehicle_speed, int pursuit_point_index,
                            std::vector<double> &vec_derta_d, location_posture &car_position_posture, 
                            pcl::PointCloud<pcl::PointXYZI>::Ptr in_path_line,
                            pcl::PointCloud<pcl::PointXYZI>::Ptr fixed_barrier, pcl::PointCloud<pcl::PointXYZI>::Ptr dynamic_barrier,
                            double obstacle_detection_angle, 
                            pcl::PointCloud<pcl::PointXYZI>::Ptr out_path_line, bool &frenet_arrive, bool &frenet_over, double boundary_offset)
{
    static double sj = 0, last_d = 0;
    static int last_nearest_index = 0;
    static double Drem;
    static int switchNum = 0;
    static int cnst = 0, LOCK_sec = 0;
    pcl::PointCloud<pcl::PointXYZI>::Ptr cliped_obstacle(new pcl::PointCloud<pcl::PointXYZI>);
    
    for (int i = 0; i < dynamic_barrier->points.size(); i++) // 获得车角度80以内的障碍物
    {
        double a_barrier_car = car_position_posture.car_pos.y - dynamic_barrier->points[i].y;
        double b_barrier_car = dynamic_barrier->points[i].x - car_position_posture.car_pos.x;
        double ang_barrier_car = atan2(-a_barrier_car, b_barrier_car);
        double barrierAngleDis = ang_barrier_car - car_position_posture.yaw;
        // 针对车头过+-pi情况,需要特殊计算点云
        if (fabs(barrierAngleDis) > M_PI)
        {
            barrierAngleDis = 2 * M_PI - fabs(barrierAngleDis);
        }
        if (fabs(barrierAngleDis) < obstacle_detection_angle)
            cliped_obstacle->points.push_back(dynamic_barrier->points[i]);
    }

    double vehicle_x = car_position_posture.car_pos.x;
    double vehicle_y = car_position_posture.car_pos.y;
    double ptr_s, ptr_d;
    ReferencePoint Target_point = reference_line->QueryNearestPointByPosition(vehicle_x, vehicle_y);
    reference_line->cartesian_to_frenet(Target_point, vehicle_x, vehicle_y, ptr_s, ptr_d); //得到 s和d
    sj = ptr_s;
    // cout << "sj " << ptr_s << " d " << ptr_d << endl;

    double derta_d;
    double seconds = get_time();
    // double derta_d_temp = (ptr_d-last_d)/((time-time_1).toSec());
    double derta_d_temp = (ptr_d - last_d) / ((seconds - seconds_2));  //d'

    if (LOCK_sec == 0)
    {
        for (int i = 0; i < 16; i++)
        {
            vec_derta_d.push_back(0);
        }
        LOCK_sec = 1;
    }
    vec_derta_d[15] = vec_derta_d[14];
    vec_derta_d[14] = vec_derta_d[13];
    vec_derta_d[13] = vec_derta_d[12];
    vec_derta_d[12] = vec_derta_d[11];
    vec_derta_d[11] = vec_derta_d[10];
    vec_derta_d[10] = vec_derta_d[9];
    vec_derta_d[9] = vec_derta_d[8];
    vec_derta_d[8] = vec_derta_d[7];
    vec_derta_d[7] = vec_derta_d[6];
    vec_derta_d[6] = vec_derta_d[5];
    vec_derta_d[5] = vec_derta_d[4];
    vec_derta_d[4] = vec_derta_d[3];
    vec_derta_d[3] = vec_derta_d[2];
    vec_derta_d[2] = vec_derta_d[1];
    vec_derta_d[1] = vec_derta_d[0];
    vec_derta_d[0] = derta_d_temp;
    if (cnst < vec_derta_d.size())
    {
        cnst++;
        derta_d = 0.0;
        // derta_d = derta_d_temp;
    }
    else
    {
        std::vector<double> vec_derta_d1;
       
        for (int i = 0; i < vec_derta_d.size(); i++)
        {
            vec_derta_d1.push_back(vec_derta_d[i]);
        }
        for (int i = 0; i < vec_derta_d1.size(); i++)
        {
            for (int j = 0; j < vec_derta_d1.size() - i; j++)
            {
                if (vec_derta_d1[j] > vec_derta_d1[j + 1])
                {
                    double temp = vec_derta_d1[j];
                    vec_derta_d1[j] = vec_derta_d1[j + 1];
                    vec_derta_d1[j + 1] = temp;
                }
            }
        }

        double sum = 0;
        for (int i = 2; i < vec_derta_d1.size() - 2; i++)
        {
            sum += vec_derta_d1[i];
        }
        derta_d = sum / (vec_derta_d1.size() - 4);
    }
    // /////////////////////////////////////////////////////////////////////////////////////////////////////////
    if (fabs(derta_d) > 0.87)
    {
        double sig = 0;
        if (derta_d >= 0)
            sig = 1;
        else
            sig = -1;
        derta_d = 0.87 * sig;
    }
    // derta_d = derta_d_temp;
    last_d = ptr_d;
    lateral_error = last_d;
    // cout << " lateral_error: " << lateral_error << endl;
    seconds_2 = seconds;
    std::vector<Frenet_path> path_list;
    path_list.clear();
    std::vector<Frenet_path> path_list_no_crash;
    path_list_no_crash.clear();

    double dis_car_to_inspection;
    // if (car_state == ST_AUTOCHARGE)
    // {
    //     dis_car_to_inspection = sqrt(pow(car_position_posture.car_pos.x - autocharge_nodes->points[0].x, 2) +
    //                                  pow(car_position_posture.car_pos.y - autocharge_nodes->points[0].y, 2));
    // }
    // else if (car_state == ST_INSPECTION)
    // {
    //     dis_car_to_inspection = sqrt(pow(car_position_posture.car_pos.x - ugv_stop_nodes[stop_num].inspection_point(0), 2) +
    //                                  pow(car_position_posture.car_pos.y - ugv_stop_nodes[stop_num].inspection_point(1), 2));
    // }
    ReferencePoint Forward_point = reference_line->QueryFrontPointByPosition(vehicle_x, vehicle_y);
    double current_kappa = abs(Forward_point.curvature);
    double current_speed = given_vehicle_speed;
    if (current_kappa > 0.1 || abs(Target_point.curvature) > 0.1) {
        current_speed = 0.4;
    }
    double s_step = current_speed;
    double terminal = reference_line->trajectory_points.back().s;
    double T_current = (terminal - sj) / current_speed;
    T_current = max(1.0, min(T_current, (double)T_set));
    double min_road_width, max_road_width;
    // if (ugv_stop_nodes.size() > stop_num && car_state != ST_AUTOCHARGE)
    // {
        min_road_width = -boundary_offset;
        max_road_width = boundary_offset;
    // }
    // else
    // {
    //     min_road_width = min_road_width_;
    //     max_road_width = max_road_width_;
    // }
    for (double x = min_road_width; x <= max_road_width; x += ((max_road_width - min_road_width) / 4.0))
    {
        for (float T = T_current; T <= T_current + 1; T += time_step)
        {
            double alpha_0 = ptr_d;
            double alpha_1 = 0;
            double alpha_2 = (3 * x - 3 * alpha_0 - 2 * T * alpha_1) / (T * T);
            double alpha_3 = (-alpha_1 - 2 * alpha_2 * T) / (3 * T * T);

            Frenet_path path;
            path.d.clear();
            path.s.clear();

            double d_element;
            // double d_sum = 0;
            // for(int t=0; t<=T; t++)
            for (float t = 0; t <= T; t += time_step)
            {
                int d_element_temp = (alpha_0 + alpha_1 * t + alpha_2 * t * t + alpha_3 * t * t * t) * 1000000;
                d_element = (double)(d_element_temp / 1000000.0);
                // 解决局部路径规划线超出巡检点
                // if (given_vehicle_speed / 1000 * t > dis_car_to_inspection && dis_car_to_inspection <= 10)
                // {
                //     break; // debug
                // }
                path.d.push_back(d_element);
                // d_sum += d_element * d_element;
                path.s.push_back(sj + s_step * t);
                // if ((path.s.back() - path.s.front()) > T * 0.4 || path.s.back() > terminal)
                if (path.s.back() > terminal)
                {
                    break;
                }
            }

            path.cost = 1 * d_element * d_element;
            // if (path.d.size() >= 3)
            // {
            //     double tracing_d = path.d[2];
            //     path.cost += 3 * tracing_d * tracing_d;
            // }
            // path.cost = d_element * d_element;
            // path.cost = 0.0001 * T + d_element * d_element; // todo zcm
            // path.cost =(0.4*0.4) / T + d_element * d_element;
            path_list.push_back(path);
        }
    }
    calc_global_paths(path_list, Trajectory);
    //cout << "start" << endl;
    // cout << "spline success";
    // cout << " path_list.size(): " << path_list.size() << std::endl;

    vector<Frenet_path> path_list_no_crash_left, path_list_no_crash_right, path_list_no_crash_middle;
    int m, n, l, l_2;
    for (m = 0; m < path_list.size(); m++)
    {
        // cout << m << "path_list[m].d.size()" << path_list[m].d.size();
        // cout << m;
        // if (path_list[m].d.size() <= 1)
        // {
        //     continue;
        // }
        for (n = 0; n < path_list[m].d.size(); n++)
        {

            for (l = 0; l < cliped_obstacle->points.size(); l++)
            {
                if (isnan(path_list[m].x[n]) || isnan(path_list[m].y[n]))
                {
                    break;
                }
                float derta_x = cliped_obstacle->points[l].x - path_list[m].x[n];
                float derta_y = cliped_obstacle->points[l].y - path_list[m].y[n];
                float dis_barrier = sqrt(derta_x * derta_x + derta_y * derta_y);
                if (dis_barrier < collision_detection_radius_for_dynamic_barrier) // 1.2
                    break;
            }
            if (l < cliped_obstacle->points.size())
                break;

            for (l_2 = 0; l_2 < fixed_barrier->points.size(); l_2++)
            {
                if (isnan(path_list[m].x[n]) || isnan(path_list[m].y[n]))
                {
                    break;
                }
                float derta_x = fixed_barrier->points[l_2].x - path_list[m].x[n];
                float derta_y = fixed_barrier->points[l_2].y - path_list[m].y[n];
                float dis_barrier = sqrt(derta_x * derta_x + derta_y * derta_y);
                if (dis_barrier < collision_detection_radius_for_fixed_barrier)
                    break;
            }
            if (l_2 < fixed_barrier->points.size())
                break;
        }

        if (n < path_list[m].d.size())
        {
            continue;
        }
        path_list_no_crash.push_back(path_list[m]);
        if (path_list[m].d.back() >= 0)
        {
            path_list_no_crash_left.push_back(path_list[m]);
            // cout << "left" << endl;
        }
        else if (path_list[m].d.back() < 0)
        {
            path_list_no_crash_right.push_back(path_list[m]);
            // cout << "right" << endl;
        }
    }
    // cout << "end" << endl;
    double min_cost = std::numeric_limits<double>::max();
    int index;
    //cout<<"path_list_no_crash.size() = "<<path_list_no_crash.size()<<endl;

    if (path_list_no_crash.size() > 0)
    {
        Frenet_path FinalPath;
        for (int i = 0; i < path_list_no_crash.size(); i++)
        {
            if (path_list_no_crash[i].cost <= min_cost)
            {
                min_cost = path_list_no_crash[i].cost;
                index = i;
            }
        }
        if (Drem * path_list_no_crash[index].d[path_list_no_crash[index].d.size() - 1] < 0)
        {
            switchNum++;
            if (switchNum <= 200)
            {
                double min_cost_temp = std::numeric_limits<double>::max();
                int indd;
                if (Drem > 0 && path_list_no_crash_left.size() > 0)
                {
                    for (int i = 0; i < path_list_no_crash_left.size(); i++)
                    {
                        if (path_list_no_crash_left[i].cost <= min_cost_temp)
                        {
                            min_cost_temp = path_list_no_crash_left[i].cost;
                            indd = i;
                        }
                    }
                    FinalPath = path_list_no_crash_left[indd];
                }
                else if (Drem < 0 && path_list_no_crash_right.size() > 0)
                {
                    for (int i = 0; i < path_list_no_crash_right.size(); i++)
                    {
                        if (path_list_no_crash_right[i].cost <= min_cost_temp)
                        {
                            min_cost_temp = path_list_no_crash_right[i].cost;
                            indd = i;
                        }
                    }
                    FinalPath = path_list_no_crash_right[indd];
                }
                else
                {
                    FinalPath = path_list_no_crash[index];
                }
            }
            else
            {
                FinalPath = path_list_no_crash[index];
                switchNum = 0;
            }
        }
        else
        {
            switchNum = 0;
            FinalPath = path_list_no_crash[index];
        }
        Drem = FinalPath.d.front();
        // stopping
        double destination = reference_line->trajectory_points.back().s;
        
        int length_line = in_path_line->points.size();
        if (length_line == 0)
        {
            cout << "length_line == 0" << endl;
        }
        double dis_error_x = in_path_line->points[length_line - 1].x - car_position_posture.car_pos.x;
        double dis_error_y = in_path_line->points[length_line - 1].y - car_position_posture.car_pos.y;
        double dis_error = sqrt(pow(dis_error_x, 2) + pow(dis_error_y, 2));
        // cout << "destination - sj " << destination - sj << endl;
        if ((destination > sj) && fabs(destination - sj) > 0.1)
        {
            for (int i = 0; i < FinalPath.x.size(); i++)
            {
                pcl::PointXYZI path_point;
                path_point.x = FinalPath.x[i];
                path_point.y = FinalPath.y[i];
                out_path_line->points.push_back(path_point);
            }
            // 上面线的可变长度的，这里追踪点也是可变的
            if (dis_car_to_inspection <= 3 && dis_car_to_inspection > 0) // debug
            {
                int i = out_path_line->points.size();
                pursuit_point_index = (i > 3) ? (i - 3) : i;
            }
        }
        else if  (fabs(destination - sj) <= 0.1)
        {
            // cout << "---------- sj: " << sj << "  destination: " << destination << endl;
            frenet_over = true;
            cout << "frenet_over = true" << endl;
        }
    }
}

void Frenet::FrenetAvoidPathPlan(double T_set, double T_MAX, int stop_num, std::vector<ugv_stop_node> &ugv_stop_nodes, std::shared_ptr<ReferenceLine> reference_line_avoid,
                                 VEC_1D &referenceline_avoid_barrier_x, VEC_1D &referenceline_avoid_barrier_y, int given_vehicle_speed, int pursuit_point_index,
                                 std::vector<double> &vec_derta_d_avoid_barrier,
                                 location_posture &car_position_posture, bool &LOCK_reset_frenet, int &LOCK_global_path, State_type car_state,
                                 pcl::PointCloud<pcl::PointXYZI>::Ptr in_path_line,
                                 pcl::PointCloud<pcl::PointXYZI>::Ptr fixed_barrier, pcl::PointCloud<pcl::PointXYZI>::Ptr dynamic_barrier,
                                 double obstacle_detection_angle, pcl::PointXYZI &end_point, pcl::PointCloud<pcl::PointXYZI>::Ptr out_path_line)
{
    static double sj = 0, last_d = 0;
    static int last_nearest_index = 0;
    static double Drem;
    static int switchNum = 0;
    static int cnst = 0, LOCK_sec = 0;
    if (LOCK_reset_frenet)
    {
        sj = 0, last_d = 0, Drem = 0; // double
        last_nearest_index = 0;       // int
        LOCK_sec = 0;
        cnst = 0;
        switchNum = 0;
        LOCK_reset_frenet = false;
        return;
    }
    pcl::PointCloud<pcl::PointXYZI>::Ptr cliped_obstacle(new pcl::PointCloud<pcl::PointXYZI>);
    for (int i = 0; i < dynamic_barrier->points.size(); i++) // 获得车角度80以内的障碍物
    {
        double a_barrier_car = car_position_posture.car_pos.y - dynamic_barrier->points[i].y;
        double b_barrier_car = dynamic_barrier->points[i].x - car_position_posture.car_pos.x;
        double ang_barrier_car = atan2(-a_barrier_car, b_barrier_car);
        double barrierAngleDis = ang_barrier_car - car_position_posture.yaw;
        if (fabs(barrierAngleDis) > M_PI)
        {
            barrierAngleDis = 2 * M_PI - fabs(barrierAngleDis);
        }
        if (fabs(barrierAngleDis) < 80 * M_PI / 180) //
            cliped_obstacle->points.push_back(dynamic_barrier->points[i]);
    }

    double vehicle_x = car_position_posture.car_pos.x;
    double vehicle_y = car_position_posture.car_pos.y;
    double ptr_s, ptr_d;
    ReferencePoint Target_point = reference_line_avoid->QueryNearestPointByPosition(vehicle_x, vehicle_y);
    reference_line_avoid->cartesian_to_frenet(Target_point, vehicle_x, vehicle_y, ptr_s, ptr_d);
    sj = ptr_s;
    // cout << "sj " << ptr_s << " d " << ptr_d << endl;

    // calculate delta_d
    // static int cnst = 0, LOCK_sec = 0;
    // static double last_d = 0;
    double seconds_cal_d = get_time();
    double derta_d;
    double derta_d_temp = (ptr_d - last_d) / ((seconds_cal_d - init_time));
    if (LOCK_sec == 0)
    {
        for (int i = 0; i < 16; i++)
        {
            vec_derta_d_avoid_barrier.push_back(0);
        }
        LOCK_sec = 1;
    }
    vec_derta_d_avoid_barrier[15] = vec_derta_d_avoid_barrier[14];
    vec_derta_d_avoid_barrier[14] = vec_derta_d_avoid_barrier[13];
    vec_derta_d_avoid_barrier[13] = vec_derta_d_avoid_barrier[12];
    vec_derta_d_avoid_barrier[12] = vec_derta_d_avoid_barrier[11];
    vec_derta_d_avoid_barrier[11] = vec_derta_d_avoid_barrier[10];
    vec_derta_d_avoid_barrier[10] = vec_derta_d_avoid_barrier[9];
    vec_derta_d_avoid_barrier[9] = vec_derta_d_avoid_barrier[8];
    vec_derta_d_avoid_barrier[8] = vec_derta_d_avoid_barrier[7];
    vec_derta_d_avoid_barrier[7] = vec_derta_d_avoid_barrier[6];
    vec_derta_d_avoid_barrier[6] = vec_derta_d_avoid_barrier[5];
    vec_derta_d_avoid_barrier[5] = vec_derta_d_avoid_barrier[4];
    vec_derta_d_avoid_barrier[4] = vec_derta_d_avoid_barrier[3];
    vec_derta_d_avoid_barrier[3] = vec_derta_d_avoid_barrier[2];
    vec_derta_d_avoid_barrier[2] = vec_derta_d_avoid_barrier[1];
    vec_derta_d_avoid_barrier[1] = vec_derta_d_avoid_barrier[0];
    vec_derta_d_avoid_barrier[0] = derta_d_temp;
    if (cnst < vec_derta_d_avoid_barrier.size())
    {
        cnst++;
        derta_d = 0;
        // derta_d = derta_d_temp;
    }
    else
    {
        std::vector<double> vec_derta_d_copy;
        for (int i = 0; i < vec_derta_d_avoid_barrier.size(); i++)
        {
            vec_derta_d_copy.push_back(vec_derta_d_avoid_barrier[i]);
        }
        for (int i = 0; i < vec_derta_d_copy.size(); i++)
        {
            for (int j = 0; j < vec_derta_d_copy.size() - i; j++)
            {
                if (vec_derta_d_copy[j] > vec_derta_d_copy[j + 1])
                {
                    double temp = vec_derta_d_copy[j];
                    vec_derta_d_copy[j] = vec_derta_d_copy[j + 1];
                    vec_derta_d_copy[j + 1] = temp;
                }
            }
        }
        // 均值滤波
        double sum = 0;
        for (int i = 2; i < vec_derta_d_copy.size() - 2; i++)
        {
            sum += vec_derta_d_copy[i];
        }
        derta_d = sum / (vec_derta_d_copy.size() - 4);
    }
    // 限幅 0 to 0.87
    if (fabs(derta_d) > 0.87)
    {
        double sig = 0;
        if (derta_d >= 0)
            sig = 1;
        else
            sig = -1;
        derta_d = 0.87 * sig;
    }
    last_d = ptr_d;
    lateral_error_barrier = last_d;
    init_time = seconds_cal_d;
    // final path
    std::vector<Frenet_path> path_list;
    path_list.clear();
    std::vector<Frenet_path> path_list_no_crash;
    path_list_no_crash.clear();
    // double dis_car_to_inspection = sqrt(pow(car_position_posture.car_pos.x - ugv_stop_nodes[stop_num].inspection_point.x, 2) +
    //                                     pow(car_position_posture.car_pos.y - ugv_stop_nodes[stop_num].inspection_point.y, 2));
    // get path_list
    for (double x = min_road_width_; x <= max_road_width_; x += ((max_road_width_ - min_road_width_) / 20)) // road_width_step==0.1
    {
        for (double T = T_set; T < T_MAX; T += time_step) // time_step==0.5
        {
            double alpha_0 = ptr_d;
            double alpha_1 = derta_d;
            double alpha_2 = (3 * x - 3 * alpha_0 - 2 * T * alpha_1) / (T * T);
            double alpha_3 = (-alpha_1 - 2 * alpha_2 * T) / (3 * T * T);

            Frenet_path path;
            path.d.clear();
            path.s.clear();
            double d_element;
            for (double t = 0; t <= T; t += time_step)
            {
                int d_element_temp = (alpha_0 + alpha_1 * t + alpha_2 * t * t + alpha_3 * t * t * t) * 1000000;
                d_element = (double)(d_element_temp / 1000000.0);
                // if (0.4 * t > dis_car_to_inspection && dis_car_to_inspection <= 3)
                // {
                //     break; // debug
                // }
                // double speed = 0.001 * ((double)(given_vehicle_speed));
                path.d.push_back(d_element);
                path.s.push_back(sj + 0.4 * t);
            }
            // path.cost = 0.0001 * T + d_element * d_element;
            path.cost = d_element * d_element;
            path_list.push_back(path);
            // cout << "T: " << T << "  d*d: " << d_element * d_element << endl;
        }
    }
    // Frenet to world
    // calculate x y

    Spline2D Trajectory_avoid_barrier;
    Trajectory_avoid_barrier.spline2D(referenceline_avoid_barrier_x, referenceline_avoid_barrier_y);
    calc_global_paths(path_list, Trajectory_avoid_barrier);
    // cout << "path_list.size()" << path_list.size() << std::endl;

    // get path_list_no_crash
    vector<Frenet_path> path_list_no_crash_left, path_list_no_crash_right, path_list_no_crash_middle;
    int m, n, l, l_2;
    for (m = 0; m < path_list.size(); m++)
    {
        ///////////// limit the turning angle////////////////////////////////////////
        double angle_temp;
        angle_temp = atan2(path_list[m].y[1] - path_list[m].y[0], path_list[m].x[1] - path_list[m].x[0]);
        if (fabs(angle_temp - car_position_posture.yaw) > max_turning_angle)
            continue;
        angle_temp = atan2(path_list[m].y[2] - path_list[m].y[0], path_list[m].x[2] - path_list[m].x[0]);
        if (fabs(angle_temp - car_position_posture.yaw) > max_turning_angle)
            continue;
        /////////////////////////////////////////////////////////////////////////////
        int curvature_index;
        for (curvature_index = 0; curvature_index < path_list[m].curvature.size(); curvature_index++)
        {
            if (fabs(path_list[m].curvature[curvature_index]) > max_curvature)
                break;
        }
        if (curvature_index < path_list[m].curvature.size())
            continue;

        for (n = 0; n < path_list[m].d.size(); n++)
        {
            for (l = 0; l < cliped_obstacle->points.size(); l++)
            {
                float derta_x = cliped_obstacle->points[l].x - path_list[m].x[n];
                float derta_y = cliped_obstacle->points[l].y - path_list[m].y[n];
                float dis_barrier = sqrt(derta_x * derta_x + derta_y * derta_y);
                if (dis_barrier < collision_detection_radius_for_dynamic_barrier_avoid) // 0.8 barrier
                    break;
            }
            if (l < cliped_obstacle->points.size())
                break;

            for (l_2 = 0; l_2 < fixed_barrier->points.size(); l_2++)
            {
                float derta_x = fixed_barrier->points[l_2].x - path_list[m].x[n];
                float derta_y = fixed_barrier->points[l_2].y - path_list[m].y[n];
                float dis_barrier = sqrt(derta_x * derta_x + derta_y * derta_y);
                if (dis_barrier < collision_detection_radius_for_fixed_barrier_avoid)
                    break;
            }
            if (l_2 < fixed_barrier->points.size())
                break;
        }
        if (n < path_list[m].d.size())
            continue;
        path_list_no_crash.push_back(path_list[m]);
        if (path_list[m].d[path_list[m].d.size() - 1] > 0)
            path_list_no_crash_left.push_back(path_list[m]);
        else if (path_list[m].d[path_list[m].d.size() - 1] < 0)
            path_list_no_crash_right.push_back(path_list[m]);
    }
    // get min cost path
    double min_cost = std::numeric_limits<double>::max();
    int path_index;
    if (path_list_no_crash.size() > 0)
    {
        Frenet_path FinalPath;
        for (int i = 0; i < path_list_no_crash.size(); i++)
        {
            if (path_list_no_crash[i].cost <= min_cost)
            {
                min_cost = path_list_no_crash[i].cost;
                path_index = i;
            }
        }
        // Merging controlling
        // static double Drem = 0;
        // static int switchNum = 0;
        if (Drem * path_list_no_crash[path_index].d[path_list_no_crash[path_index].d.size() - 1] < 0)
        {
            switchNum++;
            if (switchNum <= 200)
            {
                double min_cost_temp = std::numeric_limits<double>::max();
                int indd;
                if ((Drem > 0) && (path_list_no_crash_left.size() > 0))
                {
                    for (int i = 0; i < path_list_no_crash_left.size(); i++)
                    {
                        if (path_list_no_crash_left[i].cost <= min_cost_temp)
                        {
                            min_cost_temp = path_list_no_crash_left[i].cost;
                            indd = i;
                        }
                    }
                    FinalPath = path_list_no_crash_left[indd];
                }
                else if ((Drem < 0) && (path_list_no_crash_right.size() > 0))
                {
                    for (int i = 0; i < path_list_no_crash_right.size(); i++)
                    {
                        if (path_list_no_crash_right[i].cost <= min_cost_temp)
                        {
                            min_cost_temp = path_list_no_crash_right[i].cost;
                            indd = i;
                        }
                    }
                    FinalPath = path_list_no_crash_right[indd];
                }
                else
                {
                    FinalPath = path_list_no_crash[path_index];
                }
            }
            else
            {
                FinalPath = path_list_no_crash[path_index];
                switchNum = 0;
            }
        }
        else
        {
            switchNum = 0;
            FinalPath = path_list_no_crash[path_index];
        }
        Drem = FinalPath.d[FinalPath.d.size() - 1];
        // stopping
        double destination = reference_line_avoid->trajectory_points.back().s;
        int length_line = in_path_line->points.size();
        double dis_error_x = in_path_line->points[length_line - 1].x - car_position_posture.car_pos.x;
        double dis_error_y = in_path_line->points[length_line - 1].y - car_position_posture.car_pos.y;
        double dis_error = sqrt(pow(dis_error_x, 2) + pow(dis_error_y, 2));
        double err_s = sj - destination;
        // if (!isArriveEndPoint(end_point))
        if (sj <= destination && fabs(err_s) >= 1)
        {
            for (int i = 0; i < FinalPath.x.size(); i++)
            {
                pcl::PointXYZI final_path_point;
                final_path_point.x = FinalPath.x[i];
                final_path_point.y = FinalPath.y[i];
                out_path_line->points.push_back(final_path_point);
            }
        }
        else
        {
            LOCK_reset_frenet = true;
            LOCK_global_path = 0;
        }
    }
}


// to spiral(not Astar or astar end) generate global path
void globalpath_generating(const pcl::PointCloud<PointType>::Ptr record_path, pcl::PointCloud<PointType>::Ptr global_path,
                           VEC_1D &referenceline_x, VEC_1D &referenceline_y)
{
    int path_length = record_path->points.size();
    if (path_length <= 1)
    {
        std::cerr << "\033[1;31m The astar result has less than two points. \033[0m" << std::endl;
        return;
    }

    std::cout << "[Record_path  Result]"
              << "Start: (" << record_path->points.front().x << ", " << record_path->points.front().y << ") "
              << "End: (" << record_path->points.back().x << ", " << record_path->points.back().y << ") " << std::endl;

    pcl::PointCloud<PointType>::Ptr init_nodes(new pcl::PointCloud<PointType>());
    pcl::PointCloud<PointType>::Ptr final_nodes(new pcl::PointCloud<PointType>());
    pcl::copyPointCloud(*record_path, *init_nodes);
    // int ind_turn = 0;
    // for (int i = 0; i < path_length; i++)
    // {
    //     if (i < path_length - 2 && i > 1)
    //     {
    //         double dy_back = init_nodes->points[i].y - init_nodes->points[i - 1].y;
    //         double dx_back = init_nodes->points[i].x - init_nodes->points[i - 1].x;
    //         double yaw_back = atan2(dy_back, dx_back);

    //         double dy_front = init_nodes->points[i + 1].y - init_nodes->points[i].y;
    //         double dx_front = init_nodes->points[i + 1].x - init_nodes->points[i].x;
    //         double yaw_front = atan2(dy_front, dx_front);
    //         if (fabs(yaw_front - yaw_back) > (curve_angle * M_PI / 180))
    //         {
    //             PointType point_front;
    //             point_front.x = (init_nodes->points[i].x + init_nodes->points[i - 1].x) / 2.0;
    //             point_front.y = (init_nodes->points[i].y + init_nodes->points[i - 1].y) / 2.0;
    //             PointType point_back;
    //             point_back.x = (init_nodes->points[i].x + init_nodes->points[i + 1].x) / 2.0;
    //             point_back.y = (init_nodes->points[i].y + init_nodes->points[i + 1].y) / 2.0;
    //             PointType front_point_back;
    //             front_point_back.x = (point_front.x + point_back.x) / 2.0;
    //             front_point_back.y = (point_front.y + point_back.y) / 2.0;

    //             PointType center_point_front;
    //             center_point_front.x = (init_nodes->points[i - 1].x + point_front.x) / 2.0;
    //             center_point_front.y = (init_nodes->points[i - 1].y + point_front.y) / 2.0;
    //             PointType center_point_mid_front;
    //             center_point_mid_front.x = (front_point_back.x + point_front.x) / 2.0;
    //             center_point_mid_front.y = (front_point_back.y + point_front.y) / 2.0;
    //             PointType center_point_mid_back;
    //             center_point_mid_back.x = (front_point_back.x + point_back.x) / 2.0;
    //             center_point_mid_back.y = (front_point_back.y + point_back.y) / 2.0;
    //             PointType center_point_back;
    //             center_point_back.x = (init_nodes->points[i + 1].x + point_back.x) / 2.0;
    //             center_point_back.y = (init_nodes->points[i + 1].y + point_back.y) / 2.0;

    //             double dy_front_front = init_nodes->points[i + 1].y - init_nodes->points[i + 2].y;
    //             double dx_front_front = init_nodes->points[i + 2].x - init_nodes->points[i + 1].x;
    //             double yaw_front_front = atan2(-dy_front_front, dx_front_front);
    //             if (ind_turn == 1)
    //             {
    //                 if (fabs(yaw_front - yaw_front_front) > (curve_angle * M_PI / 180))
    //                 {
    //                     final_nodes->points.push_back(center_point_mid_back);
    //                 }
    //                 else
    //                 {
    //                     final_nodes->points.push_back(center_point_mid_back);
    //                     final_nodes->points.push_back(center_point_back);
    //                 }
    //             }
    //             else
    //             {
    //                 if (fabs(yaw_front - yaw_front_front) > (30 * M_PI / 180))
    //                 {
    //                     final_nodes->points.push_back(center_point_front);
    //                     final_nodes->points.push_back(center_point_mid_front);
    //                     final_nodes->points.push_back(center_point_mid_back);
    //                 }
    //                 else
    //                 {
    //                     final_nodes->points.push_back(center_point_front);
    //                     final_nodes->points.push_back(center_point_mid_front);
    //                     final_nodes->points.push_back(center_point_mid_back);
    //                     final_nodes->points.push_back(center_point_back);
    //                 }
    //             }
    //             ind_turn = 1;
    //         }
    //         else
    //         {
    //             ind_turn = 0;
    //             final_nodes->points.push_back(init_nodes->points[i]);
    //         }
    //     }
    //     else
    //     {
    //         final_nodes->points.push_back(init_nodes->points[i]);
    //     }
    // }
    //ind_turn = 0;

    // global_path->points.clear();
    global_path->points.push_back(init_nodes->points.front());

    // path_length = final_nodes->points.size();
    // for (int j = 0; j < path_length; j++)
    // {
    //     double plot_x = final_nodes->points[j].x;
    //     double plot_y = final_nodes->points[j].y;
    //     referenceline_x.push_back(plot_x);
    //     referenceline_y.push_back(plot_y);
    // }

    //path_length = final_nodes->points.size();
    for (int j = 0; j < path_length; j++)
    {
        double plot_x = init_nodes->points[j].x;
        double plot_y = init_nodes->points[j].y;
        referenceline_x.push_back(plot_x);
        referenceline_y.push_back(plot_y);
    }
}

void generate_reference_line(Spline2D &Trajectory, std::shared_ptr<ReferenceLine> reference_line, pcl::PointCloud<PointType>::Ptr global_path)
{
    reference_line->trajectory_points.clear();

    for (double i = 0.05; i <= Trajectory.s.back(); i += 0.05)
    {
        POINT_2D point = Trajectory.calc_postion(i);
        PointType pt;
        pt.x = point[0];
        pt.y = point[1];
        ReferencePoint plot;
        plot.x = point[0];
        plot.y = point[1];
        plot.s = i;
        plot.theta = Trajectory.calc_yaw(i);
        plot.curvature = Trajectory.calc_curvature(i);

        reference_line->trajectory_points.emplace_back(plot);

        if (isnan(pt.x) || isnan(pt.y))
        {
            std::cerr << "\033[1;31m The Spline path exist nan point. \033[0m" << std::endl;
        }
        global_path->points.push_back(pt);

    }

    std::cout << "[Spline Result]"
              << " Start: (" << global_path->points.front().x << ", " << global_path->points.front().y << ") "
              << " End: (" << global_path->points.back().x << ", " << global_path->points.back().y << ") " << std::endl;

}

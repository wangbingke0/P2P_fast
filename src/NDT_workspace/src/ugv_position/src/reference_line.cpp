#include <cmath>
#include "ugv_position/Reference_line.h"

//某点与(x,y)之间距离的平方
double ReferenceLine::PointDistanceSquare(const ReferencePoint &point, const double x, const double y)
{
    const double dx = point.x - x;
    const double dy = point.y - y;
    return dx * dx + dy * dy;
}

//寻找参考线上离车最近的点
ReferencePoint ReferenceLine::QueryNearestPointByPosition(const double x, const double y)
{
    double d_min = PointDistanceSquare(trajectory_points.front(), x, y);
    size_t index_min = 0;

    for (size_t i = 1; i < trajectory_points.size(); ++i)
    {
        double d_temp = PointDistanceSquare(trajectory_points[i], x, y);
        if (d_temp < d_min)
        {
            d_min = d_temp;
            index_min = i;
        }
    }
    if (index_min + 1 >= trajectory_points.size())
    {
        return trajectory_points.back();
    }
    return trajectory_points[index_min + 1];
}

void ReferenceLine::QueryNearestPointByPosition(const double x, const double y, int &index_min)
{
    double d_min = PointDistanceSquare(trajectory_points.front(), x, y);
    // size_t index_min = 0;

    for (size_t i = 1; i < trajectory_points.size(); ++i)
    {
        double d_temp = PointDistanceSquare(trajectory_points[i], x, y);
        if (d_temp < d_min)
        {
            d_min = d_temp;
            index_min = i;
        }
    }
    if (index_min + 1 >= trajectory_points.size())
    {
        index_min = trajectory_points.size() - 1;
    }
    return ;
}

ReferencePoint ReferenceLine::QueryFrontPointByPosition(const double x, const double y)
{
    double d_min = PointDistanceSquare(trajectory_points.front(), x, y);
    size_t index_min = 0;

    for (size_t i = 1; i < trajectory_points.size(); ++i)
    {
        double d_temp = PointDistanceSquare(trajectory_points[i], x, y);
        if (d_temp < d_min)
        {
            d_min = d_temp;
            index_min = i;
        }
    }
    index_min += 20;
    if (index_min + 1 >= trajectory_points.size())
    {
        return trajectory_points.back();
    }
    return trajectory_points[index_min + 1];
}

//坐标系转换
void ReferenceLine::cartesian_to_frenet(const ReferencePoint &point, const double x, const double y, double &ptr_s, double &ptr_d)
{
    double rx = point.x, ry = point.y, rtheta = point.theta, rs = point.s;    
    const double dx = x - rx;
    const double dy = y - ry;
    const double cos_theta_r = std::cos(rtheta);
    const double sin_theta_r = std::sin(rtheta);
    const double cross_rd_nd = cos_theta_r * dy - sin_theta_r * dx;
    ptr_d = std::copysign(std::sqrt(dx * dx + dy * dy), cross_rd_nd);  //计算d的距离并判断正负
    ptr_s = rs;
}
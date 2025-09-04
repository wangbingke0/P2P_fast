#ifndef __BEZIER__H
#define __BEZIER__H

#include "laneline.h"
#include <Eigen/Dense>
using namespace Eigen;
using namespace std;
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

void lineEquation(pcl::PointXYZI p1, pcl::PointXYZI p2, double& A, double& B, double& C) {
    A = p2.y - p1.y;
    B = p1.x - p2.x;
    C = p2.x * p1.y - p1.x * p2.y;
}

void findIntersection(double A1, double B1, double C1,
                      double A2, double B2, double C2,
                      pcl::PointXYZI &p) {
    Matrix2d A;
    Vector2d B;

    A << A1, B1,
         A2, B2;

    B << -C1,
         -C2;

    Vector2d X = A.inverse() * B;
    p.x = X(0);
    p.y = X(1);
}

pcl::PointXYZI get_min(pcl::PointXYZI p1,pcl::PointXYZI p2,pcl::PointXYZI c)
{
    double d1 = sqrt((p1.x-c.x)*(p1.x-c.x)+(p1.y-c.y)*(p1.y-c.y));
    double d2 = sqrt((p2.x-c.x)*(p2.x-c.x)+(p2.y-c.y)*(p2.y-c.y));
    if(d1<=d2)
    {
        return p1;
    }else{
        return p2;
    }
    
}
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
    p_t_pcl.intensity=0;

    return p_t_pcl;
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
pcl::PointCloud<pcl::PointXYZI>::Ptr get_bezier_node(pcl::PointCloud<pcl::PointXYZI>::Ptr Ps1,pcl::PointCloud<pcl::PointXYZI>::Ptr Ps2)
{
    pcl::PointCloud<pcl::PointXYZI>::Ptr output(new pcl::PointCloud<pcl::PointXYZI>);
    if(Ps1->size()==0||Ps2->size()==0) 
    {
        cout<<"无数据！！！"<<endl;
        return output;
    }
    pcl::PointXYZI forward_node1 = Ps1->points[0];
    pcl::PointXYZI back_node1 = Ps1->points[Ps1->size()-1];
    pcl::PointXYZI forward_node2 = Ps2->points[0];
    pcl::PointXYZI back_node2 = Ps2->points[Ps2->size()-1];
    pcl::PointXYZI intersection;
    double A1,B1,C1,A2,B2,C2;
    lineEquation(forward_node1, back_node1, A1, B1, C1);
    lineEquation(forward_node2, back_node2, A2, B2, C2);
    findIntersection(A1,B1,C1,A2,B2,C2,intersection);
    pcl::PointXYZI node1;
    pcl::PointXYZI node2;
    node1 = get_min(forward_node1,back_node1,intersection);
    node2 = get_min(forward_node2,back_node2,intersection);

    pcl::PointCloud<pcl::PointXYZI>::Ptr temp(new pcl::PointCloud<pcl::PointXYZI>);
    temp->points.push_back(node1);
    temp->points.push_back(intersection);
    temp->points.push_back(node2);
    output = get_bezier_line(temp,100);
    return output;
}

#endif
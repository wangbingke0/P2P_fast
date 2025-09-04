#include<lane_line/laneline.h>
#include<lane_line/bezier.h>

// pcl::PointCloud<pcl::PointXYZI>::Ptr laneline_show(new pcl::PointCloud<pcl::PointXYZI>);

Laneline_pub::Laneline_pub(ros::NodeHandle &nh ,int argc)
{
    car_info_sub = nh.subscribe<planning_msgs::car_info>("/car_pos", 10, &Laneline_pub::callBack_Pos, this);
    laneline_pub = nh.advertise<sensor_msgs::PointCloud2>("lane_line",10);
    std::string ugv_path = ros::package::getPath("ugv_position");
    std::string yaml_path1 =ugv_path+"/config.yaml";
    YAML::Node config_path = YAML::LoadFile(yaml_path1);
    FILE_NAME = ugv_path+"/txt_file/"+config_path["LANELINE_PATH_"].as<std::string>();

    // Argc = argc; 
    // cout<<"记录车道线信息！！"<<endl;
    // if(Argc!=1)
    // {
    //     startThread(FILE_NAME); 
    // }else{
        read_linePoint(FILE_NAME);
    // }
    ros::spin();
}

Laneline_pub::~Laneline_pub()
{
    if (file_.is_open())
    {
        file_.close();
    }
}
void Laneline_pub::callBack_Pos(const planning_msgs::car_info::ConstPtr &car_pose)
{
    car_pos.x = car_pose->x;
    car_pos.y = car_pose->y;
    // cout<<"x,y "<<car_pose->x<<" "<<car_pose->y<<std::endl;
    // if(Argc == 1)
    // {  
        cout<<"发布车道线信息！！"<<endl;
        int id1, id2;
        bool id2show;
        find_nearestlaneline(id1,id2,id2show);
        pcl::PointCloud<pcl::PointXYZI>::Ptr laneline_show(new pcl::PointCloud<pcl::PointXYZI>);
        
        add_laneline(id1,id2,id2show,laneline_show);  
        cout<< "laneline_show is "<<laneline_show->size()<<endl;
        pub_cloud(laneline_show, laneline_pub);   
    // }

}

////////////////////记录///////////////////////////////////
void Laneline_pub::startThread(std::string FILE_NAME)
{
    thread t(&Laneline_pub::threadRecord_linePoint,this ,FILE_NAME);
    t.detach();
}

void Laneline_pub::threadRecord_linePoint(string file)
{
    file_.open(file,ios::in|ios::out);
    while (ros::ok())
    {
        cout<<"输入车道线点："<<endl;
        bool flag = false;
        int num;
        for (size_t i = 0; i < 4; i++)
        {
            cin>>num;
            if(num>4)
            {
                flag = true;
                cout<<"退出记录车道线信息"<<endl;
                break;
            }
            roadPoint[num-1][0] = car_pos.x;
            roadPoint[num-1][1] = car_pos.y;
            cout<<"第"<<num<<"个点输入成功！！！"<<endl;
        }
        record_linePoint(file);
        if(flag) break;
    }
}


void Laneline_pub::record_linePoint(string fileName)
{

    file_<<roadPoint[0][0]<<" "<<roadPoint[0][1]<<" "<<roadPoint[1][0]<<" "<<roadPoint[1][1]<<" "<<
           roadPoint[2][0]<<" "<<roadPoint[2][1]<<" "<<roadPoint[3][0]<<" "<<roadPoint[3][1]<<endl;
}

/////////////////////////记录//////////////////////////////


void Laneline_pub::read_linePoint(string fileName)
{
    
    string line;
    file_.open(fileName,ios::in|ios::out);
    while (getline(file_, line))
    {
        pcl::PointXYZI points1;
        pcl::PointXYZI points2;
        pcl::PointXYZI points3;
        pcl::PointXYZI points4;
        std::istringstream iss(line);
        if (!(iss >> points1.x >> points1.y >> points2.x >> points2.y >> points3.x >> points3.y >> points4.x >> points4.y))
        {
            std::cout << "Error reading line: " << line << std::endl;
            continue;
        }
        pcl::PointCloud<pcl::PointXYZI>::Ptr laneline_single(new pcl::PointCloud<pcl::PointXYZI>);
        laneline_single->points.push_back(points1);
        laneline_single->points.push_back(points2);
        laneline_single->points.push_back(points3);
        laneline_single->points.push_back(points4);
        laneline_total.push_back(laneline_single);
    }
    cout << "Successfully read linePoint!" << endl;
    cout << "the number of laneline is "<<laneline_total.size()<<endl;
}

void Laneline_pub::add_laneline(int id1,int id2,bool id2show,pcl::PointCloud<pcl::PointXYZI>::Ptr laneline_show)
{
    cout<<"add_laneline begin!!!"<<endl;
    pcl::PointCloud<pcl::PointXYZI>::Ptr laneline_nearest(new pcl::PointCloud<pcl::PointXYZI>);
    pcl::PointCloud<pcl::PointXYZI>::Ptr l_nearestR1(new pcl::PointCloud<pcl::PointXYZI>);
    pcl::PointCloud<pcl::PointXYZI>::Ptr l_nearestR2(new pcl::PointCloud<pcl::PointXYZI>);
    pcl::PointCloud<pcl::PointXYZI>::Ptr l_nearestC(new pcl::PointCloud<pcl::PointXYZI>);
    pcl::PointCloud<pcl::PointXYZI>::Ptr l_nearestL1(new pcl::PointCloud<pcl::PointXYZI>);
    pcl::PointCloud<pcl::PointXYZI>::Ptr l_nearestL2(new pcl::PointCloud<pcl::PointXYZI>);

    pcl::PointXYZI points1 = laneline_total[id1]->points[0];
    pcl::PointXYZI points2 = laneline_total[id1]->points[1];
    pcl::PointXYZI points3 = laneline_total[id1]->points[2];
    pcl::PointXYZI points4 = laneline_total[id1]->points[3];
    pcl::PointXYZI points_c1;
    pcl::PointXYZI points_c2;
    pcl::PointXYZI points_l1;
    pcl::PointXYZI points_l2;
    pcl::PointXYZI points_r1;
    pcl::PointXYZI points_r2;
    points_c1.x = (points1.x+points4.x)/2;
    points_c1.y = (points1.y+points4.y)/2;
    points_c2.x = (points2.x+points3.x)/2;
    points_c2.y = (points2.y+points3.y)/2;
    points_l1.x = (points_c1.x+points4.x)/2;
    points_l1.y = (points_c1.y+points4.y)/2;
    points_l2.x = (points_c2.x+points3.x)/2;
    points_l2.y = (points_c2.y+points3.y)/2;
    points_r1.x = (points1.x+points_c1.x)/2;
    points_r1.y = (points1.y+points_c1.y)/2;
    points_r2.x = (points2.x+points_c2.x)/2;
    points_r2.y = (points2.y+points_c2.y)/2;

    float dx1 = points2.x-points1.x;
    float dy1 = points2.y-points1.y;
    float theta1 = atan2(dy1,dx1);
    float d1 = sqrt(dx1*dx1+dy1*dy1);

    float dx2 = points3.x-points4.x;
    float dy2 = points3.y-points4.y;
    float theta2 = atan2(dy2,dx2);
    float d2 = sqrt(dx2*dx2+dy2*dy2);

    float dx3 = points_c2.x-points_c1.x;
    float dy3 = points_c2.y-points_c1.y;
    float theta3 = atan2(dy3,dx3);
    float d3 = sqrt(dx3*dx3+dy3*dy3);

    float dx4 = points_l2.x-points_l1.x;
    float dy4 = points_l2.y-points_l1.y;
    float theta4 = atan2(dy4,dx4);
    float d4 = sqrt(dx4*dx4+dy4*dy4);

    float dx5 = points_r2.x-points_r1.x;
    float dy5 = points_r2.y-points_r1.y;
    float theta5 = atan2(dy5,dx5);
    float d5 = sqrt(dx5*dx5+dy5*dy5);

    for(float j = 0; j<d1 ; j +=0.1)
    {
        pcl::PointXYZI points;
        points.x = points1.x+j*cos(theta1);
        points.y = points1.y+j*sin(theta1);
        // points.intensity = 0.1;
        l_nearestR1->points.push_back(points);
    }
    for(float j = 0; j<d2 ; j +=0.1)
    {
        pcl::PointXYZI points;
        points.x = points4.x+j*cos(theta2);
        points.y = points4.y+j*sin(theta2);
        // points.intensity = 0.1;
        l_nearestL1->points.push_back(points);
    }
    for(float j = 0; j< d3 ; j +=0.2)
    {
        pcl::PointXYZI points;
        points.x = points_c1.x+j*cos(theta3);
        points.y = points_c1.y+j*sin(theta3);
        l_nearestC->points.push_back(points);
    }
    for(float j = 0; j< d4 ; j +=0.5)
    {
        pcl::PointXYZI points;
        points.x = points_l1.x+j*cos(theta4);
        points.y = points_l1.y+j*sin(theta4);
        l_nearestL2->points.push_back(points);
    }
    for(float j = 0; j< d4 ; j +=0.5)
    {
        pcl::PointXYZI points;
        points.x = points_r1.x+j*cos(theta5);
        points.y = points_r1.y+j*sin(theta5);
        l_nearestR2->points.push_back(points);
    }
    l_nearestR2->points.push_back(points_r2);
    l_nearestL2->points.push_back(points_l2);
    l_nearestR1->points.push_back(points2);
    l_nearestL1->points.push_back(points3);
    l_nearestC->points.push_back(points_c2);

    *laneline_show = *l_nearestL1+*l_nearestL2+*l_nearestC+*l_nearestR1+*l_nearestR2;
    if(id2show)
    {
        pcl::PointCloud<pcl::PointXYZI>::Ptr l_SecondnearestR1(new pcl::PointCloud<pcl::PointXYZI>);
        pcl::PointCloud<pcl::PointXYZI>::Ptr l_SecondnearestR2(new pcl::PointCloud<pcl::PointXYZI>);
        pcl::PointCloud<pcl::PointXYZI>::Ptr l_SecondnearestC(new pcl::PointCloud<pcl::PointXYZI>);
        pcl::PointCloud<pcl::PointXYZI>::Ptr l_SecondnearestL1(new pcl::PointCloud<pcl::PointXYZI>);
        pcl::PointCloud<pcl::PointXYZI>::Ptr l_SecondnearestL2(new pcl::PointCloud<pcl::PointXYZI>);
        pcl::PointCloud<pcl::PointXYZI>::Ptr laneline_Secondnearest(new pcl::PointCloud<pcl::PointXYZI>);
        points1 = laneline_total[id2]->points[0];
        points2 = laneline_total[id2]->points[1];
        points3 = laneline_total[id2]->points[2];
        points4 = laneline_total[id2]->points[3];

        points_c1.x = (points1.x+points4.x)/2;
        points_c1.y = (points1.y+points4.y)/2;
        points_c2.x = (points2.x+points3.x)/2;
        points_c2.y = (points2.y+points3.y)/2;
        points_l1.x = (points_c1.x+points4.x)/2;
        points_l1.y = (points_c1.y+points4.y)/2;
        points_l2.x = (points_c2.x+points3.x)/2;
        points_l2.y = (points_c2.y+points3.y)/2;
        points_r1.x = (points1.x+points_c1.x)/2;
        points_r1.y = (points1.y+points_c1.y)/2;
        points_r2.x = (points2.x+points_c2.x)/2;
        points_r2.y = (points2.y+points_c2.y)/2;

        float dx1 = points2.x-points1.x;
        float dy1 = points2.y-points1.y;
        float theta1 = atan2(dy1,dx1);
        float d1 = sqrt(dx1*dx1+dy1*dy1);

        float dx2 = points3.x-points4.x;
        float dy2 = points3.y-points4.y;
        float theta2 = atan2(dy2,dx2);
        float d2 = sqrt(dx2*dx2+dy2*dy2);

        float dx3 = points_c2.x-points_c1.x;
        float dy3 = points_c2.y-points_c1.y;
        float theta3 = atan2(dy3,dx3);
        float d3 = sqrt(dx3*dx3+dy3*dy3);

        float dx4 = points_l2.x-points_l1.x;
        float dy4 = points_l2.y-points_l1.y;
        float theta4 = atan2(dy4,dx4);
        float d4 = sqrt(dx4*dx4+dy4*dy4);

        float dx5 = points_r2.x-points_r1.x;
        float dy5 = points_r2.y-points_r1.y;
        float theta5 = atan2(dy5,dx5);
        float d5 = sqrt(dx5*dx5+dy5*dy5);  
        // cout<< "laneline_nearest is "<<laneline_nearest->size()<<endl;

        for(float j = 0; j<d1 ; j +=0.1)
        {
            pcl::PointXYZI points;
            points.x = points1.x+j*cos(theta1);
            points.y = points1.y+j*sin(theta1);
            l_SecondnearestR1->points.push_back(points);
        }
        for(float j = 0; j<d2 ; j +=0.1)
        {
            pcl::PointXYZI points;
            points.x = points4.x+j*cos(theta2);
            points.y = points4.y+j*sin(theta2);
            l_SecondnearestL1->points.push_back(points);
        }
        for(float j = 0; j< d3 ; j +=0.2)
        {
            pcl::PointXYZI points;
            points.x = points_c1.x+j*cos(theta3);
            points.y = points_c1.y+j*sin(theta3);
            l_SecondnearestC->points.push_back(points);
        }
        for(float j = 0; j< d4 ; j +=0.5)
        {
            pcl::PointXYZI points;
            points.x = points_l1.x+j*cos(theta4);
            points.y = points_l1.y+j*sin(theta4);
            l_SecondnearestL2->points.push_back(points);
        }
        for(float j = 0; j< d5 ; j +=0.5)
        {
            pcl::PointXYZI points;
            points.x = points_r1.x+j*cos(theta5);
            points.y = points_r1.y+j*sin(theta5);
            l_SecondnearestR2->points.push_back(points);
        }
            l_SecondnearestR2->points.push_back(points_r2);
            l_SecondnearestL2->points.push_back(points_l2);
            l_SecondnearestR1->points.push_back(points2);
            l_SecondnearestL1->points.push_back(points3);
            l_SecondnearestC->points.push_back(points_c2);
            pcl::PointCloud<pcl::PointXYZI>::Ptr curve_R1(new pcl::PointCloud<pcl::PointXYZI>);
            pcl::PointCloud<pcl::PointXYZI>::Ptr curve_L1(new pcl::PointCloud<pcl::PointXYZI>);
            pcl::PointCloud<pcl::PointXYZI>::Ptr curve_C(new pcl::PointCloud<pcl::PointXYZI>);
            pcl::PointCloud<pcl::PointXYZI>::Ptr curve_R2(new pcl::PointCloud<pcl::PointXYZI>);
            pcl::PointCloud<pcl::PointXYZI>::Ptr curve_L2(new pcl::PointCloud<pcl::PointXYZI>);
            curve_R1 = get_bezier_node(l_nearestR1,l_SecondnearestR1);
            curve_L1 = get_bezier_node(l_nearestL1,l_SecondnearestL1);
            curve_C = get_bezier_node(l_nearestC,l_SecondnearestC);
            curve_R2 = get_bezier_node(l_nearestR2,l_SecondnearestR2);
            curve_L2 = get_bezier_node(l_nearestL2,l_SecondnearestL2);
            *laneline_show += *l_SecondnearestR2+*l_SecondnearestL2+*l_SecondnearestR1+*l_SecondnearestL1+*l_SecondnearestC;
            *laneline_show += *curve_R1+*curve_L1+*curve_C+*curve_R2+*curve_L2;
        }
    
}
void Laneline_pub::find_nearestlaneline(int &id1,int &id2,bool &id2show)
{
    id2show = false;
    cout<<"find nearestlaneline!!!"<<endl;
    float minD = 999;
    for (size_t i = 0; i < laneline_total.size(); i++)
    {
        for (size_t j = 0; j < laneline_total[i]->size(); j++)
        {
            pcl::PointXYZI points = laneline_total[i]->points[j];
            float distance = sqrt(pow(laneline_total[i]->points[j].x-car_pos.x,2)+pow(laneline_total[i]->points[j].y-car_pos.y,2));
            if(distance<=minD)
            {
                id1 = i;
                minD = distance;
            }
        }
    }
    cout<<"nearestlaneline id is "<<id1<<endl;
    minD = 999;
    for (size_t i = 0; i < laneline_total.size(); i++)
    {
        if(i==id1) continue;
        for (size_t j = 0; j < laneline_total[i]->size(); j++)
        {
            pcl::PointXYZI points = laneline_total[i]->points[j];
            float distance = sqrt(pow(laneline_total[i]->points[j].x-car_pos.x,2)+pow(laneline_total[i]->points[j].y-car_pos.y,2));
            if(distance<=minD)
            {
                id2 = i;
                minD = distance;
            }
        }
    }
    cout<<"second nearestlaneline id is "<<id2<<endl;
    if(minD<10)
    {
        id2show = true;
        cout<<"id2show"<<endl;

    }
}

void Laneline_pub::pub_cloud(pcl::PointCloud<pcl::PointXYZI>::Ptr in_cloud, ros::Publisher Publisher)
{
    sensor_msgs::PointCloud2 ros_msgs;
    pcl::toROSMsg(*in_cloud, ros_msgs);
    // ros_msgs.header =point_cloud_header_ ;
    ros_msgs.header.frame_id = "velodyne";
    Publisher.publish(ros_msgs);
}


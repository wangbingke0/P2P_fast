#include<lane_line/laneline.h>

int main(int argc, char *argv[])
{
    ros::init(argc,argv,"laneline");
    ros::NodeHandle nh;
    Laneline_pub laneline_pub(nh,argc);
    return 0;
}

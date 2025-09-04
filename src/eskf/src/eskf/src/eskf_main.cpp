#include "eskf/eskf.h"
int main(int argc, char *argv[])
{
    ros::init(argc,argv,"eskf");
    ros::NodeHandle nh;
    ImuNDTLocalization imuNDTLocalization(nh);
    ros::spin();
    return 0;
}

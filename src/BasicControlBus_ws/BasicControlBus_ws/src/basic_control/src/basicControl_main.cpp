/*
 * @Author: error: error: git config user.name & please set dead value or install git && error: git config user.email & please set dead value or install git & please set dead value or install git
 * @Date: 2024-08-14 11:42:31
 * @LastEditors: error: error: git config user.name & please set dead value or install git && error: git config user.email & please set dead value or install git & please set dead value or install git
 * @LastEditTime: 2024-08-16 10:20:45
 * @FilePath: /src/BasicControlBus_ws/src/basic_control/src/basicControl_main.cpp
 * @Description: 
 * 
 * Copyright (c) 2024 by ${git_name_email}, All Rights Reserved. 
 */
#include "basic_control/basic_control.h"
#include <ros/package.h>
int main(int argc, char *argv[])
{
    setlocale(LC_ALL,"");
    ros::init(argc,argv,"basicControl");
    ros::NodeHandle nh;

    std::string yaml_path = ros::package::getPath("basic_control");
    yaml_path=yaml_path+"/yaml_config.yaml";
    init_parameter(yaml_path); //从yaml得到参数
    int can0_fd = init_can0();
    ////////////////////////////////////////can读//////////////////////////////
    //读取整车控制信息
    thread can0read_thread1(can0_get_status, can0_fd);
    can0read_thread1.detach();
    /////////////////////////////////////////can写////////////////////////////
    thread can0writeUC1_thread(can0_writeUC1_status, can0_fd); // 此句执行完线程即开始执行
    can0writeUC1_thread.detach();//
    pureNode pure_node(nh);
    // while(ros::ok())
    // {

    // }
    
    
    return 0;
}

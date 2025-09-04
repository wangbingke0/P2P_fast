1.编译
	在P2P_fast目录下
  	catkin_make
2.运行
	在P2P_fast目录下
	source devel/setup.bash 
	roslaunch ugv_position ugv_position.launch(运行NDT定位以及frenet)
	rosrun basic_control basicControl (运行线控底盘)
	如需录制路径：
	rosrun record_path record_path1

3.注意：
	在运行程序前，先修改config.yaml中POS_PATH_和TRAJECTORY_PATH_的路径。
	将pos.txt中的坐标修改为当前车在地图中的坐标

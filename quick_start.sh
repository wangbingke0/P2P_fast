# gnome-terminal --tab -- bash -c "cd /home/nvidia/zqc/catkin_lidar;\
# source devel/setup.bash;\
# roslaunch lslidar_driver lslidar_double.launch; \
# exec bash"
sleep 1
gnome-terminal --tab -- bash -c "cd /home/nvidia/RS_SDK;\
source devel/setup.bash;\
roslaunch rslidar_sdk start.launch;"
echo "start.launch successfully started"
sleep 2
gnome-terminal --tab -- bash -c "cd /home/nvidia/P2P_fast_try/P2P_fast;\
source devel/setup.bash;\
roslaunch ugv_position ugv_position.launch;exec bash"
echo "NDT successfully started"
sleep 2
gnome-terminal --tab -- bash -c "cd /home/nvidia/P2P_fast_try/P2P_fast;\
source devel/setup.bash;\
roslaunch object_pointcloud obj_pointCloud.launch;exec bash"
echo "ZED_carme successfully started"
sleep 3
gnome-terminal --tab -- bash -c "cd /home/nvidia/P2P_fast_try/P2P_fast;\
source devel/setup.bash;\
roslaunch object_tracking test.launch;exec bash"
echo "lidar_dec successfully started"
sleep 3
gnome-terminal --tab -- bash -c "cd /home/nvidia/P2P_fast_try/P2P_fast;\
source devel/setup.bash;\
rosrun a_star a_star ;exec bash"
echo "a_star successfully started"
sleep 3
gnome-terminal --tab -- bash -c "cd /home/nvidia/P2P_fast_try/P2P_fast;\
source devel/setup.bash;\
rosrun play_path play_path1 ;exec bash"
echo "planning successfully started"
# sleep 3
# gnome-terminal --tab -- bash -c "cd /home/nvidia/P2P_fast_try/P2P_fast;\
# source devel/setup.bash;\
# roslaunch hybrid_a_star run_hybrid_a_star.launch  ;exec bash"
# echo "planning successfully started"
sleep 3
gnome-terminal --tab -- bash -c "cd /home/nvidia/P2P_fast_try/P2P_fast;\
source devel/setup.bash;\
rosrun basic_control basicControl ;exec bash"
echo "basic successfully started"

# rosrun lattice latticePlanner ;exec bash"

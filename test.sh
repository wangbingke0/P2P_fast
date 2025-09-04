#!/bin/bash

sleep 1
gnome-terminal --tab -- bash -c "cd /home/nvidia/P2P;\
source devel/setup.bash;\
rosrun ugv_position ugv_position;"
echo "ugv_position successfully started"
sleep 1
gnome-terminal --tab -- bash -c "cd cd /home/nvidia/P2P;\
source devel/setup.bash;\
roslaunch a_star astar.launch;"
echo "astar.launch successfully started"
sleep 1
gnome-terminal --tab -- bash -c "cd cd /home/nvidia/P2P;\
source devel/setup.bash;\
rosrun basic_control basicControl;"
echo "basicControl successfully started"


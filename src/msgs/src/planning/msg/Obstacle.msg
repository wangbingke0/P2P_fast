int32 number 
float64 max_x 
float64 min_x
float64 max_y
float64 min_y

float64 max_s
float64 max_l
float64 min_s
float64 min_l

float64 max_length ##障碍物轴线长
float64 x ##障碍物质心
float64 y ##障碍物质心
float64 s ##障碍物质心s
float64 l ##障碍物质心l

float64 s_vel
float64 l_vel
float64 x_vel
float64 y_vel

float64 absolute_s
float64 absolute_s_min
float64 absolute_s_max

int32 index_s_min
int32 index_s_max

float64 speed_plan_t_in
float64 speed_plan_t_out
float64 speed_plan_s_in
float64 speed_plan_s_out

bool is_left_avoid ##判断避让方向
bool is_consider ##判断障碍物是否考虑
bool is_dynamic_obs ##是否动态障碍物

bool isLidarObs ##是否是雷达检测的障碍物

bool isMapObs

point[4] bounding_boxs
point[4] bounding_boxs_SL

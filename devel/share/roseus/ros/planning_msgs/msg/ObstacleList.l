;; Auto-generated. Do not edit!


(when (boundp 'planning_msgs::ObstacleList)
  (if (not (find-package "PLANNING_MSGS"))
    (make-package "PLANNING_MSGS"))
  (shadow 'ObstacleList (find-package "PLANNING_MSGS")))
(unless (find-package "PLANNING_MSGS::OBSTACLELIST")
  (make-package "PLANNING_MSGS::OBSTACLELIST"))

(in-package "ROS")
;;//! \htmlinclude ObstacleList.msg.html
(if (not (find-package "STD_MSGS"))
  (ros::roseus-add-msgs "std_msgs"))


(defclass planning_msgs::ObstacleList
  :super ros::object
  :slots (_header _goal_point _obstacles ))

(defmethod planning_msgs::ObstacleList
  (:init
   (&key
    ((:header __header) (instance std_msgs::Header :init))
    ((:goal_point __goal_point) (instance planning_msgs::point :init))
    ((:obstacles __obstacles) ())
    )
   (send-super :init)
   (setq _header __header)
   (setq _goal_point __goal_point)
   (setq _obstacles __obstacles)
   self)
  (:header
   (&rest __header)
   (if (keywordp (car __header))
       (send* _header __header)
     (progn
       (if __header (setq _header (car __header)))
       _header)))
  (:goal_point
   (&rest __goal_point)
   (if (keywordp (car __goal_point))
       (send* _goal_point __goal_point)
     (progn
       (if __goal_point (setq _goal_point (car __goal_point)))
       _goal_point)))
  (:obstacles
   (&rest __obstacles)
   (if (keywordp (car __obstacles))
       (send* _obstacles __obstacles)
     (progn
       (if __obstacles (setq _obstacles (car __obstacles)))
       _obstacles)))
  (:serialization-length
   ()
   (+
    ;; std_msgs/Header _header
    (send _header :serialization-length)
    ;; planning_msgs/point _goal_point
    (send _goal_point :serialization-length)
    ;; planning_msgs/Obstacle[] _obstacles
    (apply #'+ (send-all _obstacles :serialization-length)) 4
    ))
  (:serialize
   (&optional strm)
   (let ((s (if strm strm
              (make-string-output-stream (send self :serialization-length)))))
     ;; std_msgs/Header _header
       (send _header :serialize s)
     ;; planning_msgs/point _goal_point
       (send _goal_point :serialize s)
     ;; planning_msgs/Obstacle[] _obstacles
     (write-long (length _obstacles) s)
     (dolist (elem _obstacles)
       (send elem :serialize s)
       )
     ;;
     (if (null strm) (get-output-stream-string s))))
  (:deserialize
   (buf &optional (ptr- 0))
   ;; std_msgs/Header _header
     (send _header :deserialize buf ptr-) (incf ptr- (send _header :serialization-length))
   ;; planning_msgs/point _goal_point
     (send _goal_point :deserialize buf ptr-) (incf ptr- (send _goal_point :serialization-length))
   ;; planning_msgs/Obstacle[] _obstacles
   (let (n)
     (setq n (sys::peek buf ptr- :integer)) (incf ptr- 4)
     (setq _obstacles (let (r) (dotimes (i n) (push (instance planning_msgs::Obstacle :init) r)) r))
     (dolist (elem- _obstacles)
     (send elem- :deserialize buf ptr-) (incf ptr- (send elem- :serialization-length))
     ))
   ;;
   self)
  )

(setf (get planning_msgs::ObstacleList :md5sum-) "88f595e5d041b430bdffb8d4888234e5")
(setf (get planning_msgs::ObstacleList :datatype-) "planning_msgs/ObstacleList")
(setf (get planning_msgs::ObstacleList :definition-)
      "Header header
point goal_point
Obstacle[] obstacles

================================================================================
MSG: std_msgs/Header
# Standard metadata for higher-level stamped data types.
# This is generally used to communicate timestamped data 
# in a particular coordinate frame.
# 
# sequence ID: consecutively increasing ID 
uint32 seq
#Two-integer timestamp that is expressed as:
# * stamp.sec: seconds (stamp_secs) since epoch (in Python the variable is called 'secs')
# * stamp.nsec: nanoseconds since stamp_secs (in Python the variable is called 'nsecs')
# time-handling sugar is provided by the client library
time stamp
#Frame this data is associated with
string frame_id

================================================================================
MSG: planning_msgs/point
float32 x
float32 y
================================================================================
MSG: planning_msgs/Obstacle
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

")



(provide :planning_msgs/ObstacleList "88f595e5d041b430bdffb8d4888234e5")



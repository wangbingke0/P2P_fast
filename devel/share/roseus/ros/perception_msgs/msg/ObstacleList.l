;; Auto-generated. Do not edit!


(when (boundp 'perception_msgs::ObstacleList)
  (if (not (find-package "PERCEPTION_MSGS"))
    (make-package "PERCEPTION_MSGS"))
  (shadow 'ObstacleList (find-package "PERCEPTION_MSGS")))
(unless (find-package "PERCEPTION_MSGS::OBSTACLELIST")
  (make-package "PERCEPTION_MSGS::OBSTACLELIST"))

(in-package "ROS")
;;//! \htmlinclude ObstacleList.msg.html
(if (not (find-package "STD_MSGS"))
  (ros::roseus-add-msgs "std_msgs"))


(defclass perception_msgs::ObstacleList
  :super ros::object
  :slots (_header _obstacles ))

(defmethod perception_msgs::ObstacleList
  (:init
   (&key
    ((:header __header) (instance std_msgs::Header :init))
    ((:obstacles __obstacles) ())
    )
   (send-super :init)
   (setq _header __header)
   (setq _obstacles __obstacles)
   self)
  (:header
   (&rest __header)
   (if (keywordp (car __header))
       (send* _header __header)
     (progn
       (if __header (setq _header (car __header)))
       _header)))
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
    ;; perception_msgs/Obstacle[] _obstacles
    (apply #'+ (send-all _obstacles :serialization-length)) 4
    ))
  (:serialize
   (&optional strm)
   (let ((s (if strm strm
              (make-string-output-stream (send self :serialization-length)))))
     ;; std_msgs/Header _header
       (send _header :serialize s)
     ;; perception_msgs/Obstacle[] _obstacles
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
   ;; perception_msgs/Obstacle[] _obstacles
   (let (n)
     (setq n (sys::peek buf ptr- :integer)) (incf ptr- 4)
     (setq _obstacles (let (r) (dotimes (i n) (push (instance perception_msgs::Obstacle :init) r)) r))
     (dolist (elem- _obstacles)
     (send elem- :deserialize buf ptr-) (incf ptr- (send elem- :serialization-length))
     ))
   ;;
   self)
  )

(setf (get perception_msgs::ObstacleList :md5sum-) "03802621ad5ebb7c72ec8e4f89e2eaca")
(setf (get perception_msgs::ObstacleList :datatype-) "perception_msgs/ObstacleList")
(setf (get perception_msgs::ObstacleList :definition-)
      "Header header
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
MSG: perception_msgs/Obstacle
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

int32 index_s_min
int32 index_s_max

float64 speed_plan_t_in
float64 speed_plan_t_out
float64 speed_plan_s_in
float64 speed_plan_s_out

Point3d[8] bounding_boxs
Point3d vel

bool is_left_avoid ##判断避让方向
bool is_consider ##判断障碍物是否考虑
bool is_dynamic_obs ##是否动态障碍物

================================================================================
MSG: perception_msgs/Point3d
float32 x
float32 y
float32 z
")



(provide :perception_msgs/ObstacleList "03802621ad5ebb7c72ec8e4f89e2eaca")



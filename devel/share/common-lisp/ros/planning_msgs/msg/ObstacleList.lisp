; Auto-generated. Do not edit!


(cl:in-package planning_msgs-msg)


;//! \htmlinclude ObstacleList.msg.html

(cl:defclass <ObstacleList> (roslisp-msg-protocol:ros-message)
  ((header
    :reader header
    :initarg :header
    :type std_msgs-msg:Header
    :initform (cl:make-instance 'std_msgs-msg:Header))
   (goal_point
    :reader goal_point
    :initarg :goal_point
    :type planning_msgs-msg:point
    :initform (cl:make-instance 'planning_msgs-msg:point))
   (obstacles
    :reader obstacles
    :initarg :obstacles
    :type (cl:vector planning_msgs-msg:Obstacle)
   :initform (cl:make-array 0 :element-type 'planning_msgs-msg:Obstacle :initial-element (cl:make-instance 'planning_msgs-msg:Obstacle))))
)

(cl:defclass ObstacleList (<ObstacleList>)
  ())

(cl:defmethod cl:initialize-instance :after ((m <ObstacleList>) cl:&rest args)
  (cl:declare (cl:ignorable args))
  (cl:unless (cl:typep m 'ObstacleList)
    (roslisp-msg-protocol:msg-deprecation-warning "using old message class name planning_msgs-msg:<ObstacleList> is deprecated: use planning_msgs-msg:ObstacleList instead.")))

(cl:ensure-generic-function 'header-val :lambda-list '(m))
(cl:defmethod header-val ((m <ObstacleList>))
  (roslisp-msg-protocol:msg-deprecation-warning "Using old-style slot reader planning_msgs-msg:header-val is deprecated.  Use planning_msgs-msg:header instead.")
  (header m))

(cl:ensure-generic-function 'goal_point-val :lambda-list '(m))
(cl:defmethod goal_point-val ((m <ObstacleList>))
  (roslisp-msg-protocol:msg-deprecation-warning "Using old-style slot reader planning_msgs-msg:goal_point-val is deprecated.  Use planning_msgs-msg:goal_point instead.")
  (goal_point m))

(cl:ensure-generic-function 'obstacles-val :lambda-list '(m))
(cl:defmethod obstacles-val ((m <ObstacleList>))
  (roslisp-msg-protocol:msg-deprecation-warning "Using old-style slot reader planning_msgs-msg:obstacles-val is deprecated.  Use planning_msgs-msg:obstacles instead.")
  (obstacles m))
(cl:defmethod roslisp-msg-protocol:serialize ((msg <ObstacleList>) ostream)
  "Serializes a message object of type '<ObstacleList>"
  (roslisp-msg-protocol:serialize (cl:slot-value msg 'header) ostream)
  (roslisp-msg-protocol:serialize (cl:slot-value msg 'goal_point) ostream)
  (cl:let ((__ros_arr_len (cl:length (cl:slot-value msg 'obstacles))))
    (cl:write-byte (cl:ldb (cl:byte 8 0) __ros_arr_len) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 8) __ros_arr_len) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 16) __ros_arr_len) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 24) __ros_arr_len) ostream))
  (cl:map cl:nil #'(cl:lambda (ele) (roslisp-msg-protocol:serialize ele ostream))
   (cl:slot-value msg 'obstacles))
)
(cl:defmethod roslisp-msg-protocol:deserialize ((msg <ObstacleList>) istream)
  "Deserializes a message object of type '<ObstacleList>"
  (roslisp-msg-protocol:deserialize (cl:slot-value msg 'header) istream)
  (roslisp-msg-protocol:deserialize (cl:slot-value msg 'goal_point) istream)
  (cl:let ((__ros_arr_len 0))
    (cl:setf (cl:ldb (cl:byte 8 0) __ros_arr_len) (cl:read-byte istream))
    (cl:setf (cl:ldb (cl:byte 8 8) __ros_arr_len) (cl:read-byte istream))
    (cl:setf (cl:ldb (cl:byte 8 16) __ros_arr_len) (cl:read-byte istream))
    (cl:setf (cl:ldb (cl:byte 8 24) __ros_arr_len) (cl:read-byte istream))
  (cl:setf (cl:slot-value msg 'obstacles) (cl:make-array __ros_arr_len))
  (cl:let ((vals (cl:slot-value msg 'obstacles)))
    (cl:dotimes (i __ros_arr_len)
    (cl:setf (cl:aref vals i) (cl:make-instance 'planning_msgs-msg:Obstacle))
  (roslisp-msg-protocol:deserialize (cl:aref vals i) istream))))
  msg
)
(cl:defmethod roslisp-msg-protocol:ros-datatype ((msg (cl:eql '<ObstacleList>)))
  "Returns string type for a message object of type '<ObstacleList>"
  "planning_msgs/ObstacleList")
(cl:defmethod roslisp-msg-protocol:ros-datatype ((msg (cl:eql 'ObstacleList)))
  "Returns string type for a message object of type 'ObstacleList"
  "planning_msgs/ObstacleList")
(cl:defmethod roslisp-msg-protocol:md5sum ((type (cl:eql '<ObstacleList>)))
  "Returns md5sum for a message object of type '<ObstacleList>"
  "88f595e5d041b430bdffb8d4888234e5")
(cl:defmethod roslisp-msg-protocol:md5sum ((type (cl:eql 'ObstacleList)))
  "Returns md5sum for a message object of type 'ObstacleList"
  "88f595e5d041b430bdffb8d4888234e5")
(cl:defmethod roslisp-msg-protocol:message-definition ((type (cl:eql '<ObstacleList>)))
  "Returns full string definition for message of type '<ObstacleList>"
  (cl:format cl:nil "Header header~%point goal_point~%Obstacle[] obstacles~%~%================================================================================~%MSG: std_msgs/Header~%# Standard metadata for higher-level stamped data types.~%# This is generally used to communicate timestamped data ~%# in a particular coordinate frame.~%# ~%# sequence ID: consecutively increasing ID ~%uint32 seq~%#Two-integer timestamp that is expressed as:~%# * stamp.sec: seconds (stamp_secs) since epoch (in Python the variable is called 'secs')~%# * stamp.nsec: nanoseconds since stamp_secs (in Python the variable is called 'nsecs')~%# time-handling sugar is provided by the client library~%time stamp~%#Frame this data is associated with~%string frame_id~%~%================================================================================~%MSG: planning_msgs/point~%float32 x~%float32 y~%================================================================================~%MSG: planning_msgs/Obstacle~%int32 number ~%float64 max_x ~%float64 min_x~%float64 max_y~%float64 min_y~%~%float64 max_s~%float64 max_l~%float64 min_s~%float64 min_l~%~%float64 max_length ##障碍物轴线长~%float64 x ##障碍物质心~%float64 y ##障碍物质心~%float64 s ##障碍物质心s~%float64 l ##障碍物质心l~%~%float64 s_vel~%float64 l_vel~%float64 x_vel~%float64 y_vel~%~%float64 absolute_s~%float64 absolute_s_min~%float64 absolute_s_max~%~%int32 index_s_min~%int32 index_s_max~%~%float64 speed_plan_t_in~%float64 speed_plan_t_out~%float64 speed_plan_s_in~%float64 speed_plan_s_out~%~%bool is_left_avoid ##判断避让方向~%bool is_consider ##判断障碍物是否考虑~%bool is_dynamic_obs ##是否动态障碍物~%~%bool isLidarObs ##是否是雷达检测的障碍物~%~%bool isMapObs~%~%point[4] bounding_boxs~%point[4] bounding_boxs_SL~%~%~%"))
(cl:defmethod roslisp-msg-protocol:message-definition ((type (cl:eql 'ObstacleList)))
  "Returns full string definition for message of type 'ObstacleList"
  (cl:format cl:nil "Header header~%point goal_point~%Obstacle[] obstacles~%~%================================================================================~%MSG: std_msgs/Header~%# Standard metadata for higher-level stamped data types.~%# This is generally used to communicate timestamped data ~%# in a particular coordinate frame.~%# ~%# sequence ID: consecutively increasing ID ~%uint32 seq~%#Two-integer timestamp that is expressed as:~%# * stamp.sec: seconds (stamp_secs) since epoch (in Python the variable is called 'secs')~%# * stamp.nsec: nanoseconds since stamp_secs (in Python the variable is called 'nsecs')~%# time-handling sugar is provided by the client library~%time stamp~%#Frame this data is associated with~%string frame_id~%~%================================================================================~%MSG: planning_msgs/point~%float32 x~%float32 y~%================================================================================~%MSG: planning_msgs/Obstacle~%int32 number ~%float64 max_x ~%float64 min_x~%float64 max_y~%float64 min_y~%~%float64 max_s~%float64 max_l~%float64 min_s~%float64 min_l~%~%float64 max_length ##障碍物轴线长~%float64 x ##障碍物质心~%float64 y ##障碍物质心~%float64 s ##障碍物质心s~%float64 l ##障碍物质心l~%~%float64 s_vel~%float64 l_vel~%float64 x_vel~%float64 y_vel~%~%float64 absolute_s~%float64 absolute_s_min~%float64 absolute_s_max~%~%int32 index_s_min~%int32 index_s_max~%~%float64 speed_plan_t_in~%float64 speed_plan_t_out~%float64 speed_plan_s_in~%float64 speed_plan_s_out~%~%bool is_left_avoid ##判断避让方向~%bool is_consider ##判断障碍物是否考虑~%bool is_dynamic_obs ##是否动态障碍物~%~%bool isLidarObs ##是否是雷达检测的障碍物~%~%bool isMapObs~%~%point[4] bounding_boxs~%point[4] bounding_boxs_SL~%~%~%"))
(cl:defmethod roslisp-msg-protocol:serialization-length ((msg <ObstacleList>))
  (cl:+ 0
     (roslisp-msg-protocol:serialization-length (cl:slot-value msg 'header))
     (roslisp-msg-protocol:serialization-length (cl:slot-value msg 'goal_point))
     4 (cl:reduce #'cl:+ (cl:slot-value msg 'obstacles) :key #'(cl:lambda (ele) (cl:declare (cl:ignorable ele)) (cl:+ (roslisp-msg-protocol:serialization-length ele))))
))
(cl:defmethod roslisp-msg-protocol:ros-message-to-list ((msg <ObstacleList>))
  "Converts a ROS message object to a list"
  (cl:list 'ObstacleList
    (cl:cons ':header (header msg))
    (cl:cons ':goal_point (goal_point msg))
    (cl:cons ':obstacles (obstacles msg))
))

; Auto-generated. Do not edit!


(cl:in-package planning_msgs-msg)


;//! \htmlinclude ObstacleList_tracking.msg.html

(cl:defclass <ObstacleList_tracking> (roslisp-msg-protocol:ros-message)
  ((header
    :reader header
    :initarg :header
    :type std_msgs-msg:Header
    :initform (cl:make-instance 'std_msgs-msg:Header))
   (num
    :reader num
    :initarg :num
    :type cl:integer
    :initform 0)
   (obstacle
    :reader obstacle
    :initarg :obstacle
    :type (cl:vector planning_msgs-msg:Obstacle_tracking)
   :initform (cl:make-array 0 :element-type 'planning_msgs-msg:Obstacle_tracking :initial-element (cl:make-instance 'planning_msgs-msg:Obstacle_tracking))))
)

(cl:defclass ObstacleList_tracking (<ObstacleList_tracking>)
  ())

(cl:defmethod cl:initialize-instance :after ((m <ObstacleList_tracking>) cl:&rest args)
  (cl:declare (cl:ignorable args))
  (cl:unless (cl:typep m 'ObstacleList_tracking)
    (roslisp-msg-protocol:msg-deprecation-warning "using old message class name planning_msgs-msg:<ObstacleList_tracking> is deprecated: use planning_msgs-msg:ObstacleList_tracking instead.")))

(cl:ensure-generic-function 'header-val :lambda-list '(m))
(cl:defmethod header-val ((m <ObstacleList_tracking>))
  (roslisp-msg-protocol:msg-deprecation-warning "Using old-style slot reader planning_msgs-msg:header-val is deprecated.  Use planning_msgs-msg:header instead.")
  (header m))

(cl:ensure-generic-function 'num-val :lambda-list '(m))
(cl:defmethod num-val ((m <ObstacleList_tracking>))
  (roslisp-msg-protocol:msg-deprecation-warning "Using old-style slot reader planning_msgs-msg:num-val is deprecated.  Use planning_msgs-msg:num instead.")
  (num m))

(cl:ensure-generic-function 'obstacle-val :lambda-list '(m))
(cl:defmethod obstacle-val ((m <ObstacleList_tracking>))
  (roslisp-msg-protocol:msg-deprecation-warning "Using old-style slot reader planning_msgs-msg:obstacle-val is deprecated.  Use planning_msgs-msg:obstacle instead.")
  (obstacle m))
(cl:defmethod roslisp-msg-protocol:serialize ((msg <ObstacleList_tracking>) ostream)
  "Serializes a message object of type '<ObstacleList_tracking>"
  (roslisp-msg-protocol:serialize (cl:slot-value msg 'header) ostream)
  (cl:write-byte (cl:ldb (cl:byte 8 0) (cl:slot-value msg 'num)) ostream)
  (cl:write-byte (cl:ldb (cl:byte 8 8) (cl:slot-value msg 'num)) ostream)
  (cl:write-byte (cl:ldb (cl:byte 8 16) (cl:slot-value msg 'num)) ostream)
  (cl:write-byte (cl:ldb (cl:byte 8 24) (cl:slot-value msg 'num)) ostream)
  (cl:let ((__ros_arr_len (cl:length (cl:slot-value msg 'obstacle))))
    (cl:write-byte (cl:ldb (cl:byte 8 0) __ros_arr_len) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 8) __ros_arr_len) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 16) __ros_arr_len) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 24) __ros_arr_len) ostream))
  (cl:map cl:nil #'(cl:lambda (ele) (roslisp-msg-protocol:serialize ele ostream))
   (cl:slot-value msg 'obstacle))
)
(cl:defmethod roslisp-msg-protocol:deserialize ((msg <ObstacleList_tracking>) istream)
  "Deserializes a message object of type '<ObstacleList_tracking>"
  (roslisp-msg-protocol:deserialize (cl:slot-value msg 'header) istream)
    (cl:setf (cl:ldb (cl:byte 8 0) (cl:slot-value msg 'num)) (cl:read-byte istream))
    (cl:setf (cl:ldb (cl:byte 8 8) (cl:slot-value msg 'num)) (cl:read-byte istream))
    (cl:setf (cl:ldb (cl:byte 8 16) (cl:slot-value msg 'num)) (cl:read-byte istream))
    (cl:setf (cl:ldb (cl:byte 8 24) (cl:slot-value msg 'num)) (cl:read-byte istream))
  (cl:let ((__ros_arr_len 0))
    (cl:setf (cl:ldb (cl:byte 8 0) __ros_arr_len) (cl:read-byte istream))
    (cl:setf (cl:ldb (cl:byte 8 8) __ros_arr_len) (cl:read-byte istream))
    (cl:setf (cl:ldb (cl:byte 8 16) __ros_arr_len) (cl:read-byte istream))
    (cl:setf (cl:ldb (cl:byte 8 24) __ros_arr_len) (cl:read-byte istream))
  (cl:setf (cl:slot-value msg 'obstacle) (cl:make-array __ros_arr_len))
  (cl:let ((vals (cl:slot-value msg 'obstacle)))
    (cl:dotimes (i __ros_arr_len)
    (cl:setf (cl:aref vals i) (cl:make-instance 'planning_msgs-msg:Obstacle_tracking))
  (roslisp-msg-protocol:deserialize (cl:aref vals i) istream))))
  msg
)
(cl:defmethod roslisp-msg-protocol:ros-datatype ((msg (cl:eql '<ObstacleList_tracking>)))
  "Returns string type for a message object of type '<ObstacleList_tracking>"
  "planning_msgs/ObstacleList_tracking")
(cl:defmethod roslisp-msg-protocol:ros-datatype ((msg (cl:eql 'ObstacleList_tracking)))
  "Returns string type for a message object of type 'ObstacleList_tracking"
  "planning_msgs/ObstacleList_tracking")
(cl:defmethod roslisp-msg-protocol:md5sum ((type (cl:eql '<ObstacleList_tracking>)))
  "Returns md5sum for a message object of type '<ObstacleList_tracking>"
  "08ec99e5e11400c3305b1791bf95166d")
(cl:defmethod roslisp-msg-protocol:md5sum ((type (cl:eql 'ObstacleList_tracking)))
  "Returns md5sum for a message object of type 'ObstacleList_tracking"
  "08ec99e5e11400c3305b1791bf95166d")
(cl:defmethod roslisp-msg-protocol:message-definition ((type (cl:eql '<ObstacleList_tracking>)))
  "Returns full string definition for message of type '<ObstacleList_tracking>"
  (cl:format cl:nil "Header header~%uint32  num~%Obstacle_tracking[] obstacle~%================================================================================~%MSG: std_msgs/Header~%# Standard metadata for higher-level stamped data types.~%# This is generally used to communicate timestamped data ~%# in a particular coordinate frame.~%# ~%# sequence ID: consecutively increasing ID ~%uint32 seq~%#Two-integer timestamp that is expressed as:~%# * stamp.sec: seconds (stamp_secs) since epoch (in Python the variable is called 'secs')~%# * stamp.nsec: nanoseconds since stamp_secs (in Python the variable is called 'nsecs')~%# time-handling sugar is provided by the client library~%time stamp~%#Frame this data is associated with~%string frame_id~%~%================================================================================~%MSG: planning_msgs/Obstacle_tracking~%float64 x1~%float64 y1~%float64 x2~%float64 y2~%float64 x3~%float64 y3~%float64 x4~%float64 y4~%float64 maxZ~%~%~%"))
(cl:defmethod roslisp-msg-protocol:message-definition ((type (cl:eql 'ObstacleList_tracking)))
  "Returns full string definition for message of type 'ObstacleList_tracking"
  (cl:format cl:nil "Header header~%uint32  num~%Obstacle_tracking[] obstacle~%================================================================================~%MSG: std_msgs/Header~%# Standard metadata for higher-level stamped data types.~%# This is generally used to communicate timestamped data ~%# in a particular coordinate frame.~%# ~%# sequence ID: consecutively increasing ID ~%uint32 seq~%#Two-integer timestamp that is expressed as:~%# * stamp.sec: seconds (stamp_secs) since epoch (in Python the variable is called 'secs')~%# * stamp.nsec: nanoseconds since stamp_secs (in Python the variable is called 'nsecs')~%# time-handling sugar is provided by the client library~%time stamp~%#Frame this data is associated with~%string frame_id~%~%================================================================================~%MSG: planning_msgs/Obstacle_tracking~%float64 x1~%float64 y1~%float64 x2~%float64 y2~%float64 x3~%float64 y3~%float64 x4~%float64 y4~%float64 maxZ~%~%~%"))
(cl:defmethod roslisp-msg-protocol:serialization-length ((msg <ObstacleList_tracking>))
  (cl:+ 0
     (roslisp-msg-protocol:serialization-length (cl:slot-value msg 'header))
     4
     4 (cl:reduce #'cl:+ (cl:slot-value msg 'obstacle) :key #'(cl:lambda (ele) (cl:declare (cl:ignorable ele)) (cl:+ (roslisp-msg-protocol:serialization-length ele))))
))
(cl:defmethod roslisp-msg-protocol:ros-message-to-list ((msg <ObstacleList_tracking>))
  "Converts a ROS message object to a list"
  (cl:list 'ObstacleList_tracking
    (cl:cons ':header (header msg))
    (cl:cons ':num (num msg))
    (cl:cons ':obstacle (obstacle msg))
))

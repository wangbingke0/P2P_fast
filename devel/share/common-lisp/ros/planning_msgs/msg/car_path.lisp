; Auto-generated. Do not edit!


(cl:in-package planning_msgs-msg)


;//! \htmlinclude car_path.msg.html

(cl:defclass <car_path> (roslisp-msg-protocol:ros-message)
  ((header
    :reader header
    :initarg :header
    :type std_msgs-msg:Header
    :initform (cl:make-instance 'std_msgs-msg:Header))
   (V_straight
    :reader V_straight
    :initarg :V_straight
    :type cl:float
    :initform 0.0)
   (V_turn
    :reader V_turn
    :initarg :V_turn
    :type cl:float
    :initform 0.0)
   (RunningNormally
    :reader RunningNormally
    :initarg :RunningNormally
    :type cl:boolean
    :initform cl:nil)
   (car_direct
    :reader car_direct
    :initarg :car_direct
    :type cl:integer
    :initform 0)
   (ReachTarget
    :reader ReachTarget
    :initarg :ReachTarget
    :type cl:boolean
    :initform cl:nil)
   (car_wait
    :reader car_wait
    :initarg :car_wait
    :type cl:integer
    :initform 0)
   (path_type
    :reader path_type
    :initarg :path_type
    :type cl:integer
    :initform 0)
   (points
    :reader points
    :initarg :points
    :type (cl:vector planning_msgs-msg:path_point)
   :initform (cl:make-array 0 :element-type 'planning_msgs-msg:path_point :initial-element (cl:make-instance 'planning_msgs-msg:path_point))))
)

(cl:defclass car_path (<car_path>)
  ())

(cl:defmethod cl:initialize-instance :after ((m <car_path>) cl:&rest args)
  (cl:declare (cl:ignorable args))
  (cl:unless (cl:typep m 'car_path)
    (roslisp-msg-protocol:msg-deprecation-warning "using old message class name planning_msgs-msg:<car_path> is deprecated: use planning_msgs-msg:car_path instead.")))

(cl:ensure-generic-function 'header-val :lambda-list '(m))
(cl:defmethod header-val ((m <car_path>))
  (roslisp-msg-protocol:msg-deprecation-warning "Using old-style slot reader planning_msgs-msg:header-val is deprecated.  Use planning_msgs-msg:header instead.")
  (header m))

(cl:ensure-generic-function 'V_straight-val :lambda-list '(m))
(cl:defmethod V_straight-val ((m <car_path>))
  (roslisp-msg-protocol:msg-deprecation-warning "Using old-style slot reader planning_msgs-msg:V_straight-val is deprecated.  Use planning_msgs-msg:V_straight instead.")
  (V_straight m))

(cl:ensure-generic-function 'V_turn-val :lambda-list '(m))
(cl:defmethod V_turn-val ((m <car_path>))
  (roslisp-msg-protocol:msg-deprecation-warning "Using old-style slot reader planning_msgs-msg:V_turn-val is deprecated.  Use planning_msgs-msg:V_turn instead.")
  (V_turn m))

(cl:ensure-generic-function 'RunningNormally-val :lambda-list '(m))
(cl:defmethod RunningNormally-val ((m <car_path>))
  (roslisp-msg-protocol:msg-deprecation-warning "Using old-style slot reader planning_msgs-msg:RunningNormally-val is deprecated.  Use planning_msgs-msg:RunningNormally instead.")
  (RunningNormally m))

(cl:ensure-generic-function 'car_direct-val :lambda-list '(m))
(cl:defmethod car_direct-val ((m <car_path>))
  (roslisp-msg-protocol:msg-deprecation-warning "Using old-style slot reader planning_msgs-msg:car_direct-val is deprecated.  Use planning_msgs-msg:car_direct instead.")
  (car_direct m))

(cl:ensure-generic-function 'ReachTarget-val :lambda-list '(m))
(cl:defmethod ReachTarget-val ((m <car_path>))
  (roslisp-msg-protocol:msg-deprecation-warning "Using old-style slot reader planning_msgs-msg:ReachTarget-val is deprecated.  Use planning_msgs-msg:ReachTarget instead.")
  (ReachTarget m))

(cl:ensure-generic-function 'car_wait-val :lambda-list '(m))
(cl:defmethod car_wait-val ((m <car_path>))
  (roslisp-msg-protocol:msg-deprecation-warning "Using old-style slot reader planning_msgs-msg:car_wait-val is deprecated.  Use planning_msgs-msg:car_wait instead.")
  (car_wait m))

(cl:ensure-generic-function 'path_type-val :lambda-list '(m))
(cl:defmethod path_type-val ((m <car_path>))
  (roslisp-msg-protocol:msg-deprecation-warning "Using old-style slot reader planning_msgs-msg:path_type-val is deprecated.  Use planning_msgs-msg:path_type instead.")
  (path_type m))

(cl:ensure-generic-function 'points-val :lambda-list '(m))
(cl:defmethod points-val ((m <car_path>))
  (roslisp-msg-protocol:msg-deprecation-warning "Using old-style slot reader planning_msgs-msg:points-val is deprecated.  Use planning_msgs-msg:points instead.")
  (points m))
(cl:defmethod roslisp-msg-protocol:serialize ((msg <car_path>) ostream)
  "Serializes a message object of type '<car_path>"
  (roslisp-msg-protocol:serialize (cl:slot-value msg 'header) ostream)
  (cl:let ((bits (roslisp-utils:encode-double-float-bits (cl:slot-value msg 'V_straight))))
    (cl:write-byte (cl:ldb (cl:byte 8 0) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 8) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 16) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 24) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 32) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 40) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 48) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 56) bits) ostream))
  (cl:let ((bits (roslisp-utils:encode-single-float-bits (cl:slot-value msg 'V_turn))))
    (cl:write-byte (cl:ldb (cl:byte 8 0) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 8) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 16) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 24) bits) ostream))
  (cl:write-byte (cl:ldb (cl:byte 8 0) (cl:if (cl:slot-value msg 'RunningNormally) 1 0)) ostream)
  (cl:let* ((signed (cl:slot-value msg 'car_direct)) (unsigned (cl:if (cl:< signed 0) (cl:+ signed 4294967296) signed)))
    (cl:write-byte (cl:ldb (cl:byte 8 0) unsigned) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 8) unsigned) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 16) unsigned) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 24) unsigned) ostream)
    )
  (cl:write-byte (cl:ldb (cl:byte 8 0) (cl:if (cl:slot-value msg 'ReachTarget) 1 0)) ostream)
  (cl:let* ((signed (cl:slot-value msg 'car_wait)) (unsigned (cl:if (cl:< signed 0) (cl:+ signed 4294967296) signed)))
    (cl:write-byte (cl:ldb (cl:byte 8 0) unsigned) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 8) unsigned) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 16) unsigned) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 24) unsigned) ostream)
    )
  (cl:let* ((signed (cl:slot-value msg 'path_type)) (unsigned (cl:if (cl:< signed 0) (cl:+ signed 4294967296) signed)))
    (cl:write-byte (cl:ldb (cl:byte 8 0) unsigned) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 8) unsigned) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 16) unsigned) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 24) unsigned) ostream)
    )
  (cl:let ((__ros_arr_len (cl:length (cl:slot-value msg 'points))))
    (cl:write-byte (cl:ldb (cl:byte 8 0) __ros_arr_len) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 8) __ros_arr_len) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 16) __ros_arr_len) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 24) __ros_arr_len) ostream))
  (cl:map cl:nil #'(cl:lambda (ele) (roslisp-msg-protocol:serialize ele ostream))
   (cl:slot-value msg 'points))
)
(cl:defmethod roslisp-msg-protocol:deserialize ((msg <car_path>) istream)
  "Deserializes a message object of type '<car_path>"
  (roslisp-msg-protocol:deserialize (cl:slot-value msg 'header) istream)
    (cl:let ((bits 0))
      (cl:setf (cl:ldb (cl:byte 8 0) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 8) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 16) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 24) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 32) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 40) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 48) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 56) bits) (cl:read-byte istream))
    (cl:setf (cl:slot-value msg 'V_straight) (roslisp-utils:decode-double-float-bits bits)))
    (cl:let ((bits 0))
      (cl:setf (cl:ldb (cl:byte 8 0) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 8) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 16) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 24) bits) (cl:read-byte istream))
    (cl:setf (cl:slot-value msg 'V_turn) (roslisp-utils:decode-single-float-bits bits)))
    (cl:setf (cl:slot-value msg 'RunningNormally) (cl:not (cl:zerop (cl:read-byte istream))))
    (cl:let ((unsigned 0))
      (cl:setf (cl:ldb (cl:byte 8 0) unsigned) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 8) unsigned) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 16) unsigned) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 24) unsigned) (cl:read-byte istream))
      (cl:setf (cl:slot-value msg 'car_direct) (cl:if (cl:< unsigned 2147483648) unsigned (cl:- unsigned 4294967296))))
    (cl:setf (cl:slot-value msg 'ReachTarget) (cl:not (cl:zerop (cl:read-byte istream))))
    (cl:let ((unsigned 0))
      (cl:setf (cl:ldb (cl:byte 8 0) unsigned) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 8) unsigned) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 16) unsigned) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 24) unsigned) (cl:read-byte istream))
      (cl:setf (cl:slot-value msg 'car_wait) (cl:if (cl:< unsigned 2147483648) unsigned (cl:- unsigned 4294967296))))
    (cl:let ((unsigned 0))
      (cl:setf (cl:ldb (cl:byte 8 0) unsigned) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 8) unsigned) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 16) unsigned) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 24) unsigned) (cl:read-byte istream))
      (cl:setf (cl:slot-value msg 'path_type) (cl:if (cl:< unsigned 2147483648) unsigned (cl:- unsigned 4294967296))))
  (cl:let ((__ros_arr_len 0))
    (cl:setf (cl:ldb (cl:byte 8 0) __ros_arr_len) (cl:read-byte istream))
    (cl:setf (cl:ldb (cl:byte 8 8) __ros_arr_len) (cl:read-byte istream))
    (cl:setf (cl:ldb (cl:byte 8 16) __ros_arr_len) (cl:read-byte istream))
    (cl:setf (cl:ldb (cl:byte 8 24) __ros_arr_len) (cl:read-byte istream))
  (cl:setf (cl:slot-value msg 'points) (cl:make-array __ros_arr_len))
  (cl:let ((vals (cl:slot-value msg 'points)))
    (cl:dotimes (i __ros_arr_len)
    (cl:setf (cl:aref vals i) (cl:make-instance 'planning_msgs-msg:path_point))
  (roslisp-msg-protocol:deserialize (cl:aref vals i) istream))))
  msg
)
(cl:defmethod roslisp-msg-protocol:ros-datatype ((msg (cl:eql '<car_path>)))
  "Returns string type for a message object of type '<car_path>"
  "planning_msgs/car_path")
(cl:defmethod roslisp-msg-protocol:ros-datatype ((msg (cl:eql 'car_path)))
  "Returns string type for a message object of type 'car_path"
  "planning_msgs/car_path")
(cl:defmethod roslisp-msg-protocol:md5sum ((type (cl:eql '<car_path>)))
  "Returns md5sum for a message object of type '<car_path>"
  "6c3a6c4ac9440ab1455ebdec2c4e626a")
(cl:defmethod roslisp-msg-protocol:md5sum ((type (cl:eql 'car_path)))
  "Returns md5sum for a message object of type 'car_path"
  "6c3a6c4ac9440ab1455ebdec2c4e626a")
(cl:defmethod roslisp-msg-protocol:message-definition ((type (cl:eql '<car_path>)))
  "Returns full string definition for message of type '<car_path>"
  (cl:format cl:nil "Header header~%float64 V_straight~%float32 V_turn~%bool RunningNormally~%int32 car_direct~%bool ReachTarget~%int32 car_wait~%int32 path_type  ## 1为正常行驶状态；2为泊车状态~%path_point[] points~%================================================================================~%MSG: std_msgs/Header~%# Standard metadata for higher-level stamped data types.~%# This is generally used to communicate timestamped data ~%# in a particular coordinate frame.~%# ~%# sequence ID: consecutively increasing ID ~%uint32 seq~%#Two-integer timestamp that is expressed as:~%# * stamp.sec: seconds (stamp_secs) since epoch (in Python the variable is called 'secs')~%# * stamp.nsec: nanoseconds since stamp_secs (in Python the variable is called 'nsecs')~%# time-handling sugar is provided by the client library~%time stamp~%#Frame this data is associated with~%string frame_id~%~%================================================================================~%MSG: planning_msgs/path_point~%float32 V_straight~%float32 V_turn~%int16 flag_turn  ##判断是否是转弯状态~%int16 flag_right_turn  ##判断是否是转弯状态~%int16 flag_left_turn  ##判断是否是转弯状态~%int16 number  ##从0开始~%float32 x~%float32 y~%float32 yaw~%float32 theta~%float32 vel~%float32 s~%float32 l~%float32 ds~%float32 absolute_s ##相对原点对应的s~%float32 relative_s ##相对点对应的s~%float32 kappa ##曲率~%point tor ##法向量~%point nor ##切向量~%================================================================================~%MSG: planning_msgs/point~%float32 x~%float32 y~%~%"))
(cl:defmethod roslisp-msg-protocol:message-definition ((type (cl:eql 'car_path)))
  "Returns full string definition for message of type 'car_path"
  (cl:format cl:nil "Header header~%float64 V_straight~%float32 V_turn~%bool RunningNormally~%int32 car_direct~%bool ReachTarget~%int32 car_wait~%int32 path_type  ## 1为正常行驶状态；2为泊车状态~%path_point[] points~%================================================================================~%MSG: std_msgs/Header~%# Standard metadata for higher-level stamped data types.~%# This is generally used to communicate timestamped data ~%# in a particular coordinate frame.~%# ~%# sequence ID: consecutively increasing ID ~%uint32 seq~%#Two-integer timestamp that is expressed as:~%# * stamp.sec: seconds (stamp_secs) since epoch (in Python the variable is called 'secs')~%# * stamp.nsec: nanoseconds since stamp_secs (in Python the variable is called 'nsecs')~%# time-handling sugar is provided by the client library~%time stamp~%#Frame this data is associated with~%string frame_id~%~%================================================================================~%MSG: planning_msgs/path_point~%float32 V_straight~%float32 V_turn~%int16 flag_turn  ##判断是否是转弯状态~%int16 flag_right_turn  ##判断是否是转弯状态~%int16 flag_left_turn  ##判断是否是转弯状态~%int16 number  ##从0开始~%float32 x~%float32 y~%float32 yaw~%float32 theta~%float32 vel~%float32 s~%float32 l~%float32 ds~%float32 absolute_s ##相对原点对应的s~%float32 relative_s ##相对点对应的s~%float32 kappa ##曲率~%point tor ##法向量~%point nor ##切向量~%================================================================================~%MSG: planning_msgs/point~%float32 x~%float32 y~%~%"))
(cl:defmethod roslisp-msg-protocol:serialization-length ((msg <car_path>))
  (cl:+ 0
     (roslisp-msg-protocol:serialization-length (cl:slot-value msg 'header))
     8
     4
     1
     4
     1
     4
     4
     4 (cl:reduce #'cl:+ (cl:slot-value msg 'points) :key #'(cl:lambda (ele) (cl:declare (cl:ignorable ele)) (cl:+ (roslisp-msg-protocol:serialization-length ele))))
))
(cl:defmethod roslisp-msg-protocol:ros-message-to-list ((msg <car_path>))
  "Converts a ROS message object to a list"
  (cl:list 'car_path
    (cl:cons ':header (header msg))
    (cl:cons ':V_straight (V_straight msg))
    (cl:cons ':V_turn (V_turn msg))
    (cl:cons ':RunningNormally (RunningNormally msg))
    (cl:cons ':car_direct (car_direct msg))
    (cl:cons ':ReachTarget (ReachTarget msg))
    (cl:cons ':car_wait (car_wait msg))
    (cl:cons ':path_type (path_type msg))
    (cl:cons ':points (points msg))
))

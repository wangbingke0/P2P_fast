; Auto-generated. Do not edit!


(cl:in-package planning_msgs-msg)


;//! \htmlinclude hybrid_astar_path.msg.html

(cl:defclass <hybrid_astar_path> (roslisp-msg-protocol:ros-message)
  ((single_path
    :reader single_path
    :initarg :single_path
    :type (cl:vector planning_msgs-msg:hybrid_astar_path_point)
   :initform (cl:make-array 0 :element-type 'planning_msgs-msg:hybrid_astar_path_point :initial-element (cl:make-instance 'planning_msgs-msg:hybrid_astar_path_point)))
   (direct
    :reader direct
    :initarg :direct
    :type cl:integer
    :initform 0))
)

(cl:defclass hybrid_astar_path (<hybrid_astar_path>)
  ())

(cl:defmethod cl:initialize-instance :after ((m <hybrid_astar_path>) cl:&rest args)
  (cl:declare (cl:ignorable args))
  (cl:unless (cl:typep m 'hybrid_astar_path)
    (roslisp-msg-protocol:msg-deprecation-warning "using old message class name planning_msgs-msg:<hybrid_astar_path> is deprecated: use planning_msgs-msg:hybrid_astar_path instead.")))

(cl:ensure-generic-function 'single_path-val :lambda-list '(m))
(cl:defmethod single_path-val ((m <hybrid_astar_path>))
  (roslisp-msg-protocol:msg-deprecation-warning "Using old-style slot reader planning_msgs-msg:single_path-val is deprecated.  Use planning_msgs-msg:single_path instead.")
  (single_path m))

(cl:ensure-generic-function 'direct-val :lambda-list '(m))
(cl:defmethod direct-val ((m <hybrid_astar_path>))
  (roslisp-msg-protocol:msg-deprecation-warning "Using old-style slot reader planning_msgs-msg:direct-val is deprecated.  Use planning_msgs-msg:direct instead.")
  (direct m))
(cl:defmethod roslisp-msg-protocol:serialize ((msg <hybrid_astar_path>) ostream)
  "Serializes a message object of type '<hybrid_astar_path>"
  (cl:let ((__ros_arr_len (cl:length (cl:slot-value msg 'single_path))))
    (cl:write-byte (cl:ldb (cl:byte 8 0) __ros_arr_len) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 8) __ros_arr_len) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 16) __ros_arr_len) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 24) __ros_arr_len) ostream))
  (cl:map cl:nil #'(cl:lambda (ele) (roslisp-msg-protocol:serialize ele ostream))
   (cl:slot-value msg 'single_path))
  (cl:let* ((signed (cl:slot-value msg 'direct)) (unsigned (cl:if (cl:< signed 0) (cl:+ signed 4294967296) signed)))
    (cl:write-byte (cl:ldb (cl:byte 8 0) unsigned) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 8) unsigned) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 16) unsigned) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 24) unsigned) ostream)
    )
)
(cl:defmethod roslisp-msg-protocol:deserialize ((msg <hybrid_astar_path>) istream)
  "Deserializes a message object of type '<hybrid_astar_path>"
  (cl:let ((__ros_arr_len 0))
    (cl:setf (cl:ldb (cl:byte 8 0) __ros_arr_len) (cl:read-byte istream))
    (cl:setf (cl:ldb (cl:byte 8 8) __ros_arr_len) (cl:read-byte istream))
    (cl:setf (cl:ldb (cl:byte 8 16) __ros_arr_len) (cl:read-byte istream))
    (cl:setf (cl:ldb (cl:byte 8 24) __ros_arr_len) (cl:read-byte istream))
  (cl:setf (cl:slot-value msg 'single_path) (cl:make-array __ros_arr_len))
  (cl:let ((vals (cl:slot-value msg 'single_path)))
    (cl:dotimes (i __ros_arr_len)
    (cl:setf (cl:aref vals i) (cl:make-instance 'planning_msgs-msg:hybrid_astar_path_point))
  (roslisp-msg-protocol:deserialize (cl:aref vals i) istream))))
    (cl:let ((unsigned 0))
      (cl:setf (cl:ldb (cl:byte 8 0) unsigned) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 8) unsigned) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 16) unsigned) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 24) unsigned) (cl:read-byte istream))
      (cl:setf (cl:slot-value msg 'direct) (cl:if (cl:< unsigned 2147483648) unsigned (cl:- unsigned 4294967296))))
  msg
)
(cl:defmethod roslisp-msg-protocol:ros-datatype ((msg (cl:eql '<hybrid_astar_path>)))
  "Returns string type for a message object of type '<hybrid_astar_path>"
  "planning_msgs/hybrid_astar_path")
(cl:defmethod roslisp-msg-protocol:ros-datatype ((msg (cl:eql 'hybrid_astar_path)))
  "Returns string type for a message object of type 'hybrid_astar_path"
  "planning_msgs/hybrid_astar_path")
(cl:defmethod roslisp-msg-protocol:md5sum ((type (cl:eql '<hybrid_astar_path>)))
  "Returns md5sum for a message object of type '<hybrid_astar_path>"
  "cb2c7be757e1d3ef64122605597bb39d")
(cl:defmethod roslisp-msg-protocol:md5sum ((type (cl:eql 'hybrid_astar_path)))
  "Returns md5sum for a message object of type 'hybrid_astar_path"
  "cb2c7be757e1d3ef64122605597bb39d")
(cl:defmethod roslisp-msg-protocol:message-definition ((type (cl:eql '<hybrid_astar_path>)))
  "Returns full string definition for message of type '<hybrid_astar_path>"
  (cl:format cl:nil "hybrid_astar_path_point[] single_path~%int32 direct~%================================================================================~%MSG: planning_msgs/hybrid_astar_path_point~%float32 x~%float32 y~%float32 yaw~%float32 vel~%~%"))
(cl:defmethod roslisp-msg-protocol:message-definition ((type (cl:eql 'hybrid_astar_path)))
  "Returns full string definition for message of type 'hybrid_astar_path"
  (cl:format cl:nil "hybrid_astar_path_point[] single_path~%int32 direct~%================================================================================~%MSG: planning_msgs/hybrid_astar_path_point~%float32 x~%float32 y~%float32 yaw~%float32 vel~%~%"))
(cl:defmethod roslisp-msg-protocol:serialization-length ((msg <hybrid_astar_path>))
  (cl:+ 0
     4 (cl:reduce #'cl:+ (cl:slot-value msg 'single_path) :key #'(cl:lambda (ele) (cl:declare (cl:ignorable ele)) (cl:+ (roslisp-msg-protocol:serialization-length ele))))
     4
))
(cl:defmethod roslisp-msg-protocol:ros-message-to-list ((msg <hybrid_astar_path>))
  "Converts a ROS message object to a list"
  (cl:list 'hybrid_astar_path
    (cl:cons ':single_path (single_path msg))
    (cl:cons ':direct (direct msg))
))

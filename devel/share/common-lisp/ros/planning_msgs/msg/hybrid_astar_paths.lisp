; Auto-generated. Do not edit!


(cl:in-package planning_msgs-msg)


;//! \htmlinclude hybrid_astar_paths.msg.html

(cl:defclass <hybrid_astar_paths> (roslisp-msg-protocol:ros-message)
  ((Path
    :reader Path
    :initarg :Path
    :type (cl:vector planning_msgs-msg:hybrid_astar_path)
   :initform (cl:make-array 0 :element-type 'planning_msgs-msg:hybrid_astar_path :initial-element (cl:make-instance 'planning_msgs-msg:hybrid_astar_path)))
   (ReachTarget
    :reader ReachTarget
    :initarg :ReachTarget
    :type cl:boolean
    :initform cl:nil)
   (path_type
    :reader path_type
    :initarg :path_type
    :type cl:integer
    :initform 0))
)

(cl:defclass hybrid_astar_paths (<hybrid_astar_paths>)
  ())

(cl:defmethod cl:initialize-instance :after ((m <hybrid_astar_paths>) cl:&rest args)
  (cl:declare (cl:ignorable args))
  (cl:unless (cl:typep m 'hybrid_astar_paths)
    (roslisp-msg-protocol:msg-deprecation-warning "using old message class name planning_msgs-msg:<hybrid_astar_paths> is deprecated: use planning_msgs-msg:hybrid_astar_paths instead.")))

(cl:ensure-generic-function 'Path-val :lambda-list '(m))
(cl:defmethod Path-val ((m <hybrid_astar_paths>))
  (roslisp-msg-protocol:msg-deprecation-warning "Using old-style slot reader planning_msgs-msg:Path-val is deprecated.  Use planning_msgs-msg:Path instead.")
  (Path m))

(cl:ensure-generic-function 'ReachTarget-val :lambda-list '(m))
(cl:defmethod ReachTarget-val ((m <hybrid_astar_paths>))
  (roslisp-msg-protocol:msg-deprecation-warning "Using old-style slot reader planning_msgs-msg:ReachTarget-val is deprecated.  Use planning_msgs-msg:ReachTarget instead.")
  (ReachTarget m))

(cl:ensure-generic-function 'path_type-val :lambda-list '(m))
(cl:defmethod path_type-val ((m <hybrid_astar_paths>))
  (roslisp-msg-protocol:msg-deprecation-warning "Using old-style slot reader planning_msgs-msg:path_type-val is deprecated.  Use planning_msgs-msg:path_type instead.")
  (path_type m))
(cl:defmethod roslisp-msg-protocol:serialize ((msg <hybrid_astar_paths>) ostream)
  "Serializes a message object of type '<hybrid_astar_paths>"
  (cl:let ((__ros_arr_len (cl:length (cl:slot-value msg 'Path))))
    (cl:write-byte (cl:ldb (cl:byte 8 0) __ros_arr_len) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 8) __ros_arr_len) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 16) __ros_arr_len) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 24) __ros_arr_len) ostream))
  (cl:map cl:nil #'(cl:lambda (ele) (roslisp-msg-protocol:serialize ele ostream))
   (cl:slot-value msg 'Path))
  (cl:write-byte (cl:ldb (cl:byte 8 0) (cl:if (cl:slot-value msg 'ReachTarget) 1 0)) ostream)
  (cl:let* ((signed (cl:slot-value msg 'path_type)) (unsigned (cl:if (cl:< signed 0) (cl:+ signed 4294967296) signed)))
    (cl:write-byte (cl:ldb (cl:byte 8 0) unsigned) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 8) unsigned) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 16) unsigned) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 24) unsigned) ostream)
    )
)
(cl:defmethod roslisp-msg-protocol:deserialize ((msg <hybrid_astar_paths>) istream)
  "Deserializes a message object of type '<hybrid_astar_paths>"
  (cl:let ((__ros_arr_len 0))
    (cl:setf (cl:ldb (cl:byte 8 0) __ros_arr_len) (cl:read-byte istream))
    (cl:setf (cl:ldb (cl:byte 8 8) __ros_arr_len) (cl:read-byte istream))
    (cl:setf (cl:ldb (cl:byte 8 16) __ros_arr_len) (cl:read-byte istream))
    (cl:setf (cl:ldb (cl:byte 8 24) __ros_arr_len) (cl:read-byte istream))
  (cl:setf (cl:slot-value msg 'Path) (cl:make-array __ros_arr_len))
  (cl:let ((vals (cl:slot-value msg 'Path)))
    (cl:dotimes (i __ros_arr_len)
    (cl:setf (cl:aref vals i) (cl:make-instance 'planning_msgs-msg:hybrid_astar_path))
  (roslisp-msg-protocol:deserialize (cl:aref vals i) istream))))
    (cl:setf (cl:slot-value msg 'ReachTarget) (cl:not (cl:zerop (cl:read-byte istream))))
    (cl:let ((unsigned 0))
      (cl:setf (cl:ldb (cl:byte 8 0) unsigned) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 8) unsigned) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 16) unsigned) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 24) unsigned) (cl:read-byte istream))
      (cl:setf (cl:slot-value msg 'path_type) (cl:if (cl:< unsigned 2147483648) unsigned (cl:- unsigned 4294967296))))
  msg
)
(cl:defmethod roslisp-msg-protocol:ros-datatype ((msg (cl:eql '<hybrid_astar_paths>)))
  "Returns string type for a message object of type '<hybrid_astar_paths>"
  "planning_msgs/hybrid_astar_paths")
(cl:defmethod roslisp-msg-protocol:ros-datatype ((msg (cl:eql 'hybrid_astar_paths)))
  "Returns string type for a message object of type 'hybrid_astar_paths"
  "planning_msgs/hybrid_astar_paths")
(cl:defmethod roslisp-msg-protocol:md5sum ((type (cl:eql '<hybrid_astar_paths>)))
  "Returns md5sum for a message object of type '<hybrid_astar_paths>"
  "4c408671c8cab89dffada5af01250031")
(cl:defmethod roslisp-msg-protocol:md5sum ((type (cl:eql 'hybrid_astar_paths)))
  "Returns md5sum for a message object of type 'hybrid_astar_paths"
  "4c408671c8cab89dffada5af01250031")
(cl:defmethod roslisp-msg-protocol:message-definition ((type (cl:eql '<hybrid_astar_paths>)))
  "Returns full string definition for message of type '<hybrid_astar_paths>"
  (cl:format cl:nil "##hybrid_astar_paths~%hybrid_astar_path[] Path~%bool ReachTarget~%int32 path_type  ## 1为正常行驶状态；2为泊车状态~%================================================================================~%MSG: planning_msgs/hybrid_astar_path~%hybrid_astar_path_point[] single_path~%int32 direct~%================================================================================~%MSG: planning_msgs/hybrid_astar_path_point~%float32 x~%float32 y~%float32 yaw~%float32 vel~%~%"))
(cl:defmethod roslisp-msg-protocol:message-definition ((type (cl:eql 'hybrid_astar_paths)))
  "Returns full string definition for message of type 'hybrid_astar_paths"
  (cl:format cl:nil "##hybrid_astar_paths~%hybrid_astar_path[] Path~%bool ReachTarget~%int32 path_type  ## 1为正常行驶状态；2为泊车状态~%================================================================================~%MSG: planning_msgs/hybrid_astar_path~%hybrid_astar_path_point[] single_path~%int32 direct~%================================================================================~%MSG: planning_msgs/hybrid_astar_path_point~%float32 x~%float32 y~%float32 yaw~%float32 vel~%~%"))
(cl:defmethod roslisp-msg-protocol:serialization-length ((msg <hybrid_astar_paths>))
  (cl:+ 0
     4 (cl:reduce #'cl:+ (cl:slot-value msg 'Path) :key #'(cl:lambda (ele) (cl:declare (cl:ignorable ele)) (cl:+ (roslisp-msg-protocol:serialization-length ele))))
     1
     4
))
(cl:defmethod roslisp-msg-protocol:ros-message-to-list ((msg <hybrid_astar_paths>))
  "Converts a ROS message object to a list"
  (cl:list 'hybrid_astar_paths
    (cl:cons ':Path (Path msg))
    (cl:cons ':ReachTarget (ReachTarget msg))
    (cl:cons ':path_type (path_type msg))
))

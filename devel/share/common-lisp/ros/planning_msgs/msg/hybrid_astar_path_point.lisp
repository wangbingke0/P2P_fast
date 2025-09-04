; Auto-generated. Do not edit!


(cl:in-package planning_msgs-msg)


;//! \htmlinclude hybrid_astar_path_point.msg.html

(cl:defclass <hybrid_astar_path_point> (roslisp-msg-protocol:ros-message)
  ((x
    :reader x
    :initarg :x
    :type cl:float
    :initform 0.0)
   (y
    :reader y
    :initarg :y
    :type cl:float
    :initform 0.0)
   (yaw
    :reader yaw
    :initarg :yaw
    :type cl:float
    :initform 0.0)
   (vel
    :reader vel
    :initarg :vel
    :type cl:float
    :initform 0.0))
)

(cl:defclass hybrid_astar_path_point (<hybrid_astar_path_point>)
  ())

(cl:defmethod cl:initialize-instance :after ((m <hybrid_astar_path_point>) cl:&rest args)
  (cl:declare (cl:ignorable args))
  (cl:unless (cl:typep m 'hybrid_astar_path_point)
    (roslisp-msg-protocol:msg-deprecation-warning "using old message class name planning_msgs-msg:<hybrid_astar_path_point> is deprecated: use planning_msgs-msg:hybrid_astar_path_point instead.")))

(cl:ensure-generic-function 'x-val :lambda-list '(m))
(cl:defmethod x-val ((m <hybrid_astar_path_point>))
  (roslisp-msg-protocol:msg-deprecation-warning "Using old-style slot reader planning_msgs-msg:x-val is deprecated.  Use planning_msgs-msg:x instead.")
  (x m))

(cl:ensure-generic-function 'y-val :lambda-list '(m))
(cl:defmethod y-val ((m <hybrid_astar_path_point>))
  (roslisp-msg-protocol:msg-deprecation-warning "Using old-style slot reader planning_msgs-msg:y-val is deprecated.  Use planning_msgs-msg:y instead.")
  (y m))

(cl:ensure-generic-function 'yaw-val :lambda-list '(m))
(cl:defmethod yaw-val ((m <hybrid_astar_path_point>))
  (roslisp-msg-protocol:msg-deprecation-warning "Using old-style slot reader planning_msgs-msg:yaw-val is deprecated.  Use planning_msgs-msg:yaw instead.")
  (yaw m))

(cl:ensure-generic-function 'vel-val :lambda-list '(m))
(cl:defmethod vel-val ((m <hybrid_astar_path_point>))
  (roslisp-msg-protocol:msg-deprecation-warning "Using old-style slot reader planning_msgs-msg:vel-val is deprecated.  Use planning_msgs-msg:vel instead.")
  (vel m))
(cl:defmethod roslisp-msg-protocol:serialize ((msg <hybrid_astar_path_point>) ostream)
  "Serializes a message object of type '<hybrid_astar_path_point>"
  (cl:let ((bits (roslisp-utils:encode-single-float-bits (cl:slot-value msg 'x))))
    (cl:write-byte (cl:ldb (cl:byte 8 0) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 8) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 16) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 24) bits) ostream))
  (cl:let ((bits (roslisp-utils:encode-single-float-bits (cl:slot-value msg 'y))))
    (cl:write-byte (cl:ldb (cl:byte 8 0) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 8) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 16) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 24) bits) ostream))
  (cl:let ((bits (roslisp-utils:encode-single-float-bits (cl:slot-value msg 'yaw))))
    (cl:write-byte (cl:ldb (cl:byte 8 0) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 8) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 16) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 24) bits) ostream))
  (cl:let ((bits (roslisp-utils:encode-single-float-bits (cl:slot-value msg 'vel))))
    (cl:write-byte (cl:ldb (cl:byte 8 0) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 8) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 16) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 24) bits) ostream))
)
(cl:defmethod roslisp-msg-protocol:deserialize ((msg <hybrid_astar_path_point>) istream)
  "Deserializes a message object of type '<hybrid_astar_path_point>"
    (cl:let ((bits 0))
      (cl:setf (cl:ldb (cl:byte 8 0) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 8) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 16) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 24) bits) (cl:read-byte istream))
    (cl:setf (cl:slot-value msg 'x) (roslisp-utils:decode-single-float-bits bits)))
    (cl:let ((bits 0))
      (cl:setf (cl:ldb (cl:byte 8 0) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 8) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 16) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 24) bits) (cl:read-byte istream))
    (cl:setf (cl:slot-value msg 'y) (roslisp-utils:decode-single-float-bits bits)))
    (cl:let ((bits 0))
      (cl:setf (cl:ldb (cl:byte 8 0) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 8) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 16) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 24) bits) (cl:read-byte istream))
    (cl:setf (cl:slot-value msg 'yaw) (roslisp-utils:decode-single-float-bits bits)))
    (cl:let ((bits 0))
      (cl:setf (cl:ldb (cl:byte 8 0) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 8) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 16) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 24) bits) (cl:read-byte istream))
    (cl:setf (cl:slot-value msg 'vel) (roslisp-utils:decode-single-float-bits bits)))
  msg
)
(cl:defmethod roslisp-msg-protocol:ros-datatype ((msg (cl:eql '<hybrid_astar_path_point>)))
  "Returns string type for a message object of type '<hybrid_astar_path_point>"
  "planning_msgs/hybrid_astar_path_point")
(cl:defmethod roslisp-msg-protocol:ros-datatype ((msg (cl:eql 'hybrid_astar_path_point)))
  "Returns string type for a message object of type 'hybrid_astar_path_point"
  "planning_msgs/hybrid_astar_path_point")
(cl:defmethod roslisp-msg-protocol:md5sum ((type (cl:eql '<hybrid_astar_path_point>)))
  "Returns md5sum for a message object of type '<hybrid_astar_path_point>"
  "e313becf7de3f75375bbb036104beed2")
(cl:defmethod roslisp-msg-protocol:md5sum ((type (cl:eql 'hybrid_astar_path_point)))
  "Returns md5sum for a message object of type 'hybrid_astar_path_point"
  "e313becf7de3f75375bbb036104beed2")
(cl:defmethod roslisp-msg-protocol:message-definition ((type (cl:eql '<hybrid_astar_path_point>)))
  "Returns full string definition for message of type '<hybrid_astar_path_point>"
  (cl:format cl:nil "float32 x~%float32 y~%float32 yaw~%float32 vel~%~%"))
(cl:defmethod roslisp-msg-protocol:message-definition ((type (cl:eql 'hybrid_astar_path_point)))
  "Returns full string definition for message of type 'hybrid_astar_path_point"
  (cl:format cl:nil "float32 x~%float32 y~%float32 yaw~%float32 vel~%~%"))
(cl:defmethod roslisp-msg-protocol:serialization-length ((msg <hybrid_astar_path_point>))
  (cl:+ 0
     4
     4
     4
     4
))
(cl:defmethod roslisp-msg-protocol:ros-message-to-list ((msg <hybrid_astar_path_point>))
  "Converts a ROS message object to a list"
  (cl:list 'hybrid_astar_path_point
    (cl:cons ':x (x msg))
    (cl:cons ':y (y msg))
    (cl:cons ':yaw (yaw msg))
    (cl:cons ':vel (vel msg))
))

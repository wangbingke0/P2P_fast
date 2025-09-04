;; Auto-generated. Do not edit!


(when (boundp 'planning_msgs::car_info)
  (if (not (find-package "PLANNING_MSGS"))
    (make-package "PLANNING_MSGS"))
  (shadow 'car_info (find-package "PLANNING_MSGS")))
(unless (find-package "PLANNING_MSGS::CAR_INFO")
  (make-package "PLANNING_MSGS::CAR_INFO"))

(in-package "ROS")
;;//! \htmlinclude car_info.msg.html
(if (not (find-package "STD_MSGS"))
  (ros::roseus-add-msgs "std_msgs"))


(defclass planning_msgs::car_info
  :super ros::object
  :slots (_header _x _y _yaw _speedDrietion _speed _turnAngle _yawrate ))

(defmethod planning_msgs::car_info
  (:init
   (&key
    ((:header __header) (instance std_msgs::Header :init))
    ((:x __x) 0.0)
    ((:y __y) 0.0)
    ((:yaw __yaw) 0.0)
    ((:speedDrietion __speedDrietion) 0)
    ((:speed __speed) 0.0)
    ((:turnAngle __turnAngle) 0.0)
    ((:yawrate __yawrate) 0.0)
    )
   (send-super :init)
   (setq _header __header)
   (setq _x (float __x))
   (setq _y (float __y))
   (setq _yaw (float __yaw))
   (setq _speedDrietion (round __speedDrietion))
   (setq _speed (float __speed))
   (setq _turnAngle (float __turnAngle))
   (setq _yawrate (float __yawrate))
   self)
  (:header
   (&rest __header)
   (if (keywordp (car __header))
       (send* _header __header)
     (progn
       (if __header (setq _header (car __header)))
       _header)))
  (:x
   (&optional __x)
   (if __x (setq _x __x)) _x)
  (:y
   (&optional __y)
   (if __y (setq _y __y)) _y)
  (:yaw
   (&optional __yaw)
   (if __yaw (setq _yaw __yaw)) _yaw)
  (:speedDrietion
   (&optional __speedDrietion)
   (if __speedDrietion (setq _speedDrietion __speedDrietion)) _speedDrietion)
  (:speed
   (&optional __speed)
   (if __speed (setq _speed __speed)) _speed)
  (:turnAngle
   (&optional __turnAngle)
   (if __turnAngle (setq _turnAngle __turnAngle)) _turnAngle)
  (:yawrate
   (&optional __yawrate)
   (if __yawrate (setq _yawrate __yawrate)) _yawrate)
  (:serialization-length
   ()
   (+
    ;; std_msgs/Header _header
    (send _header :serialization-length)
    ;; float64 _x
    8
    ;; float64 _y
    8
    ;; float64 _yaw
    8
    ;; int8 _speedDrietion
    1
    ;; float64 _speed
    8
    ;; float64 _turnAngle
    8
    ;; float64 _yawrate
    8
    ))
  (:serialize
   (&optional strm)
   (let ((s (if strm strm
              (make-string-output-stream (send self :serialization-length)))))
     ;; std_msgs/Header _header
       (send _header :serialize s)
     ;; float64 _x
       (sys::poke _x (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _y
       (sys::poke _y (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _yaw
       (sys::poke _yaw (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; int8 _speedDrietion
       (write-byte _speedDrietion s)
     ;; float64 _speed
       (sys::poke _speed (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _turnAngle
       (sys::poke _turnAngle (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _yawrate
       (sys::poke _yawrate (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;;
     (if (null strm) (get-output-stream-string s))))
  (:deserialize
   (buf &optional (ptr- 0))
   ;; std_msgs/Header _header
     (send _header :deserialize buf ptr-) (incf ptr- (send _header :serialization-length))
   ;; float64 _x
     (setq _x (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _y
     (setq _y (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _yaw
     (setq _yaw (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; int8 _speedDrietion
     (setq _speedDrietion (sys::peek buf ptr- :char)) (incf ptr- 1)
     (if (> _speedDrietion 127) (setq _speedDrietion (- _speedDrietion 256)))
   ;; float64 _speed
     (setq _speed (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _turnAngle
     (setq _turnAngle (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _yawrate
     (setq _yawrate (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;;
   self)
  )

(setf (get planning_msgs::car_info :md5sum-) "fd0eb9188dc93a742979b6aab18cfb0d")
(setf (get planning_msgs::car_info :datatype-) "planning_msgs/car_info")
(setf (get planning_msgs::car_info :definition-)
      "Header header
float64 x
float64 y
float64 yaw
int8 speedDrietion
float64 speed
float64 turnAngle
float64 yawrate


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

")



(provide :planning_msgs/car_info "fd0eb9188dc93a742979b6aab18cfb0d")



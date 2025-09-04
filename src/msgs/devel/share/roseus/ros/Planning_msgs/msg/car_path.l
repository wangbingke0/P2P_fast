;; Auto-generated. Do not edit!


(when (boundp 'Planning_msgs::car_path)
  (if (not (find-package "PLANNING_MSGS"))
    (make-package "PLANNING_MSGS"))
  (shadow 'car_path (find-package "PLANNING_MSGS")))
(unless (find-package "PLANNING_MSGS::CAR_PATH")
  (make-package "PLANNING_MSGS::CAR_PATH"))

(in-package "ROS")
;;//! \htmlinclude car_path.msg.html
(if (not (find-package "STD_MSGS"))
  (ros::roseus-add-msgs "std_msgs"))


(defclass Planning_msgs::car_path
  :super ros::object
  :slots (_header _V_straight _V_turn _RunningNormally _points ))

(defmethod Planning_msgs::car_path
  (:init
   (&key
    ((:header __header) (instance std_msgs::Header :init))
    ((:V_straight __V_straight) 0.0)
    ((:V_turn __V_turn) 0.0)
    ((:RunningNormally __RunningNormally) nil)
    ((:points __points) ())
    )
   (send-super :init)
   (setq _header __header)
   (setq _V_straight (float __V_straight))
   (setq _V_turn (float __V_turn))
   (setq _RunningNormally __RunningNormally)
   (setq _points __points)
   self)
  (:header
   (&rest __header)
   (if (keywordp (car __header))
       (send* _header __header)
     (progn
       (if __header (setq _header (car __header)))
       _header)))
  (:V_straight
   (&optional __V_straight)
   (if __V_straight (setq _V_straight __V_straight)) _V_straight)
  (:V_turn
   (&optional __V_turn)
   (if __V_turn (setq _V_turn __V_turn)) _V_turn)
  (:RunningNormally
   (&optional (__RunningNormally :null))
   (if (not (eq __RunningNormally :null)) (setq _RunningNormally __RunningNormally)) _RunningNormally)
  (:points
   (&rest __points)
   (if (keywordp (car __points))
       (send* _points __points)
     (progn
       (if __points (setq _points (car __points)))
       _points)))
  (:serialization-length
   ()
   (+
    ;; std_msgs/Header _header
    (send _header :serialization-length)
    ;; float32 _V_straight
    4
    ;; float32 _V_turn
    4
    ;; bool _RunningNormally
    1
    ;; Planning_msgs/path_point[] _points
    (apply #'+ (send-all _points :serialization-length)) 4
    ))
  (:serialize
   (&optional strm)
   (let ((s (if strm strm
              (make-string-output-stream (send self :serialization-length)))))
     ;; std_msgs/Header _header
       (send _header :serialize s)
     ;; float32 _V_straight
       (sys::poke _V_straight (send s :buffer) (send s :count) :float) (incf (stream-count s) 4)
     ;; float32 _V_turn
       (sys::poke _V_turn (send s :buffer) (send s :count) :float) (incf (stream-count s) 4)
     ;; bool _RunningNormally
       (if _RunningNormally (write-byte -1 s) (write-byte 0 s))
     ;; Planning_msgs/path_point[] _points
     (write-long (length _points) s)
     (dolist (elem _points)
       (send elem :serialize s)
       )
     ;;
     (if (null strm) (get-output-stream-string s))))
  (:deserialize
   (buf &optional (ptr- 0))
   ;; std_msgs/Header _header
     (send _header :deserialize buf ptr-) (incf ptr- (send _header :serialization-length))
   ;; float32 _V_straight
     (setq _V_straight (sys::peek buf ptr- :float)) (incf ptr- 4)
   ;; float32 _V_turn
     (setq _V_turn (sys::peek buf ptr- :float)) (incf ptr- 4)
   ;; bool _RunningNormally
     (setq _RunningNormally (not (= 0 (sys::peek buf ptr- :char)))) (incf ptr- 1)
   ;; Planning_msgs/path_point[] _points
   (let (n)
     (setq n (sys::peek buf ptr- :integer)) (incf ptr- 4)
     (setq _points (let (r) (dotimes (i n) (push (instance Planning_msgs::path_point :init) r)) r))
     (dolist (elem- _points)
     (send elem- :deserialize buf ptr-) (incf ptr- (send elem- :serialization-length))
     ))
   ;;
   self)
  )

(setf (get Planning_msgs::car_path :md5sum-) "7783bceea0d78ae792631a638e777f64")
(setf (get Planning_msgs::car_path :datatype-) "Planning_msgs/car_path")
(setf (get Planning_msgs::car_path :definition-)
      "Header header
float32 V_straight
float32 V_turn
bool RunningNormally
path_point[] points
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
MSG: Planning_msgs/path_point
float32 V_straight
float32 V_turn
int16 flag_turn  ##判断是否是转弯状态
int16 flag_right_turn  ##判断是否是转弯状态
int16 flag_left_turn  ##判断是否是转弯状态
int16 number  ##从0开始
float32 x
float32 y
float32 yaw
float32 theta
float32 vel
float32 s
float32 l
float32 ds
float32 absolute_s ##相对原点对应的s
float32 relative_s ##相对点对应的s
float32 kappa ##曲率
point tor ##法向量
point nor ##切向量
================================================================================
MSG: Planning_msgs/point
float32 x
float32 y
")



(provide :Planning_msgs/car_path "7783bceea0d78ae792631a638e777f64")



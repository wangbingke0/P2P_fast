;; Auto-generated. Do not edit!


(when (boundp 'Planning_msgs::path_point)
  (if (not (find-package "PLANNING_MSGS"))
    (make-package "PLANNING_MSGS"))
  (shadow 'path_point (find-package "PLANNING_MSGS")))
(unless (find-package "PLANNING_MSGS::PATH_POINT")
  (make-package "PLANNING_MSGS::PATH_POINT"))

(in-package "ROS")
;;//! \htmlinclude path_point.msg.html


(defclass Planning_msgs::path_point
  :super ros::object
  :slots (_V_straight _V_turn _flag_turn _flag_right_turn _flag_left_turn _number _x _y _yaw _theta _vel _s _l _ds _absolute_s _relative_s _kappa _tor _nor ))

(defmethod Planning_msgs::path_point
  (:init
   (&key
    ((:V_straight __V_straight) 0.0)
    ((:V_turn __V_turn) 0.0)
    ((:flag_turn __flag_turn) 0)
    ((:flag_right_turn __flag_right_turn) 0)
    ((:flag_left_turn __flag_left_turn) 0)
    ((:number __number) 0)
    ((:x __x) 0.0)
    ((:y __y) 0.0)
    ((:yaw __yaw) 0.0)
    ((:theta __theta) 0.0)
    ((:vel __vel) 0.0)
    ((:s __s) 0.0)
    ((:l __l) 0.0)
    ((:ds __ds) 0.0)
    ((:absolute_s __absolute_s) 0.0)
    ((:relative_s __relative_s) 0.0)
    ((:kappa __kappa) 0.0)
    ((:tor __tor) (instance Planning_msgs::point :init))
    ((:nor __nor) (instance Planning_msgs::point :init))
    )
   (send-super :init)
   (setq _V_straight (float __V_straight))
   (setq _V_turn (float __V_turn))
   (setq _flag_turn (round __flag_turn))
   (setq _flag_right_turn (round __flag_right_turn))
   (setq _flag_left_turn (round __flag_left_turn))
   (setq _number (round __number))
   (setq _x (float __x))
   (setq _y (float __y))
   (setq _yaw (float __yaw))
   (setq _theta (float __theta))
   (setq _vel (float __vel))
   (setq _s (float __s))
   (setq _l (float __l))
   (setq _ds (float __ds))
   (setq _absolute_s (float __absolute_s))
   (setq _relative_s (float __relative_s))
   (setq _kappa (float __kappa))
   (setq _tor __tor)
   (setq _nor __nor)
   self)
  (:V_straight
   (&optional __V_straight)
   (if __V_straight (setq _V_straight __V_straight)) _V_straight)
  (:V_turn
   (&optional __V_turn)
   (if __V_turn (setq _V_turn __V_turn)) _V_turn)
  (:flag_turn
   (&optional __flag_turn)
   (if __flag_turn (setq _flag_turn __flag_turn)) _flag_turn)
  (:flag_right_turn
   (&optional __flag_right_turn)
   (if __flag_right_turn (setq _flag_right_turn __flag_right_turn)) _flag_right_turn)
  (:flag_left_turn
   (&optional __flag_left_turn)
   (if __flag_left_turn (setq _flag_left_turn __flag_left_turn)) _flag_left_turn)
  (:number
   (&optional __number)
   (if __number (setq _number __number)) _number)
  (:x
   (&optional __x)
   (if __x (setq _x __x)) _x)
  (:y
   (&optional __y)
   (if __y (setq _y __y)) _y)
  (:yaw
   (&optional __yaw)
   (if __yaw (setq _yaw __yaw)) _yaw)
  (:theta
   (&optional __theta)
   (if __theta (setq _theta __theta)) _theta)
  (:vel
   (&optional __vel)
   (if __vel (setq _vel __vel)) _vel)
  (:s
   (&optional __s)
   (if __s (setq _s __s)) _s)
  (:l
   (&optional __l)
   (if __l (setq _l __l)) _l)
  (:ds
   (&optional __ds)
   (if __ds (setq _ds __ds)) _ds)
  (:absolute_s
   (&optional __absolute_s)
   (if __absolute_s (setq _absolute_s __absolute_s)) _absolute_s)
  (:relative_s
   (&optional __relative_s)
   (if __relative_s (setq _relative_s __relative_s)) _relative_s)
  (:kappa
   (&optional __kappa)
   (if __kappa (setq _kappa __kappa)) _kappa)
  (:tor
   (&rest __tor)
   (if (keywordp (car __tor))
       (send* _tor __tor)
     (progn
       (if __tor (setq _tor (car __tor)))
       _tor)))
  (:nor
   (&rest __nor)
   (if (keywordp (car __nor))
       (send* _nor __nor)
     (progn
       (if __nor (setq _nor (car __nor)))
       _nor)))
  (:serialization-length
   ()
   (+
    ;; float32 _V_straight
    4
    ;; float32 _V_turn
    4
    ;; int16 _flag_turn
    2
    ;; int16 _flag_right_turn
    2
    ;; int16 _flag_left_turn
    2
    ;; int16 _number
    2
    ;; float32 _x
    4
    ;; float32 _y
    4
    ;; float32 _yaw
    4
    ;; float32 _theta
    4
    ;; float32 _vel
    4
    ;; float32 _s
    4
    ;; float32 _l
    4
    ;; float32 _ds
    4
    ;; float32 _absolute_s
    4
    ;; float32 _relative_s
    4
    ;; float32 _kappa
    4
    ;; Planning_msgs/point _tor
    (send _tor :serialization-length)
    ;; Planning_msgs/point _nor
    (send _nor :serialization-length)
    ))
  (:serialize
   (&optional strm)
   (let ((s (if strm strm
              (make-string-output-stream (send self :serialization-length)))))
     ;; float32 _V_straight
       (sys::poke _V_straight (send s :buffer) (send s :count) :float) (incf (stream-count s) 4)
     ;; float32 _V_turn
       (sys::poke _V_turn (send s :buffer) (send s :count) :float) (incf (stream-count s) 4)
     ;; int16 _flag_turn
       (write-word _flag_turn s)
     ;; int16 _flag_right_turn
       (write-word _flag_right_turn s)
     ;; int16 _flag_left_turn
       (write-word _flag_left_turn s)
     ;; int16 _number
       (write-word _number s)
     ;; float32 _x
       (sys::poke _x (send s :buffer) (send s :count) :float) (incf (stream-count s) 4)
     ;; float32 _y
       (sys::poke _y (send s :buffer) (send s :count) :float) (incf (stream-count s) 4)
     ;; float32 _yaw
       (sys::poke _yaw (send s :buffer) (send s :count) :float) (incf (stream-count s) 4)
     ;; float32 _theta
       (sys::poke _theta (send s :buffer) (send s :count) :float) (incf (stream-count s) 4)
     ;; float32 _vel
       (sys::poke _vel (send s :buffer) (send s :count) :float) (incf (stream-count s) 4)
     ;; float32 _s
       (sys::poke _s (send s :buffer) (send s :count) :float) (incf (stream-count s) 4)
     ;; float32 _l
       (sys::poke _l (send s :buffer) (send s :count) :float) (incf (stream-count s) 4)
     ;; float32 _ds
       (sys::poke _ds (send s :buffer) (send s :count) :float) (incf (stream-count s) 4)
     ;; float32 _absolute_s
       (sys::poke _absolute_s (send s :buffer) (send s :count) :float) (incf (stream-count s) 4)
     ;; float32 _relative_s
       (sys::poke _relative_s (send s :buffer) (send s :count) :float) (incf (stream-count s) 4)
     ;; float32 _kappa
       (sys::poke _kappa (send s :buffer) (send s :count) :float) (incf (stream-count s) 4)
     ;; Planning_msgs/point _tor
       (send _tor :serialize s)
     ;; Planning_msgs/point _nor
       (send _nor :serialize s)
     ;;
     (if (null strm) (get-output-stream-string s))))
  (:deserialize
   (buf &optional (ptr- 0))
   ;; float32 _V_straight
     (setq _V_straight (sys::peek buf ptr- :float)) (incf ptr- 4)
   ;; float32 _V_turn
     (setq _V_turn (sys::peek buf ptr- :float)) (incf ptr- 4)
   ;; int16 _flag_turn
     (setq _flag_turn (sys::peek buf ptr- :short)) (incf ptr- 2)
   ;; int16 _flag_right_turn
     (setq _flag_right_turn (sys::peek buf ptr- :short)) (incf ptr- 2)
   ;; int16 _flag_left_turn
     (setq _flag_left_turn (sys::peek buf ptr- :short)) (incf ptr- 2)
   ;; int16 _number
     (setq _number (sys::peek buf ptr- :short)) (incf ptr- 2)
   ;; float32 _x
     (setq _x (sys::peek buf ptr- :float)) (incf ptr- 4)
   ;; float32 _y
     (setq _y (sys::peek buf ptr- :float)) (incf ptr- 4)
   ;; float32 _yaw
     (setq _yaw (sys::peek buf ptr- :float)) (incf ptr- 4)
   ;; float32 _theta
     (setq _theta (sys::peek buf ptr- :float)) (incf ptr- 4)
   ;; float32 _vel
     (setq _vel (sys::peek buf ptr- :float)) (incf ptr- 4)
   ;; float32 _s
     (setq _s (sys::peek buf ptr- :float)) (incf ptr- 4)
   ;; float32 _l
     (setq _l (sys::peek buf ptr- :float)) (incf ptr- 4)
   ;; float32 _ds
     (setq _ds (sys::peek buf ptr- :float)) (incf ptr- 4)
   ;; float32 _absolute_s
     (setq _absolute_s (sys::peek buf ptr- :float)) (incf ptr- 4)
   ;; float32 _relative_s
     (setq _relative_s (sys::peek buf ptr- :float)) (incf ptr- 4)
   ;; float32 _kappa
     (setq _kappa (sys::peek buf ptr- :float)) (incf ptr- 4)
   ;; Planning_msgs/point _tor
     (send _tor :deserialize buf ptr-) (incf ptr- (send _tor :serialization-length))
   ;; Planning_msgs/point _nor
     (send _nor :deserialize buf ptr-) (incf ptr- (send _nor :serialization-length))
   ;;
   self)
  )

(setf (get Planning_msgs::path_point :md5sum-) "930497949546493a5518aaa6da3f05a7")
(setf (get Planning_msgs::path_point :datatype-) "Planning_msgs/path_point")
(setf (get Planning_msgs::path_point :definition-)
      "float32 V_straight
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



(provide :Planning_msgs/path_point "930497949546493a5518aaa6da3f05a7")



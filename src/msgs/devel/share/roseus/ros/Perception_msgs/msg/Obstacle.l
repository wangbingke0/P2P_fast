;; Auto-generated. Do not edit!


(when (boundp 'Perception_msgs::Obstacle)
  (if (not (find-package "PERCEPTION_MSGS"))
    (make-package "PERCEPTION_MSGS"))
  (shadow 'Obstacle (find-package "PERCEPTION_MSGS")))
(unless (find-package "PERCEPTION_MSGS::OBSTACLE")
  (make-package "PERCEPTION_MSGS::OBSTACLE"))

(in-package "ROS")
;;//! \htmlinclude Obstacle.msg.html


(defclass Perception_msgs::Obstacle
  :super ros::object
  :slots (_number _max_x _min_x _max_y _min_y _max_s _max_l _min_s _min_l _max_length _x _y _s _l _s_vel _l_vel _x_vel _y_vel _index_s_min _index_s_max _speed_plan_t_in _speed_plan_t_out _speed_plan_s_in _speed_plan_s_out _bounding_boxs _vel _is_left_avoid _is_consider _is_dynamic_obs ))

(defmethod Perception_msgs::Obstacle
  (:init
   (&key
    ((:number __number) 0)
    ((:max_x __max_x) 0.0)
    ((:min_x __min_x) 0.0)
    ((:max_y __max_y) 0.0)
    ((:min_y __min_y) 0.0)
    ((:max_s __max_s) 0.0)
    ((:max_l __max_l) 0.0)
    ((:min_s __min_s) 0.0)
    ((:min_l __min_l) 0.0)
    ((:max_length __max_length) 0.0)
    ((:x __x) 0.0)
    ((:y __y) 0.0)
    ((:s __s) 0.0)
    ((:l __l) 0.0)
    ((:s_vel __s_vel) 0.0)
    ((:l_vel __l_vel) 0.0)
    ((:x_vel __x_vel) 0.0)
    ((:y_vel __y_vel) 0.0)
    ((:index_s_min __index_s_min) 0)
    ((:index_s_max __index_s_max) 0)
    ((:speed_plan_t_in __speed_plan_t_in) 0.0)
    ((:speed_plan_t_out __speed_plan_t_out) 0.0)
    ((:speed_plan_s_in __speed_plan_s_in) 0.0)
    ((:speed_plan_s_out __speed_plan_s_out) 0.0)
    ((:bounding_boxs __bounding_boxs) (let (r) (dotimes (i 8) (push (instance Perception_msgs::Point3d :init) r)) r))
    ((:vel __vel) (instance Perception_msgs::Point3d :init))
    ((:is_left_avoid __is_left_avoid) nil)
    ((:is_consider __is_consider) nil)
    ((:is_dynamic_obs __is_dynamic_obs) nil)
    )
   (send-super :init)
   (setq _number (round __number))
   (setq _max_x (float __max_x))
   (setq _min_x (float __min_x))
   (setq _max_y (float __max_y))
   (setq _min_y (float __min_y))
   (setq _max_s (float __max_s))
   (setq _max_l (float __max_l))
   (setq _min_s (float __min_s))
   (setq _min_l (float __min_l))
   (setq _max_length (float __max_length))
   (setq _x (float __x))
   (setq _y (float __y))
   (setq _s (float __s))
   (setq _l (float __l))
   (setq _s_vel (float __s_vel))
   (setq _l_vel (float __l_vel))
   (setq _x_vel (float __x_vel))
   (setq _y_vel (float __y_vel))
   (setq _index_s_min (round __index_s_min))
   (setq _index_s_max (round __index_s_max))
   (setq _speed_plan_t_in (float __speed_plan_t_in))
   (setq _speed_plan_t_out (float __speed_plan_t_out))
   (setq _speed_plan_s_in (float __speed_plan_s_in))
   (setq _speed_plan_s_out (float __speed_plan_s_out))
   (setq _bounding_boxs __bounding_boxs)
   (setq _vel __vel)
   (setq _is_left_avoid __is_left_avoid)
   (setq _is_consider __is_consider)
   (setq _is_dynamic_obs __is_dynamic_obs)
   self)
  (:number
   (&optional __number)
   (if __number (setq _number __number)) _number)
  (:max_x
   (&optional __max_x)
   (if __max_x (setq _max_x __max_x)) _max_x)
  (:min_x
   (&optional __min_x)
   (if __min_x (setq _min_x __min_x)) _min_x)
  (:max_y
   (&optional __max_y)
   (if __max_y (setq _max_y __max_y)) _max_y)
  (:min_y
   (&optional __min_y)
   (if __min_y (setq _min_y __min_y)) _min_y)
  (:max_s
   (&optional __max_s)
   (if __max_s (setq _max_s __max_s)) _max_s)
  (:max_l
   (&optional __max_l)
   (if __max_l (setq _max_l __max_l)) _max_l)
  (:min_s
   (&optional __min_s)
   (if __min_s (setq _min_s __min_s)) _min_s)
  (:min_l
   (&optional __min_l)
   (if __min_l (setq _min_l __min_l)) _min_l)
  (:max_length
   (&optional __max_length)
   (if __max_length (setq _max_length __max_length)) _max_length)
  (:x
   (&optional __x)
   (if __x (setq _x __x)) _x)
  (:y
   (&optional __y)
   (if __y (setq _y __y)) _y)
  (:s
   (&optional __s)
   (if __s (setq _s __s)) _s)
  (:l
   (&optional __l)
   (if __l (setq _l __l)) _l)
  (:s_vel
   (&optional __s_vel)
   (if __s_vel (setq _s_vel __s_vel)) _s_vel)
  (:l_vel
   (&optional __l_vel)
   (if __l_vel (setq _l_vel __l_vel)) _l_vel)
  (:x_vel
   (&optional __x_vel)
   (if __x_vel (setq _x_vel __x_vel)) _x_vel)
  (:y_vel
   (&optional __y_vel)
   (if __y_vel (setq _y_vel __y_vel)) _y_vel)
  (:index_s_min
   (&optional __index_s_min)
   (if __index_s_min (setq _index_s_min __index_s_min)) _index_s_min)
  (:index_s_max
   (&optional __index_s_max)
   (if __index_s_max (setq _index_s_max __index_s_max)) _index_s_max)
  (:speed_plan_t_in
   (&optional __speed_plan_t_in)
   (if __speed_plan_t_in (setq _speed_plan_t_in __speed_plan_t_in)) _speed_plan_t_in)
  (:speed_plan_t_out
   (&optional __speed_plan_t_out)
   (if __speed_plan_t_out (setq _speed_plan_t_out __speed_plan_t_out)) _speed_plan_t_out)
  (:speed_plan_s_in
   (&optional __speed_plan_s_in)
   (if __speed_plan_s_in (setq _speed_plan_s_in __speed_plan_s_in)) _speed_plan_s_in)
  (:speed_plan_s_out
   (&optional __speed_plan_s_out)
   (if __speed_plan_s_out (setq _speed_plan_s_out __speed_plan_s_out)) _speed_plan_s_out)
  (:bounding_boxs
   (&rest __bounding_boxs)
   (if (keywordp (car __bounding_boxs))
       (send* _bounding_boxs __bounding_boxs)
     (progn
       (if __bounding_boxs (setq _bounding_boxs (car __bounding_boxs)))
       _bounding_boxs)))
  (:vel
   (&rest __vel)
   (if (keywordp (car __vel))
       (send* _vel __vel)
     (progn
       (if __vel (setq _vel (car __vel)))
       _vel)))
  (:is_left_avoid
   (&optional (__is_left_avoid :null))
   (if (not (eq __is_left_avoid :null)) (setq _is_left_avoid __is_left_avoid)) _is_left_avoid)
  (:is_consider
   (&optional (__is_consider :null))
   (if (not (eq __is_consider :null)) (setq _is_consider __is_consider)) _is_consider)
  (:is_dynamic_obs
   (&optional (__is_dynamic_obs :null))
   (if (not (eq __is_dynamic_obs :null)) (setq _is_dynamic_obs __is_dynamic_obs)) _is_dynamic_obs)
  (:serialization-length
   ()
   (+
    ;; int32 _number
    4
    ;; float64 _max_x
    8
    ;; float64 _min_x
    8
    ;; float64 _max_y
    8
    ;; float64 _min_y
    8
    ;; float64 _max_s
    8
    ;; float64 _max_l
    8
    ;; float64 _min_s
    8
    ;; float64 _min_l
    8
    ;; float64 _max_length
    8
    ;; float64 _x
    8
    ;; float64 _y
    8
    ;; float64 _s
    8
    ;; float64 _l
    8
    ;; float64 _s_vel
    8
    ;; float64 _l_vel
    8
    ;; float64 _x_vel
    8
    ;; float64 _y_vel
    8
    ;; int32 _index_s_min
    4
    ;; int32 _index_s_max
    4
    ;; float64 _speed_plan_t_in
    8
    ;; float64 _speed_plan_t_out
    8
    ;; float64 _speed_plan_s_in
    8
    ;; float64 _speed_plan_s_out
    8
    ;; Perception_msgs/Point3d[8] _bounding_boxs
    (apply #'+ (send-all _bounding_boxs :serialization-length))
    ;; Perception_msgs/Point3d _vel
    (send _vel :serialization-length)
    ;; bool _is_left_avoid
    1
    ;; bool _is_consider
    1
    ;; bool _is_dynamic_obs
    1
    ))
  (:serialize
   (&optional strm)
   (let ((s (if strm strm
              (make-string-output-stream (send self :serialization-length)))))
     ;; int32 _number
       (write-long _number s)
     ;; float64 _max_x
       (sys::poke _max_x (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _min_x
       (sys::poke _min_x (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _max_y
       (sys::poke _max_y (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _min_y
       (sys::poke _min_y (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _max_s
       (sys::poke _max_s (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _max_l
       (sys::poke _max_l (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _min_s
       (sys::poke _min_s (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _min_l
       (sys::poke _min_l (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _max_length
       (sys::poke _max_length (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _x
       (sys::poke _x (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _y
       (sys::poke _y (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _s
       (sys::poke _s (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _l
       (sys::poke _l (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _s_vel
       (sys::poke _s_vel (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _l_vel
       (sys::poke _l_vel (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _x_vel
       (sys::poke _x_vel (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _y_vel
       (sys::poke _y_vel (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; int32 _index_s_min
       (write-long _index_s_min s)
     ;; int32 _index_s_max
       (write-long _index_s_max s)
     ;; float64 _speed_plan_t_in
       (sys::poke _speed_plan_t_in (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _speed_plan_t_out
       (sys::poke _speed_plan_t_out (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _speed_plan_s_in
       (sys::poke _speed_plan_s_in (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _speed_plan_s_out
       (sys::poke _speed_plan_s_out (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; Perception_msgs/Point3d[8] _bounding_boxs
     (dolist (elem _bounding_boxs)
       (send elem :serialize s)
       )
     ;; Perception_msgs/Point3d _vel
       (send _vel :serialize s)
     ;; bool _is_left_avoid
       (if _is_left_avoid (write-byte -1 s) (write-byte 0 s))
     ;; bool _is_consider
       (if _is_consider (write-byte -1 s) (write-byte 0 s))
     ;; bool _is_dynamic_obs
       (if _is_dynamic_obs (write-byte -1 s) (write-byte 0 s))
     ;;
     (if (null strm) (get-output-stream-string s))))
  (:deserialize
   (buf &optional (ptr- 0))
   ;; int32 _number
     (setq _number (sys::peek buf ptr- :integer)) (incf ptr- 4)
   ;; float64 _max_x
     (setq _max_x (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _min_x
     (setq _min_x (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _max_y
     (setq _max_y (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _min_y
     (setq _min_y (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _max_s
     (setq _max_s (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _max_l
     (setq _max_l (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _min_s
     (setq _min_s (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _min_l
     (setq _min_l (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _max_length
     (setq _max_length (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _x
     (setq _x (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _y
     (setq _y (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _s
     (setq _s (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _l
     (setq _l (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _s_vel
     (setq _s_vel (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _l_vel
     (setq _l_vel (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _x_vel
     (setq _x_vel (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _y_vel
     (setq _y_vel (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; int32 _index_s_min
     (setq _index_s_min (sys::peek buf ptr- :integer)) (incf ptr- 4)
   ;; int32 _index_s_max
     (setq _index_s_max (sys::peek buf ptr- :integer)) (incf ptr- 4)
   ;; float64 _speed_plan_t_in
     (setq _speed_plan_t_in (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _speed_plan_t_out
     (setq _speed_plan_t_out (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _speed_plan_s_in
     (setq _speed_plan_s_in (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _speed_plan_s_out
     (setq _speed_plan_s_out (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; Perception_msgs/Point3d[8] _bounding_boxs
   (dotimes (i 8)
     (send (elt _bounding_boxs i) :deserialize buf ptr-) (incf ptr- (send (elt _bounding_boxs i) :serialization-length))
     )
   ;; Perception_msgs/Point3d _vel
     (send _vel :deserialize buf ptr-) (incf ptr- (send _vel :serialization-length))
   ;; bool _is_left_avoid
     (setq _is_left_avoid (not (= 0 (sys::peek buf ptr- :char)))) (incf ptr- 1)
   ;; bool _is_consider
     (setq _is_consider (not (= 0 (sys::peek buf ptr- :char)))) (incf ptr- 1)
   ;; bool _is_dynamic_obs
     (setq _is_dynamic_obs (not (= 0 (sys::peek buf ptr- :char)))) (incf ptr- 1)
   ;;
   self)
  )

(setf (get Perception_msgs::Obstacle :md5sum-) "1e3caef489eb0dbc6fc902f922e1e492")
(setf (get Perception_msgs::Obstacle :datatype-) "Perception_msgs/Obstacle")
(setf (get Perception_msgs::Obstacle :definition-)
      "int32 number 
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
MSG: Perception_msgs/Point3d
float32 x
float32 y
float32 z
")



(provide :Perception_msgs/Obstacle "1e3caef489eb0dbc6fc902f922e1e492")



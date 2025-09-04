;; Auto-generated. Do not edit!


(when (boundp 'planning_msgs::hybrid_astar_path_point)
  (if (not (find-package "PLANNING_MSGS"))
    (make-package "PLANNING_MSGS"))
  (shadow 'hybrid_astar_path_point (find-package "PLANNING_MSGS")))
(unless (find-package "PLANNING_MSGS::HYBRID_ASTAR_PATH_POINT")
  (make-package "PLANNING_MSGS::HYBRID_ASTAR_PATH_POINT"))

(in-package "ROS")
;;//! \htmlinclude hybrid_astar_path_point.msg.html


(defclass planning_msgs::hybrid_astar_path_point
  :super ros::object
  :slots (_x _y _yaw _vel ))

(defmethod planning_msgs::hybrid_astar_path_point
  (:init
   (&key
    ((:x __x) 0.0)
    ((:y __y) 0.0)
    ((:yaw __yaw) 0.0)
    ((:vel __vel) 0.0)
    )
   (send-super :init)
   (setq _x (float __x))
   (setq _y (float __y))
   (setq _yaw (float __yaw))
   (setq _vel (float __vel))
   self)
  (:x
   (&optional __x)
   (if __x (setq _x __x)) _x)
  (:y
   (&optional __y)
   (if __y (setq _y __y)) _y)
  (:yaw
   (&optional __yaw)
   (if __yaw (setq _yaw __yaw)) _yaw)
  (:vel
   (&optional __vel)
   (if __vel (setq _vel __vel)) _vel)
  (:serialization-length
   ()
   (+
    ;; float32 _x
    4
    ;; float32 _y
    4
    ;; float32 _yaw
    4
    ;; float32 _vel
    4
    ))
  (:serialize
   (&optional strm)
   (let ((s (if strm strm
              (make-string-output-stream (send self :serialization-length)))))
     ;; float32 _x
       (sys::poke _x (send s :buffer) (send s :count) :float) (incf (stream-count s) 4)
     ;; float32 _y
       (sys::poke _y (send s :buffer) (send s :count) :float) (incf (stream-count s) 4)
     ;; float32 _yaw
       (sys::poke _yaw (send s :buffer) (send s :count) :float) (incf (stream-count s) 4)
     ;; float32 _vel
       (sys::poke _vel (send s :buffer) (send s :count) :float) (incf (stream-count s) 4)
     ;;
     (if (null strm) (get-output-stream-string s))))
  (:deserialize
   (buf &optional (ptr- 0))
   ;; float32 _x
     (setq _x (sys::peek buf ptr- :float)) (incf ptr- 4)
   ;; float32 _y
     (setq _y (sys::peek buf ptr- :float)) (incf ptr- 4)
   ;; float32 _yaw
     (setq _yaw (sys::peek buf ptr- :float)) (incf ptr- 4)
   ;; float32 _vel
     (setq _vel (sys::peek buf ptr- :float)) (incf ptr- 4)
   ;;
   self)
  )

(setf (get planning_msgs::hybrid_astar_path_point :md5sum-) "e313becf7de3f75375bbb036104beed2")
(setf (get planning_msgs::hybrid_astar_path_point :datatype-) "planning_msgs/hybrid_astar_path_point")
(setf (get planning_msgs::hybrid_astar_path_point :definition-)
      "float32 x
float32 y
float32 yaw
float32 vel
")



(provide :planning_msgs/hybrid_astar_path_point "e313becf7de3f75375bbb036104beed2")



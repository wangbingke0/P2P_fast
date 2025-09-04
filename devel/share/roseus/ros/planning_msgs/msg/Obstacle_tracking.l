;; Auto-generated. Do not edit!


(when (boundp 'planning_msgs::Obstacle_tracking)
  (if (not (find-package "PLANNING_MSGS"))
    (make-package "PLANNING_MSGS"))
  (shadow 'Obstacle_tracking (find-package "PLANNING_MSGS")))
(unless (find-package "PLANNING_MSGS::OBSTACLE_TRACKING")
  (make-package "PLANNING_MSGS::OBSTACLE_TRACKING"))

(in-package "ROS")
;;//! \htmlinclude Obstacle_tracking.msg.html


(defclass planning_msgs::Obstacle_tracking
  :super ros::object
  :slots (_x1 _y1 _x2 _y2 _x3 _y3 _x4 _y4 _maxZ ))

(defmethod planning_msgs::Obstacle_tracking
  (:init
   (&key
    ((:x1 __x1) 0.0)
    ((:y1 __y1) 0.0)
    ((:x2 __x2) 0.0)
    ((:y2 __y2) 0.0)
    ((:x3 __x3) 0.0)
    ((:y3 __y3) 0.0)
    ((:x4 __x4) 0.0)
    ((:y4 __y4) 0.0)
    ((:maxZ __maxZ) 0.0)
    )
   (send-super :init)
   (setq _x1 (float __x1))
   (setq _y1 (float __y1))
   (setq _x2 (float __x2))
   (setq _y2 (float __y2))
   (setq _x3 (float __x3))
   (setq _y3 (float __y3))
   (setq _x4 (float __x4))
   (setq _y4 (float __y4))
   (setq _maxZ (float __maxZ))
   self)
  (:x1
   (&optional __x1)
   (if __x1 (setq _x1 __x1)) _x1)
  (:y1
   (&optional __y1)
   (if __y1 (setq _y1 __y1)) _y1)
  (:x2
   (&optional __x2)
   (if __x2 (setq _x2 __x2)) _x2)
  (:y2
   (&optional __y2)
   (if __y2 (setq _y2 __y2)) _y2)
  (:x3
   (&optional __x3)
   (if __x3 (setq _x3 __x3)) _x3)
  (:y3
   (&optional __y3)
   (if __y3 (setq _y3 __y3)) _y3)
  (:x4
   (&optional __x4)
   (if __x4 (setq _x4 __x4)) _x4)
  (:y4
   (&optional __y4)
   (if __y4 (setq _y4 __y4)) _y4)
  (:maxZ
   (&optional __maxZ)
   (if __maxZ (setq _maxZ __maxZ)) _maxZ)
  (:serialization-length
   ()
   (+
    ;; float64 _x1
    8
    ;; float64 _y1
    8
    ;; float64 _x2
    8
    ;; float64 _y2
    8
    ;; float64 _x3
    8
    ;; float64 _y3
    8
    ;; float64 _x4
    8
    ;; float64 _y4
    8
    ;; float64 _maxZ
    8
    ))
  (:serialize
   (&optional strm)
   (let ((s (if strm strm
              (make-string-output-stream (send self :serialization-length)))))
     ;; float64 _x1
       (sys::poke _x1 (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _y1
       (sys::poke _y1 (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _x2
       (sys::poke _x2 (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _y2
       (sys::poke _y2 (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _x3
       (sys::poke _x3 (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _y3
       (sys::poke _y3 (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _x4
       (sys::poke _x4 (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _y4
       (sys::poke _y4 (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _maxZ
       (sys::poke _maxZ (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;;
     (if (null strm) (get-output-stream-string s))))
  (:deserialize
   (buf &optional (ptr- 0))
   ;; float64 _x1
     (setq _x1 (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _y1
     (setq _y1 (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _x2
     (setq _x2 (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _y2
     (setq _y2 (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _x3
     (setq _x3 (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _y3
     (setq _y3 (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _x4
     (setq _x4 (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _y4
     (setq _y4 (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _maxZ
     (setq _maxZ (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;;
   self)
  )

(setf (get planning_msgs::Obstacle_tracking :md5sum-) "757814a0eafe53c58408706f6f00dcea")
(setf (get planning_msgs::Obstacle_tracking :datatype-) "planning_msgs/Obstacle_tracking")
(setf (get planning_msgs::Obstacle_tracking :definition-)
      "float64 x1
float64 y1
float64 x2
float64 y2
float64 x3
float64 y3
float64 x4
float64 y4
float64 maxZ

")



(provide :planning_msgs/Obstacle_tracking "757814a0eafe53c58408706f6f00dcea")



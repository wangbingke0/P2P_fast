;; Auto-generated. Do not edit!


(when (boundp 'planning_msgs::ObstacleList_tracking)
  (if (not (find-package "PLANNING_MSGS"))
    (make-package "PLANNING_MSGS"))
  (shadow 'ObstacleList_tracking (find-package "PLANNING_MSGS")))
(unless (find-package "PLANNING_MSGS::OBSTACLELIST_TRACKING")
  (make-package "PLANNING_MSGS::OBSTACLELIST_TRACKING"))

(in-package "ROS")
;;//! \htmlinclude ObstacleList_tracking.msg.html
(if (not (find-package "STD_MSGS"))
  (ros::roseus-add-msgs "std_msgs"))


(defclass planning_msgs::ObstacleList_tracking
  :super ros::object
  :slots (_header _num _obstacle ))

(defmethod planning_msgs::ObstacleList_tracking
  (:init
   (&key
    ((:header __header) (instance std_msgs::Header :init))
    ((:num __num) 0)
    ((:obstacle __obstacle) ())
    )
   (send-super :init)
   (setq _header __header)
   (setq _num (round __num))
   (setq _obstacle __obstacle)
   self)
  (:header
   (&rest __header)
   (if (keywordp (car __header))
       (send* _header __header)
     (progn
       (if __header (setq _header (car __header)))
       _header)))
  (:num
   (&optional __num)
   (if __num (setq _num __num)) _num)
  (:obstacle
   (&rest __obstacle)
   (if (keywordp (car __obstacle))
       (send* _obstacle __obstacle)
     (progn
       (if __obstacle (setq _obstacle (car __obstacle)))
       _obstacle)))
  (:serialization-length
   ()
   (+
    ;; std_msgs/Header _header
    (send _header :serialization-length)
    ;; uint32 _num
    4
    ;; planning_msgs/Obstacle_tracking[] _obstacle
    (apply #'+ (send-all _obstacle :serialization-length)) 4
    ))
  (:serialize
   (&optional strm)
   (let ((s (if strm strm
              (make-string-output-stream (send self :serialization-length)))))
     ;; std_msgs/Header _header
       (send _header :serialize s)
     ;; uint32 _num
       (write-long _num s)
     ;; planning_msgs/Obstacle_tracking[] _obstacle
     (write-long (length _obstacle) s)
     (dolist (elem _obstacle)
       (send elem :serialize s)
       )
     ;;
     (if (null strm) (get-output-stream-string s))))
  (:deserialize
   (buf &optional (ptr- 0))
   ;; std_msgs/Header _header
     (send _header :deserialize buf ptr-) (incf ptr- (send _header :serialization-length))
   ;; uint32 _num
     (setq _num (sys::peek buf ptr- :integer)) (incf ptr- 4)
   ;; planning_msgs/Obstacle_tracking[] _obstacle
   (let (n)
     (setq n (sys::peek buf ptr- :integer)) (incf ptr- 4)
     (setq _obstacle (let (r) (dotimes (i n) (push (instance planning_msgs::Obstacle_tracking :init) r)) r))
     (dolist (elem- _obstacle)
     (send elem- :deserialize buf ptr-) (incf ptr- (send elem- :serialization-length))
     ))
   ;;
   self)
  )

(setf (get planning_msgs::ObstacleList_tracking :md5sum-) "08ec99e5e11400c3305b1791bf95166d")
(setf (get planning_msgs::ObstacleList_tracking :datatype-) "planning_msgs/ObstacleList_tracking")
(setf (get planning_msgs::ObstacleList_tracking :definition-)
      "Header header
uint32  num
Obstacle_tracking[] obstacle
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
MSG: planning_msgs/Obstacle_tracking
float64 x1
float64 y1
float64 x2
float64 y2
float64 x3
float64 y3
float64 x4
float64 y4
float64 maxZ

")



(provide :planning_msgs/ObstacleList_tracking "08ec99e5e11400c3305b1791bf95166d")



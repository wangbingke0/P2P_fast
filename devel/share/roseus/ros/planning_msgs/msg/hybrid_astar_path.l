;; Auto-generated. Do not edit!


(when (boundp 'planning_msgs::hybrid_astar_path)
  (if (not (find-package "PLANNING_MSGS"))
    (make-package "PLANNING_MSGS"))
  (shadow 'hybrid_astar_path (find-package "PLANNING_MSGS")))
(unless (find-package "PLANNING_MSGS::HYBRID_ASTAR_PATH")
  (make-package "PLANNING_MSGS::HYBRID_ASTAR_PATH"))

(in-package "ROS")
;;//! \htmlinclude hybrid_astar_path.msg.html


(defclass planning_msgs::hybrid_astar_path
  :super ros::object
  :slots (_single_path _direct ))

(defmethod planning_msgs::hybrid_astar_path
  (:init
   (&key
    ((:single_path __single_path) ())
    ((:direct __direct) 0)
    )
   (send-super :init)
   (setq _single_path __single_path)
   (setq _direct (round __direct))
   self)
  (:single_path
   (&rest __single_path)
   (if (keywordp (car __single_path))
       (send* _single_path __single_path)
     (progn
       (if __single_path (setq _single_path (car __single_path)))
       _single_path)))
  (:direct
   (&optional __direct)
   (if __direct (setq _direct __direct)) _direct)
  (:serialization-length
   ()
   (+
    ;; planning_msgs/hybrid_astar_path_point[] _single_path
    (apply #'+ (send-all _single_path :serialization-length)) 4
    ;; int32 _direct
    4
    ))
  (:serialize
   (&optional strm)
   (let ((s (if strm strm
              (make-string-output-stream (send self :serialization-length)))))
     ;; planning_msgs/hybrid_astar_path_point[] _single_path
     (write-long (length _single_path) s)
     (dolist (elem _single_path)
       (send elem :serialize s)
       )
     ;; int32 _direct
       (write-long _direct s)
     ;;
     (if (null strm) (get-output-stream-string s))))
  (:deserialize
   (buf &optional (ptr- 0))
   ;; planning_msgs/hybrid_astar_path_point[] _single_path
   (let (n)
     (setq n (sys::peek buf ptr- :integer)) (incf ptr- 4)
     (setq _single_path (let (r) (dotimes (i n) (push (instance planning_msgs::hybrid_astar_path_point :init) r)) r))
     (dolist (elem- _single_path)
     (send elem- :deserialize buf ptr-) (incf ptr- (send elem- :serialization-length))
     ))
   ;; int32 _direct
     (setq _direct (sys::peek buf ptr- :integer)) (incf ptr- 4)
   ;;
   self)
  )

(setf (get planning_msgs::hybrid_astar_path :md5sum-) "cb2c7be757e1d3ef64122605597bb39d")
(setf (get planning_msgs::hybrid_astar_path :datatype-) "planning_msgs/hybrid_astar_path")
(setf (get planning_msgs::hybrid_astar_path :definition-)
      "hybrid_astar_path_point[] single_path
int32 direct
================================================================================
MSG: planning_msgs/hybrid_astar_path_point
float32 x
float32 y
float32 yaw
float32 vel
")



(provide :planning_msgs/hybrid_astar_path "cb2c7be757e1d3ef64122605597bb39d")



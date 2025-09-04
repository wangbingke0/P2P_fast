;; Auto-generated. Do not edit!


(when (boundp 'planning_msgs::hybrid_astar_paths)
  (if (not (find-package "PLANNING_MSGS"))
    (make-package "PLANNING_MSGS"))
  (shadow 'hybrid_astar_paths (find-package "PLANNING_MSGS")))
(unless (find-package "PLANNING_MSGS::HYBRID_ASTAR_PATHS")
  (make-package "PLANNING_MSGS::HYBRID_ASTAR_PATHS"))

(in-package "ROS")
;;//! \htmlinclude hybrid_astar_paths.msg.html


(defclass planning_msgs::hybrid_astar_paths
  :super ros::object
  :slots (_Path _ReachTarget _path_type ))

(defmethod planning_msgs::hybrid_astar_paths
  (:init
   (&key
    ((:Path __Path) ())
    ((:ReachTarget __ReachTarget) nil)
    ((:path_type __path_type) 0)
    )
   (send-super :init)
   (setq _Path __Path)
   (setq _ReachTarget __ReachTarget)
   (setq _path_type (round __path_type))
   self)
  (:Path
   (&rest __Path)
   (if (keywordp (car __Path))
       (send* _Path __Path)
     (progn
       (if __Path (setq _Path (car __Path)))
       _Path)))
  (:ReachTarget
   (&optional (__ReachTarget :null))
   (if (not (eq __ReachTarget :null)) (setq _ReachTarget __ReachTarget)) _ReachTarget)
  (:path_type
   (&optional __path_type)
   (if __path_type (setq _path_type __path_type)) _path_type)
  (:serialization-length
   ()
   (+
    ;; planning_msgs/hybrid_astar_path[] _Path
    (apply #'+ (send-all _Path :serialization-length)) 4
    ;; bool _ReachTarget
    1
    ;; int32 _path_type
    4
    ))
  (:serialize
   (&optional strm)
   (let ((s (if strm strm
              (make-string-output-stream (send self :serialization-length)))))
     ;; planning_msgs/hybrid_astar_path[] _Path
     (write-long (length _Path) s)
     (dolist (elem _Path)
       (send elem :serialize s)
       )
     ;; bool _ReachTarget
       (if _ReachTarget (write-byte -1 s) (write-byte 0 s))
     ;; int32 _path_type
       (write-long _path_type s)
     ;;
     (if (null strm) (get-output-stream-string s))))
  (:deserialize
   (buf &optional (ptr- 0))
   ;; planning_msgs/hybrid_astar_path[] _Path
   (let (n)
     (setq n (sys::peek buf ptr- :integer)) (incf ptr- 4)
     (setq _Path (let (r) (dotimes (i n) (push (instance planning_msgs::hybrid_astar_path :init) r)) r))
     (dolist (elem- _Path)
     (send elem- :deserialize buf ptr-) (incf ptr- (send elem- :serialization-length))
     ))
   ;; bool _ReachTarget
     (setq _ReachTarget (not (= 0 (sys::peek buf ptr- :char)))) (incf ptr- 1)
   ;; int32 _path_type
     (setq _path_type (sys::peek buf ptr- :integer)) (incf ptr- 4)
   ;;
   self)
  )

(setf (get planning_msgs::hybrid_astar_paths :md5sum-) "4c408671c8cab89dffada5af01250031")
(setf (get planning_msgs::hybrid_astar_paths :datatype-) "planning_msgs/hybrid_astar_paths")
(setf (get planning_msgs::hybrid_astar_paths :definition-)
      "##hybrid_astar_paths
hybrid_astar_path[] Path
bool ReachTarget
int32 path_type  ## 1为正常行驶状态；2为泊车状态
================================================================================
MSG: planning_msgs/hybrid_astar_path
hybrid_astar_path_point[] single_path
int32 direct
================================================================================
MSG: planning_msgs/hybrid_astar_path_point
float32 x
float32 y
float32 yaw
float32 vel
")



(provide :planning_msgs/hybrid_astar_paths "4c408671c8cab89dffada5af01250031")



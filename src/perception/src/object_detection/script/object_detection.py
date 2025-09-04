#!/usr/bin/env python
# license removed for brevity
import rospy
import pyzed.sl as sl
import cv2
import numpy as np
from obj_msgs.msg import Obstacle
from obj_msgs.msg import ObstacleList 


def object_detection_obs():##给ObstacleList赋值
    pub = rospy.Publisher('object_detection', ObstacleList, queue_size=10)  #设置发布话题名为“chatter”，消息类型为Controldata.msg，消息队列最大容量为10帧的对象pub
    rospy.init_node('Perception', anonymous=True)   #初始化名为“talker”的节点
    rate = rospy.Rate(10) # 10hz  

    zed = sl.Camera()
    
    # Create a InitParameters object and set configuration parameters
    init_params = sl.InitParameters()
    init_params.depth_mode = sl.DEPTH_MODE.PERFORMANCE
    init_params.coordinate_units = sl.UNIT.METER
    init_params.sdk_verbose = 1
    
    # Open the camera
    err = zed.open(init_params)
    if err != sl.ERROR_CODE.SUCCESS:
        print("Camera Open : "+repr(err)+". Exit program.")
        exit()

    obj_param = sl.ObjectDetectionParameters()
    obj_param.enable_tracking = True
    obj_param.enable_segmentation = True
    obj_param.detection_model = sl.OBJECT_DETECTION_MODEL.MULTI_CLASS_BOX_ACCURATE
    print("相机初始化")
    if obj_param.enable_tracking:
        positional_tracking_param = sl.PositionalTrackingParameters()
        zed.enable_positional_tracking(positional_tracking_param)

    print("Object Detection: Loading Module...")

    err = zed.enable_object_detection(obj_param)
    if err != sl.ERROR_CODE.SUCCESS:
        print("Enable object detection : "+repr(err)+". Exit program.")
        zed.close()
        exit()

    objects = sl.Objects()
    obj_runtime_param = sl.ObjectDetectionRuntimeParameters()
    obj_runtime_param.detection_confidence_threshold = 70
    print("进入发布循环")
    image = sl.Mat()
    while not rospy.is_shutdown():
        if zed.grab() == sl.ERROR_CODE.SUCCESS:
            print("消息发布")
            zed.retrieve_objects(objects, obj_runtime_param)
            zed.retrieve_image(image, sl.VIEW.LEFT)

            if objects.is_new:
                obj_array = objects.object_list
                objstaclesLists=ObstacleList()
                number=0
                for obj in obj_array:
                    objstacle=Obstacle()
                    bounding_box_2d = obj.bounding_box_2d
                    top_left = (int(bounding_box_2d[0][0]), int(bounding_box_2d[0][1]))
                    bottom_right = (int(bounding_box_2d[2][0]), int(bounding_box_2d[2][1]))
                    
                    position = obj.position
                    velocity = obj.velocity
                    dimensions = obj.dimensions
                    bounding_box = obj.bounding_box
                    if len(obj.bounding_box) < 8:
                        continue  # 跳过那些 bounding_box 数量不足的对象

                    objstacle.vel.x=velocity[2]
                    objstacle.vel.y=-velocity[0]
                    objstacle.vel.z=-velocity[1]
                    objstacle.number=number
                    number+=1
                 
                    for i in range(len(objstacle.bounding_boxs)):
                        objstacle.bounding_boxs[i].x = bounding_box[i][2]+0.38
                        objstacle.bounding_boxs[i].y = -bounding_box[i][0]
                        objstacle.bounding_boxs[i].z = -bounding_box[i][1]-0.3
                        # print(i,"x:", objstacle.bounding_boxs[i].x,"y:", objstacle.bounding_boxs[i].y)

                    objstaclesLists.obstacles.append(objstacle)

        pub.publish(objstaclesLists)    #调用pub对象的publish函数发布话题
        rate.sleep()    #在循环中可以用刚刚好的睡眠时间维持期望的速率，适用于需要不停发布的话题

    # Close the camera
    zed.disable_object_detection()
    zed.close()


if __name__ == '__main__':
    try:
        object_detection_obs()
    except rospy.ROSInterruptException:
        pass

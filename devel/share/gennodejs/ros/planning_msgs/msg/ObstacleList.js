// Auto-generated. Do not edit!

// (in-package planning_msgs.msg)


"use strict";

const _serializer = _ros_msg_utils.Serialize;
const _arraySerializer = _serializer.Array;
const _deserializer = _ros_msg_utils.Deserialize;
const _arrayDeserializer = _deserializer.Array;
const _finder = _ros_msg_utils.Find;
const _getByteLength = _ros_msg_utils.getByteLength;
let point = require('./point.js');
let Obstacle = require('./Obstacle.js');
let std_msgs = _finder('std_msgs');

//-----------------------------------------------------------

class ObstacleList {
  constructor(initObj={}) {
    if (initObj === null) {
      // initObj === null is a special case for deserialization where we don't initialize fields
      this.header = null;
      this.goal_point = null;
      this.obstacles = null;
    }
    else {
      if (initObj.hasOwnProperty('header')) {
        this.header = initObj.header
      }
      else {
        this.header = new std_msgs.msg.Header();
      }
      if (initObj.hasOwnProperty('goal_point')) {
        this.goal_point = initObj.goal_point
      }
      else {
        this.goal_point = new point();
      }
      if (initObj.hasOwnProperty('obstacles')) {
        this.obstacles = initObj.obstacles
      }
      else {
        this.obstacles = [];
      }
    }
  }

  static serialize(obj, buffer, bufferOffset) {
    // Serializes a message object of type ObstacleList
    // Serialize message field [header]
    bufferOffset = std_msgs.msg.Header.serialize(obj.header, buffer, bufferOffset);
    // Serialize message field [goal_point]
    bufferOffset = point.serialize(obj.goal_point, buffer, bufferOffset);
    // Serialize message field [obstacles]
    // Serialize the length for message field [obstacles]
    bufferOffset = _serializer.uint32(obj.obstacles.length, buffer, bufferOffset);
    obj.obstacles.forEach((val) => {
      bufferOffset = Obstacle.serialize(val, buffer, bufferOffset);
    });
    return bufferOffset;
  }

  static deserialize(buffer, bufferOffset=[0]) {
    //deserializes a message object of type ObstacleList
    let len;
    let data = new ObstacleList(null);
    // Deserialize message field [header]
    data.header = std_msgs.msg.Header.deserialize(buffer, bufferOffset);
    // Deserialize message field [goal_point]
    data.goal_point = point.deserialize(buffer, bufferOffset);
    // Deserialize message field [obstacles]
    // Deserialize array length for message field [obstacles]
    len = _deserializer.uint32(buffer, bufferOffset);
    data.obstacles = new Array(len);
    for (let i = 0; i < len; ++i) {
      data.obstacles[i] = Obstacle.deserialize(buffer, bufferOffset)
    }
    return data;
  }

  static getMessageSize(object) {
    let length = 0;
    length += std_msgs.msg.Header.getMessageSize(object.header);
    length += 225 * object.obstacles.length;
    return length + 12;
  }

  static datatype() {
    // Returns string type for a message object
    return 'planning_msgs/ObstacleList';
  }

  static md5sum() {
    //Returns md5sum for a message object
    return '88f595e5d041b430bdffb8d4888234e5';
  }

  static messageDefinition() {
    // Returns full string definition for message
    return `
    Header header
    point goal_point
    Obstacle[] obstacles
    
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
    MSG: planning_msgs/point
    float32 x
    float32 y
    ================================================================================
    MSG: planning_msgs/Obstacle
    int32 number 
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
    
    float64 absolute_s
    float64 absolute_s_min
    float64 absolute_s_max
    
    int32 index_s_min
    int32 index_s_max
    
    float64 speed_plan_t_in
    float64 speed_plan_t_out
    float64 speed_plan_s_in
    float64 speed_plan_s_out
    
    bool is_left_avoid ##判断避让方向
    bool is_consider ##判断障碍物是否考虑
    bool is_dynamic_obs ##是否动态障碍物
    
    bool isLidarObs ##是否是雷达检测的障碍物
    
    bool isMapObs
    
    point[4] bounding_boxs
    point[4] bounding_boxs_SL
    
    `;
  }

  static Resolve(msg) {
    // deep-construct a valid message object instance of whatever was passed in
    if (typeof msg !== 'object' || msg === null) {
      msg = {};
    }
    const resolved = new ObstacleList(null);
    if (msg.header !== undefined) {
      resolved.header = std_msgs.msg.Header.Resolve(msg.header)
    }
    else {
      resolved.header = new std_msgs.msg.Header()
    }

    if (msg.goal_point !== undefined) {
      resolved.goal_point = point.Resolve(msg.goal_point)
    }
    else {
      resolved.goal_point = new point()
    }

    if (msg.obstacles !== undefined) {
      resolved.obstacles = new Array(msg.obstacles.length);
      for (let i = 0; i < resolved.obstacles.length; ++i) {
        resolved.obstacles[i] = Obstacle.Resolve(msg.obstacles[i]);
      }
    }
    else {
      resolved.obstacles = []
    }

    return resolved;
    }
};

module.exports = ObstacleList;

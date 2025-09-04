// Auto-generated. Do not edit!

// (in-package planning_msgs.msg)


"use strict";

const _serializer = _ros_msg_utils.Serialize;
const _arraySerializer = _serializer.Array;
const _deserializer = _ros_msg_utils.Deserialize;
const _arrayDeserializer = _deserializer.Array;
const _finder = _ros_msg_utils.Find;
const _getByteLength = _ros_msg_utils.getByteLength;
let path_point = require('./path_point.js');
let std_msgs = _finder('std_msgs');

//-----------------------------------------------------------

class car_path {
  constructor(initObj={}) {
    if (initObj === null) {
      // initObj === null is a special case for deserialization where we don't initialize fields
      this.header = null;
      this.V_straight = null;
      this.V_turn = null;
      this.RunningNormally = null;
      this.car_direct = null;
      this.ReachTarget = null;
      this.car_wait = null;
      this.path_type = null;
      this.points = null;
    }
    else {
      if (initObj.hasOwnProperty('header')) {
        this.header = initObj.header
      }
      else {
        this.header = new std_msgs.msg.Header();
      }
      if (initObj.hasOwnProperty('V_straight')) {
        this.V_straight = initObj.V_straight
      }
      else {
        this.V_straight = 0.0;
      }
      if (initObj.hasOwnProperty('V_turn')) {
        this.V_turn = initObj.V_turn
      }
      else {
        this.V_turn = 0.0;
      }
      if (initObj.hasOwnProperty('RunningNormally')) {
        this.RunningNormally = initObj.RunningNormally
      }
      else {
        this.RunningNormally = false;
      }
      if (initObj.hasOwnProperty('car_direct')) {
        this.car_direct = initObj.car_direct
      }
      else {
        this.car_direct = 0;
      }
      if (initObj.hasOwnProperty('ReachTarget')) {
        this.ReachTarget = initObj.ReachTarget
      }
      else {
        this.ReachTarget = false;
      }
      if (initObj.hasOwnProperty('car_wait')) {
        this.car_wait = initObj.car_wait
      }
      else {
        this.car_wait = 0;
      }
      if (initObj.hasOwnProperty('path_type')) {
        this.path_type = initObj.path_type
      }
      else {
        this.path_type = 0;
      }
      if (initObj.hasOwnProperty('points')) {
        this.points = initObj.points
      }
      else {
        this.points = [];
      }
    }
  }

  static serialize(obj, buffer, bufferOffset) {
    // Serializes a message object of type car_path
    // Serialize message field [header]
    bufferOffset = std_msgs.msg.Header.serialize(obj.header, buffer, bufferOffset);
    // Serialize message field [V_straight]
    bufferOffset = _serializer.float64(obj.V_straight, buffer, bufferOffset);
    // Serialize message field [V_turn]
    bufferOffset = _serializer.float32(obj.V_turn, buffer, bufferOffset);
    // Serialize message field [RunningNormally]
    bufferOffset = _serializer.bool(obj.RunningNormally, buffer, bufferOffset);
    // Serialize message field [car_direct]
    bufferOffset = _serializer.int32(obj.car_direct, buffer, bufferOffset);
    // Serialize message field [ReachTarget]
    bufferOffset = _serializer.bool(obj.ReachTarget, buffer, bufferOffset);
    // Serialize message field [car_wait]
    bufferOffset = _serializer.int32(obj.car_wait, buffer, bufferOffset);
    // Serialize message field [path_type]
    bufferOffset = _serializer.int32(obj.path_type, buffer, bufferOffset);
    // Serialize message field [points]
    // Serialize the length for message field [points]
    bufferOffset = _serializer.uint32(obj.points.length, buffer, bufferOffset);
    obj.points.forEach((val) => {
      bufferOffset = path_point.serialize(val, buffer, bufferOffset);
    });
    return bufferOffset;
  }

  static deserialize(buffer, bufferOffset=[0]) {
    //deserializes a message object of type car_path
    let len;
    let data = new car_path(null);
    // Deserialize message field [header]
    data.header = std_msgs.msg.Header.deserialize(buffer, bufferOffset);
    // Deserialize message field [V_straight]
    data.V_straight = _deserializer.float64(buffer, bufferOffset);
    // Deserialize message field [V_turn]
    data.V_turn = _deserializer.float32(buffer, bufferOffset);
    // Deserialize message field [RunningNormally]
    data.RunningNormally = _deserializer.bool(buffer, bufferOffset);
    // Deserialize message field [car_direct]
    data.car_direct = _deserializer.int32(buffer, bufferOffset);
    // Deserialize message field [ReachTarget]
    data.ReachTarget = _deserializer.bool(buffer, bufferOffset);
    // Deserialize message field [car_wait]
    data.car_wait = _deserializer.int32(buffer, bufferOffset);
    // Deserialize message field [path_type]
    data.path_type = _deserializer.int32(buffer, bufferOffset);
    // Deserialize message field [points]
    // Deserialize array length for message field [points]
    len = _deserializer.uint32(buffer, bufferOffset);
    data.points = new Array(len);
    for (let i = 0; i < len; ++i) {
      data.points[i] = path_point.deserialize(buffer, bufferOffset)
    }
    return data;
  }

  static getMessageSize(object) {
    let length = 0;
    length += std_msgs.msg.Header.getMessageSize(object.header);
    length += 76 * object.points.length;
    return length + 30;
  }

  static datatype() {
    // Returns string type for a message object
    return 'planning_msgs/car_path';
  }

  static md5sum() {
    //Returns md5sum for a message object
    return '6c3a6c4ac9440ab1455ebdec2c4e626a';
  }

  static messageDefinition() {
    // Returns full string definition for message
    return `
    Header header
    float64 V_straight
    float32 V_turn
    bool RunningNormally
    int32 car_direct
    bool ReachTarget
    int32 car_wait
    int32 path_type  ## 1为正常行驶状态；2为泊车状态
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
    MSG: planning_msgs/path_point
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
    MSG: planning_msgs/point
    float32 x
    float32 y
    `;
  }

  static Resolve(msg) {
    // deep-construct a valid message object instance of whatever was passed in
    if (typeof msg !== 'object' || msg === null) {
      msg = {};
    }
    const resolved = new car_path(null);
    if (msg.header !== undefined) {
      resolved.header = std_msgs.msg.Header.Resolve(msg.header)
    }
    else {
      resolved.header = new std_msgs.msg.Header()
    }

    if (msg.V_straight !== undefined) {
      resolved.V_straight = msg.V_straight;
    }
    else {
      resolved.V_straight = 0.0
    }

    if (msg.V_turn !== undefined) {
      resolved.V_turn = msg.V_turn;
    }
    else {
      resolved.V_turn = 0.0
    }

    if (msg.RunningNormally !== undefined) {
      resolved.RunningNormally = msg.RunningNormally;
    }
    else {
      resolved.RunningNormally = false
    }

    if (msg.car_direct !== undefined) {
      resolved.car_direct = msg.car_direct;
    }
    else {
      resolved.car_direct = 0
    }

    if (msg.ReachTarget !== undefined) {
      resolved.ReachTarget = msg.ReachTarget;
    }
    else {
      resolved.ReachTarget = false
    }

    if (msg.car_wait !== undefined) {
      resolved.car_wait = msg.car_wait;
    }
    else {
      resolved.car_wait = 0
    }

    if (msg.path_type !== undefined) {
      resolved.path_type = msg.path_type;
    }
    else {
      resolved.path_type = 0
    }

    if (msg.points !== undefined) {
      resolved.points = new Array(msg.points.length);
      for (let i = 0; i < resolved.points.length; ++i) {
        resolved.points[i] = path_point.Resolve(msg.points[i]);
      }
    }
    else {
      resolved.points = []
    }

    return resolved;
    }
};

module.exports = car_path;

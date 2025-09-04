// Auto-generated. Do not edit!

// (in-package Perception_msgs.msg)


"use strict";

const _serializer = _ros_msg_utils.Serialize;
const _arraySerializer = _serializer.Array;
const _deserializer = _ros_msg_utils.Deserialize;
const _arrayDeserializer = _deserializer.Array;
const _finder = _ros_msg_utils.Find;
const _getByteLength = _ros_msg_utils.getByteLength;
let Point3d = require('./Point3d.js');

//-----------------------------------------------------------

class Obstacle {
  constructor(initObj={}) {
    if (initObj === null) {
      // initObj === null is a special case for deserialization where we don't initialize fields
      this.number = null;
      this.max_x = null;
      this.min_x = null;
      this.max_y = null;
      this.min_y = null;
      this.max_s = null;
      this.max_l = null;
      this.min_s = null;
      this.min_l = null;
      this.max_length = null;
      this.x = null;
      this.y = null;
      this.s = null;
      this.l = null;
      this.s_vel = null;
      this.l_vel = null;
      this.x_vel = null;
      this.y_vel = null;
      this.index_s_min = null;
      this.index_s_max = null;
      this.speed_plan_t_in = null;
      this.speed_plan_t_out = null;
      this.speed_plan_s_in = null;
      this.speed_plan_s_out = null;
      this.bounding_boxs = null;
      this.vel = null;
      this.is_left_avoid = null;
      this.is_consider = null;
      this.is_dynamic_obs = null;
    }
    else {
      if (initObj.hasOwnProperty('number')) {
        this.number = initObj.number
      }
      else {
        this.number = 0;
      }
      if (initObj.hasOwnProperty('max_x')) {
        this.max_x = initObj.max_x
      }
      else {
        this.max_x = 0.0;
      }
      if (initObj.hasOwnProperty('min_x')) {
        this.min_x = initObj.min_x
      }
      else {
        this.min_x = 0.0;
      }
      if (initObj.hasOwnProperty('max_y')) {
        this.max_y = initObj.max_y
      }
      else {
        this.max_y = 0.0;
      }
      if (initObj.hasOwnProperty('min_y')) {
        this.min_y = initObj.min_y
      }
      else {
        this.min_y = 0.0;
      }
      if (initObj.hasOwnProperty('max_s')) {
        this.max_s = initObj.max_s
      }
      else {
        this.max_s = 0.0;
      }
      if (initObj.hasOwnProperty('max_l')) {
        this.max_l = initObj.max_l
      }
      else {
        this.max_l = 0.0;
      }
      if (initObj.hasOwnProperty('min_s')) {
        this.min_s = initObj.min_s
      }
      else {
        this.min_s = 0.0;
      }
      if (initObj.hasOwnProperty('min_l')) {
        this.min_l = initObj.min_l
      }
      else {
        this.min_l = 0.0;
      }
      if (initObj.hasOwnProperty('max_length')) {
        this.max_length = initObj.max_length
      }
      else {
        this.max_length = 0.0;
      }
      if (initObj.hasOwnProperty('x')) {
        this.x = initObj.x
      }
      else {
        this.x = 0.0;
      }
      if (initObj.hasOwnProperty('y')) {
        this.y = initObj.y
      }
      else {
        this.y = 0.0;
      }
      if (initObj.hasOwnProperty('s')) {
        this.s = initObj.s
      }
      else {
        this.s = 0.0;
      }
      if (initObj.hasOwnProperty('l')) {
        this.l = initObj.l
      }
      else {
        this.l = 0.0;
      }
      if (initObj.hasOwnProperty('s_vel')) {
        this.s_vel = initObj.s_vel
      }
      else {
        this.s_vel = 0.0;
      }
      if (initObj.hasOwnProperty('l_vel')) {
        this.l_vel = initObj.l_vel
      }
      else {
        this.l_vel = 0.0;
      }
      if (initObj.hasOwnProperty('x_vel')) {
        this.x_vel = initObj.x_vel
      }
      else {
        this.x_vel = 0.0;
      }
      if (initObj.hasOwnProperty('y_vel')) {
        this.y_vel = initObj.y_vel
      }
      else {
        this.y_vel = 0.0;
      }
      if (initObj.hasOwnProperty('index_s_min')) {
        this.index_s_min = initObj.index_s_min
      }
      else {
        this.index_s_min = 0;
      }
      if (initObj.hasOwnProperty('index_s_max')) {
        this.index_s_max = initObj.index_s_max
      }
      else {
        this.index_s_max = 0;
      }
      if (initObj.hasOwnProperty('speed_plan_t_in')) {
        this.speed_plan_t_in = initObj.speed_plan_t_in
      }
      else {
        this.speed_plan_t_in = 0.0;
      }
      if (initObj.hasOwnProperty('speed_plan_t_out')) {
        this.speed_plan_t_out = initObj.speed_plan_t_out
      }
      else {
        this.speed_plan_t_out = 0.0;
      }
      if (initObj.hasOwnProperty('speed_plan_s_in')) {
        this.speed_plan_s_in = initObj.speed_plan_s_in
      }
      else {
        this.speed_plan_s_in = 0.0;
      }
      if (initObj.hasOwnProperty('speed_plan_s_out')) {
        this.speed_plan_s_out = initObj.speed_plan_s_out
      }
      else {
        this.speed_plan_s_out = 0.0;
      }
      if (initObj.hasOwnProperty('bounding_boxs')) {
        this.bounding_boxs = initObj.bounding_boxs
      }
      else {
        this.bounding_boxs = new Array(8).fill(new Point3d());
      }
      if (initObj.hasOwnProperty('vel')) {
        this.vel = initObj.vel
      }
      else {
        this.vel = new Point3d();
      }
      if (initObj.hasOwnProperty('is_left_avoid')) {
        this.is_left_avoid = initObj.is_left_avoid
      }
      else {
        this.is_left_avoid = false;
      }
      if (initObj.hasOwnProperty('is_consider')) {
        this.is_consider = initObj.is_consider
      }
      else {
        this.is_consider = false;
      }
      if (initObj.hasOwnProperty('is_dynamic_obs')) {
        this.is_dynamic_obs = initObj.is_dynamic_obs
      }
      else {
        this.is_dynamic_obs = false;
      }
    }
  }

  static serialize(obj, buffer, bufferOffset) {
    // Serializes a message object of type Obstacle
    // Serialize message field [number]
    bufferOffset = _serializer.int32(obj.number, buffer, bufferOffset);
    // Serialize message field [max_x]
    bufferOffset = _serializer.float64(obj.max_x, buffer, bufferOffset);
    // Serialize message field [min_x]
    bufferOffset = _serializer.float64(obj.min_x, buffer, bufferOffset);
    // Serialize message field [max_y]
    bufferOffset = _serializer.float64(obj.max_y, buffer, bufferOffset);
    // Serialize message field [min_y]
    bufferOffset = _serializer.float64(obj.min_y, buffer, bufferOffset);
    // Serialize message field [max_s]
    bufferOffset = _serializer.float64(obj.max_s, buffer, bufferOffset);
    // Serialize message field [max_l]
    bufferOffset = _serializer.float64(obj.max_l, buffer, bufferOffset);
    // Serialize message field [min_s]
    bufferOffset = _serializer.float64(obj.min_s, buffer, bufferOffset);
    // Serialize message field [min_l]
    bufferOffset = _serializer.float64(obj.min_l, buffer, bufferOffset);
    // Serialize message field [max_length]
    bufferOffset = _serializer.float64(obj.max_length, buffer, bufferOffset);
    // Serialize message field [x]
    bufferOffset = _serializer.float64(obj.x, buffer, bufferOffset);
    // Serialize message field [y]
    bufferOffset = _serializer.float64(obj.y, buffer, bufferOffset);
    // Serialize message field [s]
    bufferOffset = _serializer.float64(obj.s, buffer, bufferOffset);
    // Serialize message field [l]
    bufferOffset = _serializer.float64(obj.l, buffer, bufferOffset);
    // Serialize message field [s_vel]
    bufferOffset = _serializer.float64(obj.s_vel, buffer, bufferOffset);
    // Serialize message field [l_vel]
    bufferOffset = _serializer.float64(obj.l_vel, buffer, bufferOffset);
    // Serialize message field [x_vel]
    bufferOffset = _serializer.float64(obj.x_vel, buffer, bufferOffset);
    // Serialize message field [y_vel]
    bufferOffset = _serializer.float64(obj.y_vel, buffer, bufferOffset);
    // Serialize message field [index_s_min]
    bufferOffset = _serializer.int32(obj.index_s_min, buffer, bufferOffset);
    // Serialize message field [index_s_max]
    bufferOffset = _serializer.int32(obj.index_s_max, buffer, bufferOffset);
    // Serialize message field [speed_plan_t_in]
    bufferOffset = _serializer.float64(obj.speed_plan_t_in, buffer, bufferOffset);
    // Serialize message field [speed_plan_t_out]
    bufferOffset = _serializer.float64(obj.speed_plan_t_out, buffer, bufferOffset);
    // Serialize message field [speed_plan_s_in]
    bufferOffset = _serializer.float64(obj.speed_plan_s_in, buffer, bufferOffset);
    // Serialize message field [speed_plan_s_out]
    bufferOffset = _serializer.float64(obj.speed_plan_s_out, buffer, bufferOffset);
    // Check that the constant length array field [bounding_boxs] has the right length
    if (obj.bounding_boxs.length !== 8) {
      throw new Error('Unable to serialize array field bounding_boxs - length must be 8')
    }
    // Serialize message field [bounding_boxs]
    obj.bounding_boxs.forEach((val) => {
      bufferOffset = Point3d.serialize(val, buffer, bufferOffset);
    });
    // Serialize message field [vel]
    bufferOffset = Point3d.serialize(obj.vel, buffer, bufferOffset);
    // Serialize message field [is_left_avoid]
    bufferOffset = _serializer.bool(obj.is_left_avoid, buffer, bufferOffset);
    // Serialize message field [is_consider]
    bufferOffset = _serializer.bool(obj.is_consider, buffer, bufferOffset);
    // Serialize message field [is_dynamic_obs]
    bufferOffset = _serializer.bool(obj.is_dynamic_obs, buffer, bufferOffset);
    return bufferOffset;
  }

  static deserialize(buffer, bufferOffset=[0]) {
    //deserializes a message object of type Obstacle
    let len;
    let data = new Obstacle(null);
    // Deserialize message field [number]
    data.number = _deserializer.int32(buffer, bufferOffset);
    // Deserialize message field [max_x]
    data.max_x = _deserializer.float64(buffer, bufferOffset);
    // Deserialize message field [min_x]
    data.min_x = _deserializer.float64(buffer, bufferOffset);
    // Deserialize message field [max_y]
    data.max_y = _deserializer.float64(buffer, bufferOffset);
    // Deserialize message field [min_y]
    data.min_y = _deserializer.float64(buffer, bufferOffset);
    // Deserialize message field [max_s]
    data.max_s = _deserializer.float64(buffer, bufferOffset);
    // Deserialize message field [max_l]
    data.max_l = _deserializer.float64(buffer, bufferOffset);
    // Deserialize message field [min_s]
    data.min_s = _deserializer.float64(buffer, bufferOffset);
    // Deserialize message field [min_l]
    data.min_l = _deserializer.float64(buffer, bufferOffset);
    // Deserialize message field [max_length]
    data.max_length = _deserializer.float64(buffer, bufferOffset);
    // Deserialize message field [x]
    data.x = _deserializer.float64(buffer, bufferOffset);
    // Deserialize message field [y]
    data.y = _deserializer.float64(buffer, bufferOffset);
    // Deserialize message field [s]
    data.s = _deserializer.float64(buffer, bufferOffset);
    // Deserialize message field [l]
    data.l = _deserializer.float64(buffer, bufferOffset);
    // Deserialize message field [s_vel]
    data.s_vel = _deserializer.float64(buffer, bufferOffset);
    // Deserialize message field [l_vel]
    data.l_vel = _deserializer.float64(buffer, bufferOffset);
    // Deserialize message field [x_vel]
    data.x_vel = _deserializer.float64(buffer, bufferOffset);
    // Deserialize message field [y_vel]
    data.y_vel = _deserializer.float64(buffer, bufferOffset);
    // Deserialize message field [index_s_min]
    data.index_s_min = _deserializer.int32(buffer, bufferOffset);
    // Deserialize message field [index_s_max]
    data.index_s_max = _deserializer.int32(buffer, bufferOffset);
    // Deserialize message field [speed_plan_t_in]
    data.speed_plan_t_in = _deserializer.float64(buffer, bufferOffset);
    // Deserialize message field [speed_plan_t_out]
    data.speed_plan_t_out = _deserializer.float64(buffer, bufferOffset);
    // Deserialize message field [speed_plan_s_in]
    data.speed_plan_s_in = _deserializer.float64(buffer, bufferOffset);
    // Deserialize message field [speed_plan_s_out]
    data.speed_plan_s_out = _deserializer.float64(buffer, bufferOffset);
    // Deserialize message field [bounding_boxs]
    len = 8;
    data.bounding_boxs = new Array(len);
    for (let i = 0; i < len; ++i) {
      data.bounding_boxs[i] = Point3d.deserialize(buffer, bufferOffset)
    }
    // Deserialize message field [vel]
    data.vel = Point3d.deserialize(buffer, bufferOffset);
    // Deserialize message field [is_left_avoid]
    data.is_left_avoid = _deserializer.bool(buffer, bufferOffset);
    // Deserialize message field [is_consider]
    data.is_consider = _deserializer.bool(buffer, bufferOffset);
    // Deserialize message field [is_dynamic_obs]
    data.is_dynamic_obs = _deserializer.bool(buffer, bufferOffset);
    return data;
  }

  static getMessageSize(object) {
    return 207;
  }

  static datatype() {
    // Returns string type for a message object
    return 'Perception_msgs/Obstacle';
  }

  static md5sum() {
    //Returns md5sum for a message object
    return '1e3caef489eb0dbc6fc902f922e1e492';
  }

  static messageDefinition() {
    // Returns full string definition for message
    return `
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
    `;
  }

  static Resolve(msg) {
    // deep-construct a valid message object instance of whatever was passed in
    if (typeof msg !== 'object' || msg === null) {
      msg = {};
    }
    const resolved = new Obstacle(null);
    if (msg.number !== undefined) {
      resolved.number = msg.number;
    }
    else {
      resolved.number = 0
    }

    if (msg.max_x !== undefined) {
      resolved.max_x = msg.max_x;
    }
    else {
      resolved.max_x = 0.0
    }

    if (msg.min_x !== undefined) {
      resolved.min_x = msg.min_x;
    }
    else {
      resolved.min_x = 0.0
    }

    if (msg.max_y !== undefined) {
      resolved.max_y = msg.max_y;
    }
    else {
      resolved.max_y = 0.0
    }

    if (msg.min_y !== undefined) {
      resolved.min_y = msg.min_y;
    }
    else {
      resolved.min_y = 0.0
    }

    if (msg.max_s !== undefined) {
      resolved.max_s = msg.max_s;
    }
    else {
      resolved.max_s = 0.0
    }

    if (msg.max_l !== undefined) {
      resolved.max_l = msg.max_l;
    }
    else {
      resolved.max_l = 0.0
    }

    if (msg.min_s !== undefined) {
      resolved.min_s = msg.min_s;
    }
    else {
      resolved.min_s = 0.0
    }

    if (msg.min_l !== undefined) {
      resolved.min_l = msg.min_l;
    }
    else {
      resolved.min_l = 0.0
    }

    if (msg.max_length !== undefined) {
      resolved.max_length = msg.max_length;
    }
    else {
      resolved.max_length = 0.0
    }

    if (msg.x !== undefined) {
      resolved.x = msg.x;
    }
    else {
      resolved.x = 0.0
    }

    if (msg.y !== undefined) {
      resolved.y = msg.y;
    }
    else {
      resolved.y = 0.0
    }

    if (msg.s !== undefined) {
      resolved.s = msg.s;
    }
    else {
      resolved.s = 0.0
    }

    if (msg.l !== undefined) {
      resolved.l = msg.l;
    }
    else {
      resolved.l = 0.0
    }

    if (msg.s_vel !== undefined) {
      resolved.s_vel = msg.s_vel;
    }
    else {
      resolved.s_vel = 0.0
    }

    if (msg.l_vel !== undefined) {
      resolved.l_vel = msg.l_vel;
    }
    else {
      resolved.l_vel = 0.0
    }

    if (msg.x_vel !== undefined) {
      resolved.x_vel = msg.x_vel;
    }
    else {
      resolved.x_vel = 0.0
    }

    if (msg.y_vel !== undefined) {
      resolved.y_vel = msg.y_vel;
    }
    else {
      resolved.y_vel = 0.0
    }

    if (msg.index_s_min !== undefined) {
      resolved.index_s_min = msg.index_s_min;
    }
    else {
      resolved.index_s_min = 0
    }

    if (msg.index_s_max !== undefined) {
      resolved.index_s_max = msg.index_s_max;
    }
    else {
      resolved.index_s_max = 0
    }

    if (msg.speed_plan_t_in !== undefined) {
      resolved.speed_plan_t_in = msg.speed_plan_t_in;
    }
    else {
      resolved.speed_plan_t_in = 0.0
    }

    if (msg.speed_plan_t_out !== undefined) {
      resolved.speed_plan_t_out = msg.speed_plan_t_out;
    }
    else {
      resolved.speed_plan_t_out = 0.0
    }

    if (msg.speed_plan_s_in !== undefined) {
      resolved.speed_plan_s_in = msg.speed_plan_s_in;
    }
    else {
      resolved.speed_plan_s_in = 0.0
    }

    if (msg.speed_plan_s_out !== undefined) {
      resolved.speed_plan_s_out = msg.speed_plan_s_out;
    }
    else {
      resolved.speed_plan_s_out = 0.0
    }

    if (msg.bounding_boxs !== undefined) {
      resolved.bounding_boxs = new Array(8)
      for (let i = 0; i < resolved.bounding_boxs.length; ++i) {
        if (msg.bounding_boxs.length > i) {
          resolved.bounding_boxs[i] = Point3d.Resolve(msg.bounding_boxs[i]);
        }
        else {
          resolved.bounding_boxs[i] = new Point3d();
        }
      }
    }
    else {
      resolved.bounding_boxs = new Array(8).fill(new Point3d())
    }

    if (msg.vel !== undefined) {
      resolved.vel = Point3d.Resolve(msg.vel)
    }
    else {
      resolved.vel = new Point3d()
    }

    if (msg.is_left_avoid !== undefined) {
      resolved.is_left_avoid = msg.is_left_avoid;
    }
    else {
      resolved.is_left_avoid = false
    }

    if (msg.is_consider !== undefined) {
      resolved.is_consider = msg.is_consider;
    }
    else {
      resolved.is_consider = false
    }

    if (msg.is_dynamic_obs !== undefined) {
      resolved.is_dynamic_obs = msg.is_dynamic_obs;
    }
    else {
      resolved.is_dynamic_obs = false
    }

    return resolved;
    }
};

module.exports = Obstacle;

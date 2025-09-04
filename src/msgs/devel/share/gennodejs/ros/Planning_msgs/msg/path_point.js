// Auto-generated. Do not edit!

// (in-package Planning_msgs.msg)


"use strict";

const _serializer = _ros_msg_utils.Serialize;
const _arraySerializer = _serializer.Array;
const _deserializer = _ros_msg_utils.Deserialize;
const _arrayDeserializer = _deserializer.Array;
const _finder = _ros_msg_utils.Find;
const _getByteLength = _ros_msg_utils.getByteLength;
let point = require('./point.js');

//-----------------------------------------------------------

class path_point {
  constructor(initObj={}) {
    if (initObj === null) {
      // initObj === null is a special case for deserialization where we don't initialize fields
      this.V_straight = null;
      this.V_turn = null;
      this.flag_turn = null;
      this.flag_right_turn = null;
      this.flag_left_turn = null;
      this.number = null;
      this.x = null;
      this.y = null;
      this.yaw = null;
      this.theta = null;
      this.vel = null;
      this.s = null;
      this.l = null;
      this.ds = null;
      this.absolute_s = null;
      this.relative_s = null;
      this.kappa = null;
      this.tor = null;
      this.nor = null;
    }
    else {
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
      if (initObj.hasOwnProperty('flag_turn')) {
        this.flag_turn = initObj.flag_turn
      }
      else {
        this.flag_turn = 0;
      }
      if (initObj.hasOwnProperty('flag_right_turn')) {
        this.flag_right_turn = initObj.flag_right_turn
      }
      else {
        this.flag_right_turn = 0;
      }
      if (initObj.hasOwnProperty('flag_left_turn')) {
        this.flag_left_turn = initObj.flag_left_turn
      }
      else {
        this.flag_left_turn = 0;
      }
      if (initObj.hasOwnProperty('number')) {
        this.number = initObj.number
      }
      else {
        this.number = 0;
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
      if (initObj.hasOwnProperty('yaw')) {
        this.yaw = initObj.yaw
      }
      else {
        this.yaw = 0.0;
      }
      if (initObj.hasOwnProperty('theta')) {
        this.theta = initObj.theta
      }
      else {
        this.theta = 0.0;
      }
      if (initObj.hasOwnProperty('vel')) {
        this.vel = initObj.vel
      }
      else {
        this.vel = 0.0;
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
      if (initObj.hasOwnProperty('ds')) {
        this.ds = initObj.ds
      }
      else {
        this.ds = 0.0;
      }
      if (initObj.hasOwnProperty('absolute_s')) {
        this.absolute_s = initObj.absolute_s
      }
      else {
        this.absolute_s = 0.0;
      }
      if (initObj.hasOwnProperty('relative_s')) {
        this.relative_s = initObj.relative_s
      }
      else {
        this.relative_s = 0.0;
      }
      if (initObj.hasOwnProperty('kappa')) {
        this.kappa = initObj.kappa
      }
      else {
        this.kappa = 0.0;
      }
      if (initObj.hasOwnProperty('tor')) {
        this.tor = initObj.tor
      }
      else {
        this.tor = new point();
      }
      if (initObj.hasOwnProperty('nor')) {
        this.nor = initObj.nor
      }
      else {
        this.nor = new point();
      }
    }
  }

  static serialize(obj, buffer, bufferOffset) {
    // Serializes a message object of type path_point
    // Serialize message field [V_straight]
    bufferOffset = _serializer.float32(obj.V_straight, buffer, bufferOffset);
    // Serialize message field [V_turn]
    bufferOffset = _serializer.float32(obj.V_turn, buffer, bufferOffset);
    // Serialize message field [flag_turn]
    bufferOffset = _serializer.int16(obj.flag_turn, buffer, bufferOffset);
    // Serialize message field [flag_right_turn]
    bufferOffset = _serializer.int16(obj.flag_right_turn, buffer, bufferOffset);
    // Serialize message field [flag_left_turn]
    bufferOffset = _serializer.int16(obj.flag_left_turn, buffer, bufferOffset);
    // Serialize message field [number]
    bufferOffset = _serializer.int16(obj.number, buffer, bufferOffset);
    // Serialize message field [x]
    bufferOffset = _serializer.float32(obj.x, buffer, bufferOffset);
    // Serialize message field [y]
    bufferOffset = _serializer.float32(obj.y, buffer, bufferOffset);
    // Serialize message field [yaw]
    bufferOffset = _serializer.float32(obj.yaw, buffer, bufferOffset);
    // Serialize message field [theta]
    bufferOffset = _serializer.float32(obj.theta, buffer, bufferOffset);
    // Serialize message field [vel]
    bufferOffset = _serializer.float32(obj.vel, buffer, bufferOffset);
    // Serialize message field [s]
    bufferOffset = _serializer.float32(obj.s, buffer, bufferOffset);
    // Serialize message field [l]
    bufferOffset = _serializer.float32(obj.l, buffer, bufferOffset);
    // Serialize message field [ds]
    bufferOffset = _serializer.float32(obj.ds, buffer, bufferOffset);
    // Serialize message field [absolute_s]
    bufferOffset = _serializer.float32(obj.absolute_s, buffer, bufferOffset);
    // Serialize message field [relative_s]
    bufferOffset = _serializer.float32(obj.relative_s, buffer, bufferOffset);
    // Serialize message field [kappa]
    bufferOffset = _serializer.float32(obj.kappa, buffer, bufferOffset);
    // Serialize message field [tor]
    bufferOffset = point.serialize(obj.tor, buffer, bufferOffset);
    // Serialize message field [nor]
    bufferOffset = point.serialize(obj.nor, buffer, bufferOffset);
    return bufferOffset;
  }

  static deserialize(buffer, bufferOffset=[0]) {
    //deserializes a message object of type path_point
    let len;
    let data = new path_point(null);
    // Deserialize message field [V_straight]
    data.V_straight = _deserializer.float32(buffer, bufferOffset);
    // Deserialize message field [V_turn]
    data.V_turn = _deserializer.float32(buffer, bufferOffset);
    // Deserialize message field [flag_turn]
    data.flag_turn = _deserializer.int16(buffer, bufferOffset);
    // Deserialize message field [flag_right_turn]
    data.flag_right_turn = _deserializer.int16(buffer, bufferOffset);
    // Deserialize message field [flag_left_turn]
    data.flag_left_turn = _deserializer.int16(buffer, bufferOffset);
    // Deserialize message field [number]
    data.number = _deserializer.int16(buffer, bufferOffset);
    // Deserialize message field [x]
    data.x = _deserializer.float32(buffer, bufferOffset);
    // Deserialize message field [y]
    data.y = _deserializer.float32(buffer, bufferOffset);
    // Deserialize message field [yaw]
    data.yaw = _deserializer.float32(buffer, bufferOffset);
    // Deserialize message field [theta]
    data.theta = _deserializer.float32(buffer, bufferOffset);
    // Deserialize message field [vel]
    data.vel = _deserializer.float32(buffer, bufferOffset);
    // Deserialize message field [s]
    data.s = _deserializer.float32(buffer, bufferOffset);
    // Deserialize message field [l]
    data.l = _deserializer.float32(buffer, bufferOffset);
    // Deserialize message field [ds]
    data.ds = _deserializer.float32(buffer, bufferOffset);
    // Deserialize message field [absolute_s]
    data.absolute_s = _deserializer.float32(buffer, bufferOffset);
    // Deserialize message field [relative_s]
    data.relative_s = _deserializer.float32(buffer, bufferOffset);
    // Deserialize message field [kappa]
    data.kappa = _deserializer.float32(buffer, bufferOffset);
    // Deserialize message field [tor]
    data.tor = point.deserialize(buffer, bufferOffset);
    // Deserialize message field [nor]
    data.nor = point.deserialize(buffer, bufferOffset);
    return data;
  }

  static getMessageSize(object) {
    return 76;
  }

  static datatype() {
    // Returns string type for a message object
    return 'Planning_msgs/path_point';
  }

  static md5sum() {
    //Returns md5sum for a message object
    return '930497949546493a5518aaa6da3f05a7';
  }

  static messageDefinition() {
    // Returns full string definition for message
    return `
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
    MSG: Planning_msgs/point
    float32 x
    float32 y
    `;
  }

  static Resolve(msg) {
    // deep-construct a valid message object instance of whatever was passed in
    if (typeof msg !== 'object' || msg === null) {
      msg = {};
    }
    const resolved = new path_point(null);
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

    if (msg.flag_turn !== undefined) {
      resolved.flag_turn = msg.flag_turn;
    }
    else {
      resolved.flag_turn = 0
    }

    if (msg.flag_right_turn !== undefined) {
      resolved.flag_right_turn = msg.flag_right_turn;
    }
    else {
      resolved.flag_right_turn = 0
    }

    if (msg.flag_left_turn !== undefined) {
      resolved.flag_left_turn = msg.flag_left_turn;
    }
    else {
      resolved.flag_left_turn = 0
    }

    if (msg.number !== undefined) {
      resolved.number = msg.number;
    }
    else {
      resolved.number = 0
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

    if (msg.yaw !== undefined) {
      resolved.yaw = msg.yaw;
    }
    else {
      resolved.yaw = 0.0
    }

    if (msg.theta !== undefined) {
      resolved.theta = msg.theta;
    }
    else {
      resolved.theta = 0.0
    }

    if (msg.vel !== undefined) {
      resolved.vel = msg.vel;
    }
    else {
      resolved.vel = 0.0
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

    if (msg.ds !== undefined) {
      resolved.ds = msg.ds;
    }
    else {
      resolved.ds = 0.0
    }

    if (msg.absolute_s !== undefined) {
      resolved.absolute_s = msg.absolute_s;
    }
    else {
      resolved.absolute_s = 0.0
    }

    if (msg.relative_s !== undefined) {
      resolved.relative_s = msg.relative_s;
    }
    else {
      resolved.relative_s = 0.0
    }

    if (msg.kappa !== undefined) {
      resolved.kappa = msg.kappa;
    }
    else {
      resolved.kappa = 0.0
    }

    if (msg.tor !== undefined) {
      resolved.tor = point.Resolve(msg.tor)
    }
    else {
      resolved.tor = new point()
    }

    if (msg.nor !== undefined) {
      resolved.nor = point.Resolve(msg.nor)
    }
    else {
      resolved.nor = new point()
    }

    return resolved;
    }
};

module.exports = path_point;

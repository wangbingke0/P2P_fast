// Auto-generated. Do not edit!

// (in-package planning_msgs.msg)


"use strict";

const _serializer = _ros_msg_utils.Serialize;
const _arraySerializer = _serializer.Array;
const _deserializer = _ros_msg_utils.Deserialize;
const _arrayDeserializer = _deserializer.Array;
const _finder = _ros_msg_utils.Find;
const _getByteLength = _ros_msg_utils.getByteLength;
let hybrid_astar_path_point = require('./hybrid_astar_path_point.js');

//-----------------------------------------------------------

class hybrid_astar_path {
  constructor(initObj={}) {
    if (initObj === null) {
      // initObj === null is a special case for deserialization where we don't initialize fields
      this.single_path = null;
      this.direct = null;
    }
    else {
      if (initObj.hasOwnProperty('single_path')) {
        this.single_path = initObj.single_path
      }
      else {
        this.single_path = [];
      }
      if (initObj.hasOwnProperty('direct')) {
        this.direct = initObj.direct
      }
      else {
        this.direct = 0;
      }
    }
  }

  static serialize(obj, buffer, bufferOffset) {
    // Serializes a message object of type hybrid_astar_path
    // Serialize message field [single_path]
    // Serialize the length for message field [single_path]
    bufferOffset = _serializer.uint32(obj.single_path.length, buffer, bufferOffset);
    obj.single_path.forEach((val) => {
      bufferOffset = hybrid_astar_path_point.serialize(val, buffer, bufferOffset);
    });
    // Serialize message field [direct]
    bufferOffset = _serializer.int32(obj.direct, buffer, bufferOffset);
    return bufferOffset;
  }

  static deserialize(buffer, bufferOffset=[0]) {
    //deserializes a message object of type hybrid_astar_path
    let len;
    let data = new hybrid_astar_path(null);
    // Deserialize message field [single_path]
    // Deserialize array length for message field [single_path]
    len = _deserializer.uint32(buffer, bufferOffset);
    data.single_path = new Array(len);
    for (let i = 0; i < len; ++i) {
      data.single_path[i] = hybrid_astar_path_point.deserialize(buffer, bufferOffset)
    }
    // Deserialize message field [direct]
    data.direct = _deserializer.int32(buffer, bufferOffset);
    return data;
  }

  static getMessageSize(object) {
    let length = 0;
    length += 16 * object.single_path.length;
    return length + 8;
  }

  static datatype() {
    // Returns string type for a message object
    return 'planning_msgs/hybrid_astar_path';
  }

  static md5sum() {
    //Returns md5sum for a message object
    return 'cb2c7be757e1d3ef64122605597bb39d';
  }

  static messageDefinition() {
    // Returns full string definition for message
    return `
    hybrid_astar_path_point[] single_path
    int32 direct
    ================================================================================
    MSG: planning_msgs/hybrid_astar_path_point
    float32 x
    float32 y
    float32 yaw
    float32 vel
    `;
  }

  static Resolve(msg) {
    // deep-construct a valid message object instance of whatever was passed in
    if (typeof msg !== 'object' || msg === null) {
      msg = {};
    }
    const resolved = new hybrid_astar_path(null);
    if (msg.single_path !== undefined) {
      resolved.single_path = new Array(msg.single_path.length);
      for (let i = 0; i < resolved.single_path.length; ++i) {
        resolved.single_path[i] = hybrid_astar_path_point.Resolve(msg.single_path[i]);
      }
    }
    else {
      resolved.single_path = []
    }

    if (msg.direct !== undefined) {
      resolved.direct = msg.direct;
    }
    else {
      resolved.direct = 0
    }

    return resolved;
    }
};

module.exports = hybrid_astar_path;

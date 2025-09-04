// Auto-generated. Do not edit!

// (in-package planning_msgs.msg)


"use strict";

const _serializer = _ros_msg_utils.Serialize;
const _arraySerializer = _serializer.Array;
const _deserializer = _ros_msg_utils.Deserialize;
const _arrayDeserializer = _deserializer.Array;
const _finder = _ros_msg_utils.Find;
const _getByteLength = _ros_msg_utils.getByteLength;
let hybrid_astar_path = require('./hybrid_astar_path.js');

//-----------------------------------------------------------

class hybrid_astar_paths {
  constructor(initObj={}) {
    if (initObj === null) {
      // initObj === null is a special case for deserialization where we don't initialize fields
      this.Path = null;
      this.ReachTarget = null;
      this.path_type = null;
    }
    else {
      if (initObj.hasOwnProperty('Path')) {
        this.Path = initObj.Path
      }
      else {
        this.Path = [];
      }
      if (initObj.hasOwnProperty('ReachTarget')) {
        this.ReachTarget = initObj.ReachTarget
      }
      else {
        this.ReachTarget = false;
      }
      if (initObj.hasOwnProperty('path_type')) {
        this.path_type = initObj.path_type
      }
      else {
        this.path_type = 0;
      }
    }
  }

  static serialize(obj, buffer, bufferOffset) {
    // Serializes a message object of type hybrid_astar_paths
    // Serialize message field [Path]
    // Serialize the length for message field [Path]
    bufferOffset = _serializer.uint32(obj.Path.length, buffer, bufferOffset);
    obj.Path.forEach((val) => {
      bufferOffset = hybrid_astar_path.serialize(val, buffer, bufferOffset);
    });
    // Serialize message field [ReachTarget]
    bufferOffset = _serializer.bool(obj.ReachTarget, buffer, bufferOffset);
    // Serialize message field [path_type]
    bufferOffset = _serializer.int32(obj.path_type, buffer, bufferOffset);
    return bufferOffset;
  }

  static deserialize(buffer, bufferOffset=[0]) {
    //deserializes a message object of type hybrid_astar_paths
    let len;
    let data = new hybrid_astar_paths(null);
    // Deserialize message field [Path]
    // Deserialize array length for message field [Path]
    len = _deserializer.uint32(buffer, bufferOffset);
    data.Path = new Array(len);
    for (let i = 0; i < len; ++i) {
      data.Path[i] = hybrid_astar_path.deserialize(buffer, bufferOffset)
    }
    // Deserialize message field [ReachTarget]
    data.ReachTarget = _deserializer.bool(buffer, bufferOffset);
    // Deserialize message field [path_type]
    data.path_type = _deserializer.int32(buffer, bufferOffset);
    return data;
  }

  static getMessageSize(object) {
    let length = 0;
    object.Path.forEach((val) => {
      length += hybrid_astar_path.getMessageSize(val);
    });
    return length + 9;
  }

  static datatype() {
    // Returns string type for a message object
    return 'planning_msgs/hybrid_astar_paths';
  }

  static md5sum() {
    //Returns md5sum for a message object
    return '4c408671c8cab89dffada5af01250031';
  }

  static messageDefinition() {
    // Returns full string definition for message
    return `
    ##hybrid_astar_paths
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
    `;
  }

  static Resolve(msg) {
    // deep-construct a valid message object instance of whatever was passed in
    if (typeof msg !== 'object' || msg === null) {
      msg = {};
    }
    const resolved = new hybrid_astar_paths(null);
    if (msg.Path !== undefined) {
      resolved.Path = new Array(msg.Path.length);
      for (let i = 0; i < resolved.Path.length; ++i) {
        resolved.Path[i] = hybrid_astar_path.Resolve(msg.Path[i]);
      }
    }
    else {
      resolved.Path = []
    }

    if (msg.ReachTarget !== undefined) {
      resolved.ReachTarget = msg.ReachTarget;
    }
    else {
      resolved.ReachTarget = false
    }

    if (msg.path_type !== undefined) {
      resolved.path_type = msg.path_type;
    }
    else {
      resolved.path_type = 0
    }

    return resolved;
    }
};

module.exports = hybrid_astar_paths;

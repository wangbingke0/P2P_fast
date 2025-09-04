
planning
============

## 简介

本项目为有关小车避障决策规划算法的实现。路径规划阶段采用DP（动态规划）进行决策，而QP（二次规划）则用于路径的优化。在速度规划方面，同样采用DP动态规划进行决策，QP二次规划用于速度的优化。
通过结合速度规划和路径规划，实现了一条能够满足小车动力学约束并能够躲避障碍物的可行路径解决方案。

## 目录结构

```shell
planning/
├── msg 
├── include
│   └── play_path.cpp
│   └── play_path.hpp
├── src
│   └── main.cpp
├── text
├── CMakeLists.txt
├── package.xml
├── yaml_config.yaml
└── README.md
```

### 目录文件功能说明
msg：   存放自定义消息类型

include：
        play_path.cpp ：算法主要cpp文件，包含算法各函数的实现。

        play_path.hpp ：算法主要头文件，包含算法各个变量的声明及头文件的引用。

src： 
        main.cpp      ：主函数

text：  测试文本，供测试数据可视化

yaml_config.yaml：变量声明与赋值

## 节点启动指令
    source devel/setup.bash
    rosrun play_path play_path1

## 节点依赖
    此节点需要定位信息及感知模块的障碍物输出信息
    source devel/setup.bash
    roslaunch ugv_position ugv_position.launch

    source devel/setup.bash
    roslaunch object_detection object_detection.launch

    source devel/setup.bash
    roslaunch object_tracking test.launch




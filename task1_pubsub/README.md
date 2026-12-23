# 任务1：自定义消息发布 / 订阅

## 功能
- 发布方在话题 `two_ints` 上发布自定义消息 `TwoInts`（字段 `num1`、`num2`）。
- 订阅方订阅该话题，计算 `num1 + num2` 并打印到终端。

## 目录结构
```
task1_pubsub/
├── msg/TwoInts.msg      # 自定义消息定义
├── src/publisher.cpp    # 发布方节点
├── src/subscriber.cpp    # 订阅方节点
├── CMakeLists.txt
└── package.xml
```

## 编译与运行（Ubuntu 22.04 + ROS2 Humble）
```bash
# 1. 放入工作空间
mkdir -p ~/ros2_ws/src
cp -r task1_pubsub ~/ros2_ws/src/

# 2. 编译
cd ~/ros2_ws
colcon build --packages-select task1_pubsub
source install/setup.bash

# 3. 终端1：运行发布方
ros2 run task1_pubsub publisher

# 4. 终端2：运行订阅方
ros2 run task1_pubsub subscriber
```

## 预期现象
订阅方终端周期性打印：
```
[INFO] [subscriber]: 收到 num1=0, num2=100, 和=100
[INFO] [subscriber]: 收到 num1=1, num2=101, 和=102
...
```

## 常用命令排查
```bash
ros2 topic list                 # 查看话题
ros2 topic echo /two_ints       # 直接查看话题消息
ros2 interface show task1_pubsub/msg/TwoInts
```

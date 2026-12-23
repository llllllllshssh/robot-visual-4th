# 视觉组 26 届入队第四次考核 · ROS2 作业

> 环境：Ubuntu 22.04 + ROS2 Humble（Ubuntu 24.04 对应 Jazzy，代码通用）。
> 语言：C++（rclcpp / rclcpp_action）。

## 目录结构
```
ros2_visual_assignment/
├── task1_pubsub/              # 任务1：自定义消息发布 / 订阅
│   ├── msg/TwoInts.msg
│   ├── src/publisher.cpp
│   ├── src/subscriber.cpp
│   ├── CMakeLists.txt
│   ├── package.xml
│   └── README.md
├── task2_action_counter/       # 任务2：Action 计数器（含取消）
│   ├── action/CountUp.action
│   ├── src/count_up_server.cpp
│   ├── src/count_up_client.cpp
│   ├── CMakeLists.txt
│   ├── package.xml
│   └── README.md
├── notes/                     # 考核要求的笔记与问答题
│   ├── 任务1_API笔记.md
│   ├── 任务2_API笔记与问答.md
│   └── 任务3_通信原理笔记.md
└── screenshots/               # 实跑截图（命名见该目录 README）
```

## 编译总览
```bash
mkdir -p ~/ros2_ws/src
cp -r task1_pubsub task2_action_counter ~/ros2_ws/src/
cd ~/ros2_ws
colcon build --packages-select task1_pubsub task2_action_counter
source install/setup.bash
```

## 需要提交到 GitHub 的内容（对照考核要求）
1. **完整代码**：两个功能包（含 `.msg` / `.action`、服务端、客户端、CMakeLists、package.xml）。
2. **运行截图**：
   - 任务1：发布方、订阅方求和打印；
   - 任务2：正常完成（target=5）、非法目标（target=0）、进阶取消（target=10 第 3 次反馈后取消）。
3. **README**：每个包写清如何编译、运行（已在各包 README 内）。
4. **笔记**：`notes/` 下三份，记录用到的类、方法、回调、参数、返回值；并回答 Goal/Feedback/Result 区别、为何用 Action、ROS2 是否必须及优势。
5. **作业文档**：附上 GitHub 仓库链接（建仓库后把链接填到这里）。

## GitHub 仓库链接
```
https://github.com/llllllllshssh/robot-visual-4th
```

## 验收用例速查
| 任务 | 命令 | 预期 |
|---|---|---|
| 任务1 | `ros2 run task1_pubsub publisher` + `ros2 run task1_pubsub subscriber` | 订阅方周期打印 num1、num2 与和 |
| 任务2 正常 | `ros2 run task2_action_counter count_up_server`，客户端 `... count_up_client 5` | 收到 1→5，SUCCEEDED，final_count=5 |
| 任务2 非法 | 客户端 `... count_up_client 0` | 目标被拒绝 |
| 任务2 取消 | 客户端 `... count_up_client 10 3` | 第 3 次反馈后 CANCELED，返回实际计数 |

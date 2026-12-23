# 任务2：Action 计数器

## 功能
- 自定义 Action 接口 `CountUp`：目标 `target`、结果 `final_count`、反馈 `current_count`。
- 服务端提供 Action `/count_up`：从 1 开始每秒计数一次，实时反馈进度；`target <= 0` 拒绝执行。
- 客户端从命令行读取目标数字，打印目标是否被接受、每次反馈、最终状态与结果。
- 进阶：客户端收到指定次数反馈后可主动取消，服务端停止计数并返回实际计数，状态记为 `CANCELED`。

## 目录结构
```
task2_action_counter/
├── action/CountUp.action        # 自定义 Action 接口
├── src/count_up_server.cpp      # Action 服务端
├── src/count_up_client.cpp      # Action 客户端
├── CMakeLists.txt
└── package.xml
```

## 编译与运行（Ubuntu 22.04 + ROS2 Humble）
```bash
mkdir -p ~/ros2_ws/src
cp -r task2_action_counter ~/ros2_ws/src/
cd ~/ros2_ws
colcon build --packages-select task2_action_counter
source install/setup.bash
```

**终端1：启动服务端**
```bash
ros2 run task2_action_counter count_up_server
```

**终端2：按验收用例运行客户端**

| 用例 | 命令 | 预期表现 |
|---|---|---|
| 正常完成 target=5 | `ros2 run task2_action_counter count_up_client 5` | 依次收到 1、2、3、4、5，最终 `SUCCEEDED, final_count=5` |
| 非法目标 target=0 | `ros2 run task2_action_counter count_up_client 0` | 目标被拒绝，不开始计数 |
| 进阶：第 3 次反馈后取消 | `ros2 run task2_action_counter count_up_client 10 3` | 收到第 3 次反馈后取消，客户端打印 `CANCELED`，结果为实际计数（不要求恰好等于 3） |

## 接口定义
```
# CountUp.action
int32 target        # Goal：要数到的数字
---
int32 final_count   # Result：实际数到的数字
---
int32 current_count # Feedback：当前数到的数字
```

## 常用命令排查
```bash
ros2 action list                          # 查看 Action
ros2 action info /count_up                # 查看服务端/客户端信息
ros2 interface show task2_action_counter/action/CountUp
```

# 任务2 API 笔记（Action 服务端 / 客户端）与问答题

## 一、Action 是什么
Action 是 ROS2 中面向**长时间运行任务**的通信方式：客户端发一个目标（Goal），服务端执行过程中持续反馈进度（Feedback），结束后返回最终结果（Result），并且**支持取消**。它可以理解为"带进度反馈和取消机制的服务调用"。

## 二、服务端用到的类与回调

### 1. `rclcpp_action::create_server<Action>(节点, 名字, 目标回调, 取消回调, 接受回调)`
| 项目 | 说明 |
|---|---|
| 作用 | 创建 Action 服务端 |
| 模板参数 | Action 类型，如 `CountUp` |
| 参数② | Action 名字，如 `"/count_up"` |
| 返回值 | `Server<Action>::SharedPtr` |

### 2. 服务端四个回调

| 回调 | 函数签名 | 什么时候被调用 | 返回值 |
|---|---|---|---|
| `handle_goal` | `(const GoalUUID&, std::shared_ptr<const Goal>)` | 客户端发来目标时 | `GoalResponse::ACCEPT_AND_EXECUTE`（接受）/ `REJECT`（拒绝） |
| `handle_cancel` | `(const std::shared_ptr<GoalHandle>)` | 客户端请求取消时 | `CancelResponse::ACCEPT`（同意取消）/ `REJECT` |
| `handle_accepted` | `(const std::shared_ptr<GoalHandle>)` | 目标被接受后 | 无；这里通常另起线程执行任务，避免阻塞回调 |
| `execute`（自定义执行函数） | `(const std::shared_ptr<GoalHandle>)` | 在独立线程里真正跑计数逻辑 | 无 |

### 3. 执行器（Executor）
| 项目 | 说明 |
|---|---|
| 作用 | 负责调度节点上的各类回调（目标、取消、反馈、结果等） |
| 本任务用法 | 服务端 `main` 中使用 `rclcpp::executors::MultiThreadedExecutor`（多线程执行器），把节点加入后 `spin()`。相比默认单线程执行器，多线程能保证**取消回调被及时调度**，不会被计数线程阻塞 |

### 4. `GoalHandle`（目标句柄）常用方法
| 方法 | 作用 |
|---|---|
| `get_goal()` | 取出客户端发来的 Goal 数据 |
| `publish_feedback(反馈)` | 向客户端发布当前进度 |
| `succeed(结果)` | 任务正常完成，状态置为 SUCCEEDED |
| `canceled(结果)` | 任务被取消，状态置为 CANCELED |
| `abort(结果)` | 任务异常中止，状态置为 ABORTED |
| `is_canceling()` | 查询是否已收到取消请求，循环里据此停止计数 |

## 三、客户端用到的类与方法

### 1. `rclcpp_action::create_client<Action>(节点, 名字)`
创建 Action 客户端，返回 `Client<Action>::SharedPtr`。

### 2. 客户端主要方法
| 方法 | 作用 |
|---|---|
| `wait_for_action_server(超时)` | 阻塞等待服务端上线，超时返回 false |
| `async_send_goal(goal, send_options)` | 异步发送目标，立即返回 |
| `async_cancel_goal(goal_handle)` | 主动请求取消当前目标 |

### 3. 取消的触发方式（定时器 + 标志位）
| 项目 | 说明 |
|---|---|
| 标志位 | `cancel_requested_`（是否需要取消）、`cancel_sent_`（取消是否已发出，避免重复发送） |
| 定时器 | `create_wall_timer(100ms, check_cancel)`：每 100ms 检查一次；**不在反馈回调里直接发取消**，避免回调重入导致取消请求发不出去 |
| `check_cancel()` | 满足"已请求、未发送、句柄有效"三个条件时，调用 `async_cancel_goal` 发起取消，并传入取消受理回调 |

### 4. `SendGoalOptions` 三个客户端回调
| 回调 | 什么时候被调用 | 作用 |
|---|---|---|
| `goal_response_callback` | 服务端答复目标是否接受时 | 拿到 `goal_handle`；为空表示被拒绝 |
| `feedback_callback` | 服务端每次发布反馈时 | 更新进度；本任务在此判断是否发起取消 |
| `result_callback` | 任务结束（成功/取消/中止）时 | 读取最终状态与结果 |

### 5. `WrappedResult` 与结果状态
`result.code` 取值：
- `ResultCode::SUCCEEDED`：成功；
- `ResultCode::CANCELED`：被取消；
- `ResultCode::ABORTED`：服务端中止；
- `result.result->final_count`：最终结果数据。

## 四、问答题

### Q1：Goal、Feedback、Result 有什么区别？

| 部分 | 方向 | 含义 | 出现次数 | 类比 |
|---|---|---|---|---|
| Goal（目标） | 客户端 → 服务端 | 这次任务要做什么（数到几） | 一次 | 下单时告诉商家要几份 |
| Feedback（反馈） | 服务端 → 客户端 | 执行过程中的实时进度 | 多次 | 商家播报"正在做 1/5、2/5" |
| Result（结果） | 服务端 → 客户端 | 任务结束后的最终结果 | 一次 | 商家交付最终成品 |

一句话：**Goal 是请求，Feedback 是过程进度，Result 是最终交付**。

### Q2：这个计数器为什么适合用 Action，而不是像任务1那样只用一个 Topic？

1. **长流程需要进度反馈**：计数是每秒一次、持续若干秒的过程，Topic 是单向数据通道，没有"任务进度回流"的概念；Action 的 Feedback 专门承载过程进度。
2. **需要最终结果并确认状态**：计数器完成后要返回 `final_count`，并区分成功/取消/中止；Topic 发完即丢，没有状态回执。
3. **需要可取消**：进阶要求第 3 次反馈后主动停止计数，Action 原生提供取消机制（`async_cancel_goal` + `is_canceling`）；普通 Topic 没有取消协议。
4. **任务与结果绑定**：Action 把"目标—进度—结果"绑成一个完整的任务会话，而 Topic 上的消息彼此独立、无会话关联。

> 什么时候用 Topic：单纯单向广播数据（如传感器数据、状态播报），不需要回执、不需要取消、不需要最终结果。
> 什么时候用 Action：耗时任务、需要进度反馈、可取消、需要最终结果。

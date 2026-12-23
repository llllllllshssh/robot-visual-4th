// 任务2 Action 客户端：命令行传入目标数字，发送目标并打印反馈与最终结果
// 用法：
//   ros2 run task2_action_counter count_up_client <target>            正常计数到 target
//   ros2 run task2_action_counter count_up_client <target> <n>        收到第 n 次反馈后主动取消（进阶）
#include <rclcpp/rclcpp.hpp>
#include <rclcpp_action/rclcpp_action.hpp>
#include <task2_action_counter/action/count_up.hpp>

#include <memory>
#include <string>

using namespace std::chrono_literals;

using CountUp = task2_action_counter::action::CountUp;
using GoalHandleCountUp = rclcpp_action::ClientGoalHandle<CountUp>;
using CancelResponse = typename rclcpp_action::Client<CountUp>::CancelResponse;

class CountUpClient : public rclcpp::Node
{
public:
  CountUpClient(int target, int cancel_after)
      : Node("count_up_client"), target_(target), cancel_after_(cancel_after),
        feedback_count_(0), cancel_requested_(false), cancel_sent_(false)
  {
    client_ = rclcpp_action::create_client<CountUp>(this, "/count_up");
    // 定时器：不在反馈回调里直接发取消请求（避免回调重入），由定时器统一触发
    cancel_timer_ = this->create_wall_timer(100ms, std::bind(&CountUpClient::check_cancel, this));
  }

  void send_goal()
  {
    if (!client_->wait_for_action_server(std::chrono::seconds(5))) {
      RCLCPP_ERROR(this->get_logger(), "Action 服务端未上线");
      rclcpp::shutdown();
      return;
    }

    auto goal_msg = CountUp::Goal();
    goal_msg.target = target_;

    auto send_options = rclcpp_action::Client<CountUp>::SendGoalOptions();
    send_options.goal_response_callback =
        std::bind(&CountUpClient::goal_response_callback, this, std::placeholders::_1);
    send_options.feedback_callback =
        std::bind(&CountUpClient::feedback_callback, this, std::placeholders::_1, std::placeholders::_2);
    send_options.result_callback =
        std::bind(&CountUpClient::result_callback, this, std::placeholders::_1);

    client_->async_send_goal(goal_msg, send_options);
  }

private:
  rclcpp_action::Client<CountUp>::SharedPtr client_;
  rclcpp::TimerBase::SharedPtr cancel_timer_;
  int target_;
  int cancel_after_;      // 收到第几次反馈后取消；<=0 表示不取消
  int feedback_count_;
  bool cancel_requested_;  // 反馈回调里置位，表示需要取消
  bool cancel_sent_;       // 取消请求是否已发出，避免重复发送
  std::shared_ptr<GoalHandleCountUp> goal_handle_;

  // 目标是否被服务端接受
  void goal_response_callback(const GoalHandleCountUp::SharedPtr &goal_handle)
  {
    if (!goal_handle) {
      RCLCPP_WARN(this->get_logger(), "目标被服务端拒绝");
      return;
    }
    goal_handle_ = goal_handle;
    RCLCPP_INFO(this->get_logger(), "目标已被接受");
  }

  // 每次收到进度反馈
  void feedback_callback(const GoalHandleCountUp::SharedPtr,
                         const std::shared_ptr<const CountUp::Feedback> feedback)
  {
    feedback_count_++;
    RCLCPP_INFO(this->get_logger(), "收到第 %d 次反馈: current_count=%d",
                feedback_count_, feedback->current_count);

    // 进阶：达到指定反馈次数，只置标志位，由定时器发起取消
    if (cancel_after_ > 0 && feedback_count_ == cancel_after_ && goal_handle_) {
      cancel_requested_ = true;
    }
  }

  // 定时器回调：检查是否需要发起取消（在 executor 线程内执行，避免反馈回调重入）
  void check_cancel()
  {
    if (!cancel_requested_ || cancel_sent_ || !goal_handle_) {
      return;
    }
    cancel_sent_ = true;
    RCLCPP_INFO(this->get_logger(), "达到取消条件，发起取消请求...");
    try {
      client_->async_cancel_goal(
          goal_handle_,
          [](CancelResponse::SharedPtr resp) {
            if (resp) {
              RCLCPP_INFO(rclcpp::get_logger("cancel_cb"), "服务端已受理取消请求");
            }
          });
    } catch (const std::exception & e) {
      RCLCPP_WARN(this->get_logger(), "取消请求异常: %s", e.what());
    }
  }

  // 最终结果回调
  void result_callback(const GoalHandleCountUp::WrappedResult &result)
  {
    switch (result.code) {
      case rclcpp_action::ResultCode::SUCCEEDED:
        RCLCPP_INFO(this->get_logger(), "SUCCEEDED, final_count=%d", result.result->final_count);
        break;
      case rclcpp_action::ResultCode::CANCELED:
        RCLCPP_INFO(this->get_logger(), "CANCELED, 实际计数=%d", result.result->final_count);
        break;
      case rclcpp_action::ResultCode::ABORTED:
        RCLCPP_WARN(this->get_logger(), "ABORTED, 实际计数=%d", result.result->final_count);
        break;
      default:
        RCLCPP_INFO(this->get_logger(), "未知结果状态");
        break;
    }
    rclcpp::shutdown();
  }
};

int main(int argc, char **argv)
{
  rclcpp::init(argc, argv);
  if (argc < 2) {
    RCLCPP_INFO(rclcpp::get_logger("main"), "用法: %s <target> [cancel_after]", argv[0]);
    return 1;
  }

  int target = std::stoi(argv[1]);
  int cancel_after = (argc >= 3) ? std::stoi(argv[2]) : 0;  // 不传则不取消

  auto node = std::make_shared<CountUpClient>(target, cancel_after);
  node->send_goal();
  rclcpp::spin(node);
  return 0;
}

// 任务2 Action 服务端：/count_up，从 1 开始每秒计数，反馈进度，可被取消
#include <rclcpp/rclcpp.hpp>
#include <rclcpp/executors/multi_threaded_executor.hpp>
#include <rclcpp_action/rclcpp_action.hpp>
#include <task2_action_counter/action/count_up.hpp>

#include <thread>
using namespace std::chrono_literals;

using CountUp = task2_action_counter::action::CountUp;
using GoalHandleCountUp = rclcpp_action::ServerGoalHandle<CountUp>;

class CountUpServer : public rclcpp::Node
{
public:
  CountUpServer() : Node("count_up_server")
  {
    using namespace std::placeholders;
    action_server_ = rclcpp_action::create_server<CountUp>(
        this, "/count_up",
        std::bind(&CountUpServer::handle_goal, this, _1, _2),
        std::bind(&CountUpServer::handle_cancel, this, _1),
        std::bind(&CountUpServer::handle_accepted, this, _1));
  }

private:
  rclcpp_action::Server<CountUp>::SharedPtr action_server_;

  // 收到目标：判断是否接受。target 必须大于 0，否则拒绝
  rclcpp_action::GoalResponse handle_goal(
      const rclcpp_action::GoalUUID & /*uuid*/,
      std::shared_ptr<const CountUp::Goal> goal)
  {
    if (goal->target <= 0) {
      RCLCPP_WARN(this->get_logger(), "拒绝目标: target=%d（必须大于 0）", goal->target);
      return rclcpp_action::GoalResponse::REJECT;
    }
    RCLCPP_INFO(this->get_logger(), "接受目标: target=%d", goal->target);
    return rclcpp_action::GoalResponse::ACCEPT_AND_EXECUTE;
  }

  // 收到取消请求
  rclcpp_action::CancelResponse handle_cancel(
      const std::shared_ptr<GoalHandleCountUp> /*goal_handle*/)
  {
    RCLCPP_INFO(this->get_logger(), "收到取消请求");
    return rclcpp_action::CancelResponse::ACCEPT;
  }

  // 目标被接受：另起线程执行计数，避免阻塞回调
  void handle_accepted(const std::shared_ptr<GoalHandleCountUp> goal_handle)
  {
    std::thread{std::bind(&CountUpServer::execute, this, std::placeholders::_1), goal_handle}.detach();
  }

  // 真正执行计数的逻辑
  void execute(const std::shared_ptr<GoalHandleCountUp> goal_handle)
  {
    const auto goal = goal_handle->get_goal();
    auto feedback = std::make_shared<CountUp::Feedback>();
    auto result = std::make_shared<CountUp::Result>();
    rclcpp::Rate loop_rate(1);  // 每秒计数一次
    int count = 0;

    for (int i = 1; i <= goal->target; ++i) {
      // 若已被请求取消，停止计数，返回当前实际计数，状态记为 CANCELED
      if (goal_handle->is_canceling()) {
        result->final_count = count;
        goal_handle->canceled(result);
        RCLCPP_INFO(this->get_logger(), "已取消，实际计数=%d", count);
        return;
      }

      count = i;
      feedback->current_count = count;
      goal_handle->publish_feedback(feedback);  // 反馈当前进度
      RCLCPP_INFO(this->get_logger(), "反馈 current_count=%d", count);
      loop_rate.sleep();
    }

    result->final_count = count;
    goal_handle->succeed(result);  // 正常完成，状态记为 SUCCEEDED
    RCLCPP_INFO(this->get_logger(), "计数完成，final_count=%d", count);
  }
};

int main(int argc, char **argv)
{
  rclcpp::init(argc, argv);
  auto node = std::make_shared<CountUpServer>();
  // 多线程执行器：保证取消回调能被及时调度，不被计数线程阻塞
  rclcpp::executors::MultiThreadedExecutor executor;
  executor.add_node(node);
  executor.spin();
  rclcpp::shutdown();
  return 0;
}

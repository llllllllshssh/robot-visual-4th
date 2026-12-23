// 任务1 发布方：在话题 "two_ints" 上发布自定义消息 TwoInts
#include <rclcpp/rclcpp.hpp>
#include <task1_pubsub/msg/two_ints.hpp>

#include <chrono>
using namespace std::chrono_literals;

class TwoIntsPublisher : public rclcpp::Node
{
public:
  TwoIntsPublisher() : Node("two_ints_publisher"), num1_(0), num2_(100)
  {
    // 创建发布者：话题名 two_ints，队列长度 10
    publisher_ = this->create_publisher<task1_pubsub::msg::TwoInts>("two_ints", 10);
    // 每 500ms 触发一次定时器回调
    timer_ = this->create_wall_timer(500ms, std::bind(&TwoIntsPublisher::timer_callback, this));
  }

private:
  void timer_callback()
  {
    auto msg = task1_pubsub::msg::TwoInts();
    msg.num1 = num1_++;
    msg.num2 = num2_++;
    publisher_->publish(msg);
    RCLCPP_INFO(this->get_logger(), "发布: num1=%d, num2=%d", msg.num1, msg.num2);
  }

  rclcpp::Publisher<task1_pubsub::msg::TwoInts>::SharedPtr publisher_;
  rclcpp::TimerBase::SharedPtr timer_;
  int num1_;
  int num2_;
};

int main(int argc, char **argv)
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<TwoIntsPublisher>());
  rclcpp::shutdown();
  return 0;
}

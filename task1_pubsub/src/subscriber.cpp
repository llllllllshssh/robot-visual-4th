// 任务1 订阅方：订阅 "two_ints"，计算 num1+num2 并打印
#include <rclcpp/rclcpp.hpp>
#include <task1_pubsub/msg/two_ints.hpp>

class TwoIntsSubscriber : public rclcpp::Node
{
public:
  TwoIntsSubscriber() : Node("two_ints_subscriber")
  {
    // 创建订阅者：话题名 two_ints，队列长度 10，收到消息即进入回调
    subscription_ = this->create_subscription<task1_pubsub::msg::TwoInts>(
        "two_ints", 10,
        std::bind(&TwoIntsSubscriber::topic_callback, this, std::placeholders::_1));
  }

private:
  void topic_callback(const task1_pubsub::msg::TwoInts::SharedPtr msg) const
  {
    RCLCPP_INFO(this->get_logger(), "收到 num1=%d, num2=%d, 和=%d",
                msg->num1, msg->num2, msg->num1 + msg->num2);
  }

  rclcpp::Subscription<task1_pubsub::msg::TwoInts>::SharedPtr subscription_;
};

int main(int argc, char **argv)
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<TwoIntsSubscriber>());
  rclcpp::shutdown();
  return 0;
}


// this is a subscriber node to receive  ads1115 analog value with ros2 jazzy the node executable is sub.

// below are the the standard headers
#include <memory>

// below are the client library and the msgs headers
#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/int32.hpp"

using std::placeholders::_1;

class Adssubscriber : public rclcpp::Node
{
  public:
    Adssubscriber()
    : Node("analog_subscriber")
    {
        // th the subscriber is created
      subscription_ = this->create_subscription<std_msgs::msg::Int32>(
      "ads_data", 10, std::bind(&Adssubscriber::topic_callback, this, _1));
    }

  private:
    void topic_callback(const std_msgs::msg::Int32 & msg) const
    {
   // data gets received and logged
      RCLCPP_INFO(this->get_logger(), "I receive Analog value: '%i'", msg.data);
    }
    rclcpp::Subscription<std_msgs::msg::Int32>::SharedPtr subscription_;
};

int main(int argc, char * argv[])
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<Adssubscriber>());
  rclcpp::shutdown();
  return 0;
}
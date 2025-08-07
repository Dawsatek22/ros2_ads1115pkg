// this is a node to publish ads1115 analog value with ros2 jazzy the node executable is pub.

// below are the the standard headers


#include <memory>
// below are the client library and the msgs headers

#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/int32.hpp"

// below are the header for the ads1115 module
#include <wiringPi.h>
#include <ads1115.h>

using namespace std::chrono_literals;



class Adspublisher : public rclcpp::Node {

public:
    Adspublisher() : Node("ads_publisher"), count_(0) {
       //  the ads1115 module is initialised.
    ads1115Setup(100, 0x48); // 100 is the base pin number, 0x48 is the I2C address of the ADS1115
        publisher_ = this->create_publisher<std_msgs::msg::Int32>("ads_data", 10);
        timer_ = this->create_wall_timer(500ms, std::bind(&Adspublisher::timer_callback, this));

    }

private:
    void timer_callback() {
        int val  = analogRead(100);
        int adc_val  = val*4096/32767; // min and max value ar set to publish
        auto message = std_msgs::msg::Int32();
        message.data = adc_val;
         // data gets publish and logged
        RCLCPP_INFO(this->get_logger(), "Publishing Analog value of: '%i'", message.data);
        publisher_->publish(message);
    }
    rclcpp::TimerBase::SharedPtr timer_;
    rclcpp::Publisher<std_msgs::msg::Int32>::SharedPtr publisher_;
    size_t count_;
};

int main(int argc, char * argv[]) {
rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<Adspublisher>());
    rclcpp::shutdown();
    return 0;
}
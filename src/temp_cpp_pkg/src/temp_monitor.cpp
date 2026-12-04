#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/float64.hpp"

class TempMonitor : public rclcpp::Node
{
public:
    TempMonitor() : Node("temp_monitor")
    {
        subscription_ = this->create_subscription<std_msgs::msg::Float64>(
            "temperature", 10,
            std::bind(&TempMonitor::listenerCallback, this, std::placeholders::_1));
    }

private:
    void listenerCallback(const std_msgs::msg::Float64::SharedPtr msg)
    {
        if (msg->data > 40.0)
        {
            RCLCPP_WARN(this->get_logger(), "UYARI! Sıcaklık yüksek: %.1f", msg->data);
        }
        else
        {
            RCLCPP_INFO(this->get_logger(), "Normal: %.1f", msg->data);
        }
    }

    rclcpp::Subscription<std_msgs::msg::Float64>::SharedPtr subscription_;
};

int main(int argc, char **argv)
{
    rclcpp::init(argc, argv);
    auto node = std::make_shared<TempMonitor>();
    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}
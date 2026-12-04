#include <cmath>
#include <random>
#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/float64.hpp"

class TempSensor : public rclcpp::Node
{
public:
    TempSensor() : Node("temp_sensor"), gen_(std::random_device{}()), dist_(20.0, 40.0)
    {
        publisher_ = this->create_publisher<std_msgs::msg::Float64>("temperature", 10);
        timer_ = this->create_wall_timer(
            std::chrono::seconds(1),
            std::bind(&TempSensor::timerCallback, this));
    }

private:
    void timerCallback()
    {
        auto msg = std_msgs::msg::Float64();
        msg.data = std::round(dist_(gen_) * 10.0) / 10.0;
        publisher_->publish(msg);
        RCLCPP_INFO(this->get_logger(), "Gönderildi: %.1f", msg.data);
    }

    rclcpp::Publisher<std_msgs::msg::Float64>::SharedPtr publisher_;
    rclcpp::TimerBase::SharedPtr timer_;
    std::mt19937 gen_;
    std::uniform_real_distribution<double> dist_;
};

int main(int argc, char **argv)
{
    rclcpp::init(argc, argv);
    auto node = std::make_shared<TempSensor>();
    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}
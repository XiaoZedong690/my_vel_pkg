#include <rclcpp/rclcpp.hpp>
#include <geometry_msgs/msg/twist.hpp>

int main(int argc, char **argv)
{
    rclcpp::init(argc, argv);
    // 创建一个节点，节点名为"velocity_command_node"
    auto node = std::make_shared<rclcpp::Node>("velocity_command_node");
    // 创建一个发布器，发布geometry_msgs::msg::Twist类型的消息，主题名为"cmd_vel"，队列大小为10
    auto vel_pub = node->create_publisher<geometry_msgs::msg::Twist>("/cmd_vel", 10);

    geometry_msgs::msg::Twist vel_msg; // 创建一个Twist消息对象，用于存储速度指令
    vel_msg.linear.x = 0.1;
    vel_msg.linear.y = 0.1;
    vel_msg.linear.z = 0.0;
    vel_msg.angular.x = 0.0;
    vel_msg.angular.y = 0.0;
    vel_msg.angular.z = 0.0;

    rclcpp::Rate loop_rate(30); // 设置循环频率为30Hz
    while (rclcpp::ok())
    {
        vel_pub->publish(vel_msg); // 发布消息
        loop_rate.sleep();         // 控制循环频率为30Hz
    }

    rclcpp::shutdown();

    return 0;
}
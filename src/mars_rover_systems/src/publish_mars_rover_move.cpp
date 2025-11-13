#include <rclcpp/rclcpp.hpp>
// import the ROS2 C++ libraries
#include <geometry_msgs/msg/twist.hpp>
// import the Twist interface from the geometry_msgs package

class MoveRoverNode : public rclcpp::Node
{
public:
    MoveRoverNode() : Node("move_rover_node")
    {
        // Here you have the class constructor
        // call Node constructor to initialize the Node object
        // the parameter you pass is the node name
        
        // create the publisher object
        // in this case, the publisher will publish on /cmd_vel Topic with a queue size of 10 messages.
        // use the Twist message for /cmd_vel Topic
        publisher_ = this->create_publisher<geometry_msgs::msg::Twist>("/cmd_vel", 10);

        auto timer_period = std::chrono::milliseconds(500);
        // create a timer sending two parameters:
        // - the duration between 2 callbacks (0.5 seconds)
        // - the timer function (timer_callback)
        timer_ = this->create_wall_timer(timer_period, std::bind(&MoveRoverNode::timer_callback, this));
    }

private:
    rclcpp::Publisher<geometry_msgs::msg::Twist>::SharedPtr publisher_;
    rclcpp::TimerBase::SharedPtr timer_;
    
    void timer_callback()
    {
        // Here you have the callback method
        // create a Twist message
        auto msg = geometry_msgs::msg::Twist();
        // define the linear x-axis velocity of /cmd_vel Topic parameter to 0.5
        msg.linear.x = 0.5;
        // define the angular z-axis velocity of /cmd_vel Topic parameter to 0.5
        msg.angular.z = 0.5;
        // Publish the message to the Topic
        publisher_->publish(msg);
        // Display the message on the console
        RCLCPP_INFO(this->get_logger(), "Publishing: linear.x=%.2f, angular.z=%.2f", msg.linear.x, msg.angular.z);
    }
};

int main(int argc, char **argv)
{
    // initialize the ROS communication
    rclcpp::init(argc, argv);
    // declare the node constructor
    auto simple_publisher = std::make_shared<MoveRoverNode>();
    // pause the program execution, waits for a request to kill the node (ctrl+c)
    rclcpp::spin(simple_publisher);
    // shutdown the ROS communication
    rclcpp::shutdown();
    return 0;
}
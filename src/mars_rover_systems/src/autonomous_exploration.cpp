#include <cmath>
#include <tf2/LinearMath/Quaternion.h>
#include <tf2/LinearMath/Matrix3x3.h>
#include <rclcpp/rclcpp.hpp>
#include <nav_msgs/msg/odometry.hpp> 
#include <sensor_msgs/msg/laser_scan.hpp>
#include <rclcpp/qos.hpp>
#include <algorithm>

class AutoExploreNode : public rclcpp::Node
{
public:
    AutoExploreNode(const std::string& node_name_ = "autonomous_exploration_node")
        : Node(node_name_), node_name_(node_name_)
    {
        // Subscribe to the image topic
        odom_subscription_ = this->create_subscription<nav_msgs::msg::Odometry>(
            "/odom",
            1,
            std::bind(&AutoExploreNode::odom_callback, this, std::placeholders::_1));

            auto qos = rclcpp::QoS(10).reliability(rclcpp::ReliabilityPolicy::Reliable);  // is the most used to read LaserScan data
        
        laser_subscriber_ = this->create_subscription<sensor_msgs::msg::LaserScan>(
            "/laser_scan",
            qos,
            std::bind(&AutoExploreNode::laserscan_callback, this, std::placeholders::_1)
        );

        publisher_ = this->create_publisher<geometry_msgs::msg::Twist>("/cmd_vel", 10);

        RCLCPP_INFO(this->get_logger(), "%s Ready...", node_name_.c_str());
    }

private:
    std::string node_name_;
    rclcpp::Subscription<nav_msgs::msg::Odometry>::SharedPtr odom_subscription_;
    rclcpp::Subscription<sensor_msgs::msg::LaserScan>::SharedPtr laser_subscriber_;
    rclcpp::Publisher<geometry_msgs::msg::Twist>::SharedPtr publisher_;
    float current_position_x_;
    float current_position_y_;
    float distance_from_origin_;
    double yaw_;

    void laserscan_callback(const sensor_msgs::msg::LaserScan::SharedPtr &msg)
    {
        // Find the minimum distance in the ranges array
        float min_distance = *std::min_element(msg->ranges.begin(), msg->ranges.end());
        int obstacle_index;
        /*
        // If the min_distance is less than half a meter, find the index of the laser detecting the object
        if (min_distance < 0.5)
        {
    
            for (i=msg->ranges.begin(); i != msg->ranges.end(); i++)
            {
                if (msg->ranges[i] == min_distance)
                {
                     obstacle_index = i;
                }
            }

            // Find angle of the laser reading index detecting the obstacle
            float angle_of_index = msg->angle_min + (obstacle_index * msg->angle_increment);

            //Add code to move based on angle
        }
        */

        // Log the minimum distance value
        RCLCPP_INFO(this->get_logger(), "Minimum distance: %.2f meters", min_distance);
    }

    void odom_callback(const nav_msgs::msg::Odometry::SharedPtr &msg)
    {
        current_position_x_ = msg->pose.pose.position.x;
        current_position_y_ = msg->pose.pose.position.y;

        // Calculate the distance from the origin (0,0)
        distance_from_origin_ = std::sqrt(current_position_x_ * current_position_x_ + current_position_y_ * current_position_y_);
        RCLCPP_INFO(this->get_logger(), "Distance from origin: %.2f meters", distance_from_origin_);

        // Calculate the yaw (orientation around the z-axis)
        tf2::Quaternion q(
            msg->pose.pose.orientation.x,
            msg->pose.pose.orientation.y,
            msg->pose.pose.orientation.z,
            msg->pose.pose.orientation.w);

        tf2::Matrix3x3 m(q);

        double roll, pitch;

        m.getRPY(roll, pitch, yaw_);
        
        // If distance from origin is greater than 5 meters, call return_to_origin()
        if (distance_from_origin_ > 5)
        {
            return_to_origin();
        }
        else
        {
            explore();
        }
    }

    void return_to_origin()
    {
        auto action = geometry_msgs::msg::Twist();

        // Calculate the desired angle to the origin
        double desired_yaw = std::atan2(-current_position_y_, -current_position_x_);

        // Calculate the difference between current yaw and desired yaw
        double yaw_error = desired_yaw - yaw_;

        // Normalize the yaw error to the range [-pi, pi]
        yaw_error = std::fmod(yaw_error + M_PI, 2 * M_PI) - M_PI;

        // If the yaw error is significant, rotate towards the origin
        if (std::abs(yaw_error) > 0.1)  // 0.1 radians threshold for orientation
        {
            action.angular.z = yaw_error > 0 ? 0.5 : -0.5;
            RCLCPP_INFO(this->get_logger(), "Turning towards origin. Yaw error: %.2f", yaw_error);
        }
        else
        {
            // If oriented towards the origin, move forward
            action.linear.x = 0.5;
            RCLCPP_INFO(this->get_logger(), "Heading towards origin.");
        }
    }

    void explore()
    {
        // Here you have the callback method
        // create a Twist message
        auto msg = geometry_msgs::msg::Twist();
        // define the linear x-axis velocity of /cmd_vel Topic parameter to 0.5
        msg.linear.x = 0.5;
        // define the angular z-axis velocity of /cmd_vel Topic parameter to 0.5
        msg.angular.z = 0.2;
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
    auto auto_explore_node = std::make_shared<AutoExploreNode>();
    // pause the program execution, waits for a request to kill the node (ctrl+c)
    rclcpp::spin(auto_explore_node);
    // shutdown the ROS communication
    rclcpp::shutdown();
    return 0;
}
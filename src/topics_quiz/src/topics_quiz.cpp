#include "rclcpp/rclcpp.hpp"
// import the LaserScan module from sensor_msgs interface
#include "sensor_msgs/msg/laser_scan.hpp"
// import Quality of Service library, to set the correct profile and reliability to read sensor data.
#include "rclcpp/qos.hpp"
#include <algorithm>

class MarsRoverNavigationNode : public rclcpp::Node
{
public:
    ObstacleDetectorNode(const std::string& node_name = "topics_quiz_node")
        : Node(node_name), node_name_(node_name)
    {

        

        RCLCPP_INFO(this->get_logger(), "%s Ready...", node_name_.c_str());
    }

private:
    std::string node_name
    
};

int main(int argc, char * argv[])
{
    rclcpp::init(argc, argv);
    auto node = std::make_shared<MarsRoverNavigationNode>();
    
    // Process initial odometry to detect rover's starting position
    rclcpp::spin_some(node);
    
    // Check if rover needs to move to a known waypoint initially
    if (!node->is_at_position(node->get_home_position()) && 
        !node->is_at_position(node->get_pickup_position())) {
        RCLCPP_INFO(node->get_logger(), "Initial position unknown. Moving to home base.");
        // Set home as initial target if not at a known location
    }
    
    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}
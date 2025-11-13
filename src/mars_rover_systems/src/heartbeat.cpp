#include "rclcpp/rclcpp.hpp"
#include <chrono>
#include <thread>
#include <memory>

int main(int argc, char** argv)
{
    // initialize the ROS communication
    rclcpp::init(argc, argv);
    
    // Create a node
    auto node = std::make_shared<rclcpp::Node>("mars_rover_1");

    int i = 0;
    int max_i = 50;
    while (i < max_i) {
        i++;
        auto ros_time_stamp = node->get_clock()->now();
        // print a message to the terminal using ROS2 logging
        RCLCPP_INFO(node->get_logger(), "%d:Mars rover 1 is alive...Time(nanoseconds=%ld, clock_type=ROS_TIME)", 
                    i, ros_time_stamp.nanoseconds());
        // Wait for 1 second
        std::this_thread::sleep_for(std::chrono::seconds(1));
    }

    // shutdown the ROS communication
    rclcpp::shutdown();
    return 0;
}
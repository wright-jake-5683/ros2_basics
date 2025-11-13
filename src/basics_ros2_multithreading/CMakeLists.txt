cmake_minimum_required(VERSION 3.8)
project(basics_ros2_multithreading)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# find dependencies
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(sensor_msgs REQUIRED)
find_package(geometry_msgs REQUIRED)
find_package(std_srvs REQUIRED)
find_package(cv_bridge REQUIRED)
find_package(OpenCV REQUIRED)

# Include directories
include_directories(include)

# Create executables
add_executable(function src/function.cpp)
ament_target_dependencies(function rclcpp)

add_executable(function2 src/function2.cpp)
ament_target_dependencies(function2 rclcpp)

add_executable(callback_function src/callback_function.cpp)
ament_target_dependencies(callback_function rclcpp)

add_executable(callback_spinonce_function src/callback_spinonce_function.cpp)
ament_target_dependencies(callback_spinonce_function rclcpp)

add_executable(plant_detector src/plant_detector.cpp)
ament_target_dependencies(plant_detector 
	rclcpp
	sensor_msgs 
	geometry_msgs 
	std_srvs 
	cv_bridge 
	OpenCV
)

# Add executables
add_executable(plant_detector_multithreading src/plant_detector_multithreading.cpp)
add_executable(plant_detector_multithreading_callbackgroups src/plant_detector_multithreading_callbackgroups.cpp)
#add_executable(green_detector_node src/green_detector_node.cpp)
#add_executable(green_test src/green_test.cpp)

ament_target_dependencies(plant_detector_multithreading
  rclcpp
  std_msgs
  std_srvs
  sensor_msgs
  geometry_msgs
  cv_bridge
  OpenCV
)

ament_target_dependencies(plant_detector_multithreading_callbackgroups
  rclcpp
  std_msgs
  std_srvs
  sensor_msgs
  geometry_msgs
  cv_bridge
  OpenCV
)

#ament_target_dependencies(green_detector_node
#  rclcpp
#  std_msgs
#  sensor_msgs
#  cv_bridge
#  OpenCV
#)

#ament_target_dependencies(green_test
#  rclcpp
#  std_msgs
#)

# Install executables
install(TARGETS
  function
  function2
  callback_function
  callback_spinonce_function
  plant_detector
  plant_detector_multithreading
  plant_detector_multithreading_callbackgroups
  #green_detector_node
  #green_test
  DESTINATION lib/${PROJECT_NAME}
)


# Install header files
install(DIRECTORY
  include/
  DESTINATION include/
)

# Install launch files
install(DIRECTORY
  launch
  DESTINATION share/${PROJECT_NAME}
)


if(BUILD_TESTING)
  find_package(ament_lint_auto REQUIRED)
  set(ament_cmake_copyright_FOUND TRUE)
  set(ament_cmake_cpplint_FOUND TRUE)
  ament_lint_auto_find_test_dependencies()
endif()

ament_package()
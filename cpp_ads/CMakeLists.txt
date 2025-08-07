cmake_minimum_required(VERSION 3.8)
project(cpp_ads)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# find dependencies
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(std_msgs REQUIRED)
add_executable(pub src/ads_pub.cpp)
target_link_libraries(pub  wiringPi)

ament_target_dependencies(pub rclcpp std_msgs)


add_executable(sub src/ads_sub.cpp)
target_link_libraries(sub  wiringPi)
ament_target_dependencies(sub rclcpp std_msgs)



install( TARGETS 
sub
pub
  DESTINATION lib/${PROJECT_NAME}
)
ament_package()

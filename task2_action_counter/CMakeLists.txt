cmake_minimum_required(VERSION 3.8)
project(task2_action_counter)

if(NOT CMAKE_CXX_STANDARD)
  set(CMAKE_CXX_STANDARD 17)
endif()

find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(rclcpp_action REQUIRED)
find_package(rosidl_default_generators REQUIRED)

# 生成 Action 接口
rosidl_generate_interfaces(${PROJECT_NAME}
  "action/CountUp.action"
)

add_executable(count_up_server src/count_up_server.cpp)
ament_target_dependencies(count_up_server rclcpp rclcpp_action)

add_executable(count_up_client src/count_up_client.cpp)
ament_target_dependencies(count_up_client rclcpp rclcpp_action)

# 链接本包生成的 Action 类型支持库
rosidl_get_typesupport_target(cpp_typesupport_target ${PROJECT_NAME} "rosidl_typesupport_cpp")
target_link_libraries(count_up_server "${cpp_typesupport_target}")
target_link_libraries(count_up_client "${cpp_typesupport_target}")

install(TARGETS count_up_server count_up_client
  DESTINATION lib/${PROJECT_NAME})

ament_package()

cmake_minimum_required(VERSION 3.8)
project(task1_pubsub)

if(NOT CMAKE_CXX_STANDARD)
  set(CMAKE_CXX_STANDARD 17)
endif()

find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(rosidl_default_generators REQUIRED)

# 生成自定义消息接口
rosidl_generate_interfaces(${PROJECT_NAME}
  "msg/TwoInts.msg"
)

add_executable(publisher src/publisher.cpp)
ament_target_dependencies(publisher rclcpp)

add_executable(subscriber src/subscriber.cpp)
ament_target_dependencies(subscriber rclcpp)

# 让节点可链接本包生成的消息类型支持库
rosidl_get_typesupport_target(cpp_typesupport_target ${PROJECT_NAME} "rosidl_typesupport_cpp")
target_link_libraries(publisher "${cpp_typesupport_target}")
target_link_libraries(subscriber "${cpp_typesupport_target}")

install(TARGETS publisher subscriber
  DESTINATION lib/${PROJECT_NAME})

ament_package()

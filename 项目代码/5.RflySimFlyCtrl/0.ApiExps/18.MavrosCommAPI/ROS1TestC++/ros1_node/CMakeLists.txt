cmake_minimum_required(VERSION 3.0.2)
project(ros1_node)

add_compile_options(-std=c++14)

find_package(catkin REQUIRED
    roscpp
    std_msgs
    mavros_msgs
    )
catkin_package(
#  INCLUDE_DIRS include
#  LIBRARIES ros1_node
#  CATKIN_DEPENDS other_catkin_pkg
#  DEPENDS system_lib
)
include_directories(
 include
 ${catkin_INCLUDE_DIRS}
)


add_executable(${PROJECT_NAME} src/ros1_node.cpp)

add_dependencies(${PROJECT_NAME} ${${PROJECT_NAME}_EXPORTED_TARGETS} ${catkin_EXPORTED_TARGETS})

 target_link_libraries(${PROJECT_NAME}
   ${catkin_LIBRARIES}
 )


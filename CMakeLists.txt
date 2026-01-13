cmake_minimum_required(VERSION 3.0)
project(gazebo_depth_to_ply)

find_package(gazebo REQUIRED)
find_package(PCL REQUIRED)

include_directories(${GAZEBO_INCLUDE_DIRS} ${PCL_INCLUDE_DIRS})
link_directories(${GAZEBO_LIBRARY_DIRS} ${PCL_LIBRARY_DIRS})
add_definitions(${GAZEBO_CXX_FLAGS})

add_executable(depth_to_ply src/depth_to_ply.cpp)
target_link_libraries(depth_to_ply ${GAZEBO_LIBRARIES} ${PCL_LIBRARIES})


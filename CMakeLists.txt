cmake_minimum_required(VERSION 3.22.1)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

project(ouster-driver)

find_package(OpenDDS REQUIRED)

add_library(dds_messages)

opendds_target_sources(dds_messages 
  PUBLIC 
    include/dds/msg/Message.idl
)

target_link_libraries(dds_messages 
  PUBLIC 
    OpenDDS::Dcps
)

add_library(driver STATIC 
  include/parse/parse-packet.cpp 
  include/parse/parse-packet.h 
  include/parse/packet/packet_components.h 
  include/parse/packet/point.h 
  include/parse/lidar-config.h 

  include/packets/rx-socket.cpp 
  include/packets/rx-socket.h 

  include/dds/dds.h 
  include/dds/dds_par.h 
  include/dds/dds.cpp 
  include/dds/logger/logger_par.h 
  include/dds/logger/logger_par.cpp 
  include/dds/lidar/imu_par.h 
  include/dds/lidar/imu_par.cpp 
  include/dds/lidar/pc_par.h 
  include/dds/lidar/pc_par.cpp
)

target_link_libraries(driver PRIVATE dds_messages)

target_include_directories(driver 
  PUBLIC 
  ${CMAKE_CURRENT_SOURCE_DIR}/include
)

add_executable(main src/main.cpp)
target_link_libraries(main 
  PRIVATE 
    driver 
    dds_messages 
    OpenDDS::Rtps 
    OpenDDS::Rtps_Udp)

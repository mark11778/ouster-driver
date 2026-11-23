cmake_minimum_required(VERSION 3.22.1)
project(test)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(OpenDDS REQUIRED)

add_library(dds_messages)

opendds_target_sources(dds_messages 
  PUBLIC 
    msg/Message.idl
)

target_link_libraries(dds_messages 
  PUBLIC 
    OpenDDS::Dcps
)

add_library(logger 
  STATIC 
    logger.h 
    logger.cpp
)

target_link_libraries(logger PRIVATE dds_messages)

add_executable(pub main.cpp)

target_link_libraries(pub 
  PRIVATE 
    logger 
    dds_messages 
    OpenDDS::Rtps 
    OpenDDS::Rtps_Udp
)

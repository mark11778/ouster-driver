cmake_minimum_required(VERSION 3.22.1)
project(ouster-driver)


add_library(driver STATIC 
  include/parse/parse-packet.cpp 
  include/parse/parse-packet.h 
  include/parse/packet/packet_components.h 
  include/packets/rx-socket.cpp 
  include/packets/rx-socket.h)

target_include_directories(driver PUBLIC include/)

add_executable(main include/main.cpp)
target_link_libraries(main PRIVATE driver)

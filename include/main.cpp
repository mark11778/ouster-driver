#include <iostream>

#include "packets/rx-socket.h"
#include "parse/packet/packet_components.h"

#include "parse/parse-packet.h"

int main() {
  IMU_parse imu{};

  // attempt to get the data for the point clouds
  int size = sizeof(lidar_packet::Header);
  size += sizeof(lidar_packet::Footer);
  int col = sizeof(lidar_packet::Column_Header);
  col += sizeof(lidar_packet::Column_Block) * 128;
  size += col * 16;

  std::cout << "Packets will be of size : " << size << std::endl;

  int port = 7503;
  std::string local_ip = "192.168.1.17";
  std::string sensor_ip = "";

  RX_sock rxs{port, local_ip, sensor_ip, size};
  std::cout << " created rx socket" << std::endl;

  if(rxs.connect() != 0) {
    std::cerr << " failed to connect received an error return code \n";
    return -1;
  }

  std::cout << " connected to socket" << std::endl;
  rxs.set_num_packets(1000);
  std::cout << "attempt to accept packets\n";
  rxs.set_connection(true);

  rxs.set_callback([&imu](std::string_view raw) {
    imu.parse(raw);
  });

  rxs.start_listening();
  return 0;
}

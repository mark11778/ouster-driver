#include <iostream>

#include "parse/parse-packet.h"
#include "packets/rx-socket.h"
#include "dds/logger/logger.h"

// constexpr LiDAR_logger ll;
// constexpr RX_sock rx;
// constexpr IMU_parse imu;

int main () {
 // LiDAR_logger ll;
 // RX_sock rx;
 // IMU_parse imu;


  // intialize logger
  LiDAR_logger ll{};
  ll.publish_msg("Intialized Logger", "INFO");

  // intialize rx-socket
  ll.publish_msg("Intializing rx-socket", "INFO");
  int size {sizeof(lidar_packet::Header)};
  size += sizeof(lidar_packet::Footer);
  int col{sizeof(lidar_packet::Column_Header)};
  col += sizeof(lidar_packet::Column_Block) * 128;
  size += col * 16;

  int port = 7503;
  std::string sensor_ip = "";
  std::string local_ip = "192.168.1.17";
  RX_sock rx{port, local_ip, sensor_ip, size};
 
  if(rx.connect() != 0) {
    ll.publish_msg("Failed to connected; received an error return code\n", "ERROR");
    return -1;
  }
  ll.publish_msg("finished rx-socket intialization", "INFO");

  // intialize parse-packet
  ll.publish_msg("intializing packet parser", "INFO");
  IMU_parse imu{};

  rx.set_num_packets(1000);
  rx.set_connection(true);

  rx.set_callback([&imu](std::string_view raw) {
      imu.parse(raw);
  });

  rx.start_listening();
  return 0;
}

#include <iostream>

#include "parse/parse-packet.h"
#include "packets/rx-socket.h"
#include "dds/dds.h"
#include "dds/lidar/pc_par.h"

int main (int argc, char* argv[]) {
  // DDS_mng dds_mnger{};
  DDS::DomainParticipantFactory_var dpf =
    TheParticipantFactoryWithArgs(argc, argv);

  //IMU_parse imu{};
  PC_par lid{};
  LiDAR_parse pointcloud{lid};
  //dds_mnger.start_imu_topic(imu);


  // intialize rx-socket
  // dds_mnger.send_log("Intializing rx-socket", "INFO");
  int size {sizeof(lidar_packet::Header)};
  size += sizeof(lidar_packet::Footer);
  int col{sizeof(lidar_packet::Column_Header)};
  col += sizeof(lidar_packet::Column_Block) * 128;
  size += col * 16;

  int port = 7502;
  std::string sensor_ip = "";
  std::string local_ip = "192.168.1.17";
  RX_sock rx{port, local_ip, sensor_ip, size};
 
  if(rx.connect() != 0) {
    // dds_mnger.send_log("Failed to connected; received an error return code\n", "ERROR");
    return -1;
  }
  // dds_mnger.send_log("finished rx-socket intialization", "INFO");

  // intialize parse-packet
  //dds_mnger.send_log("intializing packet parser", "INFO");

  rx.set_num_packets(100000000);
  rx.set_connection(true);

  // rx.set_callback([&dds_mnger](std::string_view raw) {
  //     dds_mnger.send_imu(raw);
  // });

   rx.set_callback([&pointcloud](std::string_view raw) {
       pointcloud.parse(raw);
   });

  rx.start_listening();
  return 0;
}

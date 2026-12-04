#include <iostream>

#include "parse/parse-packet.h"
#include "packets/rx-socket.h"
#include "dds/lidar/pc_par.h"


void start_logger() {
  ;
}

void start_imu() {
  IMU_par imu_top{};
  IMU_parse imu_data{imu_top};

  int size {sizeof(lidar_packet::DataBlock)};

  int port = 7503;
  std::string sensor_ip = "";
  std::string local_ip = "192.168.1.17";
  RX_sock rx{port, local_ip, sensor_ip, size};

  if(rx.connect() != 0) {
    // dds_mnger.send_log("Failed to connected; received an error return code\n", "ERROR");
    return;
  }
  rx.set_num_packets(-1);
  rx.set_connection(true);
}

void start_pointcloud() {
  PC_par lid{};
  LiDAR_parse pointcloud{lid};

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
    return;
  }
  rx.set_num_packets(-1);
  rx.set_connection(true);

  rx.set_callback([&pointcloud](std::string_view raw) {
      pointcloud.parse(raw);
  });

  rx.start_listening();
}

int main (int argc, char* argv[]) {
  // DDS_mng dds_mnger{};
  DDS::DomainParticipantFactory_var dpf =
    TheParticipantFactoryWithArgs(argc, argv);

  //IMU_parse imu{};
  //dds_mnger.start_imu_topic(imu);
  start_pointcloud();


  // intialize rx-socket
  // dds_mnger.send_log("Intializing rx-socket", "INFO");
 
  // dds_mnger.send_log("finished rx-socket intialization", "INFO");

  // intialize parse-packet
  //dds_mnger.send_log("intializing packet parser", "INFO");


  // rx.set_callback([&dds_mnger](std::string_view raw) {
  //     dds_mnger.send_imu(raw);
  // });

  return 0;
}

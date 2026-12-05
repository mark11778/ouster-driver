#include <iostream>
#include <thread>

#include "parse/parse-packet.h"
#include "packets/rx-socket.h"
#include "dds/lidar/pc_par.h"



DDS::DomainParticipantFactory_var dpf;

void start_logger() {
  ;
}

void start_imu() {
  IMU_par imu_top{dpf};
  IMU_parse imu{imu_top};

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

  rx.set_callback([&imu](std::string_view raw) {
      imu.parse(raw);
  });

  rx.start_listening();
}

void start_pointcloud() {
  PC_par pc_top{dpf};
  LiDAR_parse pointcloud{pc_top};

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

int main(int argc, char* argv[]) {
    dpf = TheParticipantFactoryWithArgs(argc, argv);

    if (argc < 2) {
        std::cerr << "Specify imu or lidar\n";
        return 1;
    }

    std::string mode = argv[1];

    if (mode == "imu") {
        start_imu();
    } else if (mode == "lidar") {
        start_pointcloud();
    }

    return 0;
}

#include <iostream>
#include <cstring>
#include <memory>
#include <string_view>

// #include <dds/DCPS/Service_Participant.h>

#include "packet/packet_components.h"


class IMU_parse {
  public:
    IMU_parse() {

    }
    lidar_packet::DataBlock* parse(std::string_view raw);

  private:
    void publish_data(lidar_packet::DataBlock*);
    void printpkt(const lidar_packet::DataBlock*) const;
};

// class LiDAR_parse {
//   public:
//     LiDAR_pkt();
//     lidar_packet::LiDAR_pkt* parse(std::string_view);
// 
//   private:
//     void publish_data(lidar_packet::Lidar_pkt*);
// };


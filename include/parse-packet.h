#include <iostream>

#include <dds/DCPS/Service_Participant.h>

#include "packet/packet_components.h"

struct LiDAR_col final {
  lidar_packet::Column_Header;
  lidar_packet::Column_Block blk[128];
}__attribute((packed));


struct LiDAR_pkt final {
  lidar_packet::Header hdr;
  LiDAR_col cols[16];
  lidar_packet::Footer ftr;
}__attribute__((packed));

static_assert(sizeof(LiDAR_pkt) == 24832);

class IMU_parse {
  public:
    IMU_parse() {

    }
    *lidar_packet::DataBlock parse(std::string_view raw);

  private:
    void publish_data(*lidar_packet::DataBlock);
};

class LiDAR_parse {
  public:
    LiDAR_pkt(int hor_cnt, int res) : hor_cnt_(hor_cnt), res_(res);
    *LiDAR_pkt parse(std::string_view);

  private:
    int hor_cnt_;
    int res_;
    void publish_data(*Lidar_pkt);
};


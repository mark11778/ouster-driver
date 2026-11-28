#pragma once

#include <iostream>
#include <cstring>
#include <memory>
#include <string_view>
#include <cmath>
#include <vector>

#include "parse/packet/packet_components.h"
#include "parse/packet/point.h"
#include "parse/lidar-config.h"

#include "dds/lidar/pc_par.h"


class IMU_parse {
  public:
    IMU_parse() {

    }
    lidar_packet::DataBlock* parse(std::string_view raw);

  private:
    void publish_data(lidar_packet::DataBlock*);
    void printpkt(const lidar_packet::DataBlock*) const;
};


class LiDAR_parse {

  public:
    LiDAR_parse(PC_par& pc_topic) : 
      pc_topic_(pc_topic) {
      cloud_.resize(1024*128);
      std::cout << "Cloud size: " << cloud_.size()
        << " Capacity: " << cloud_.capacity()
        << '\n';
    };
    void parse(std::string_view);
 
  private:
    int pkt_cnt_{};
    std::vector<point> cloud_{};
    uint16_t cur_frame_{};
    PC_par& pc_topic_;

    void printpkt(const lidar_packet::LiDAR_pkt*);
    void calc_point(
      const lidar_packet::LiDAR_col* const
    );
    void clear_frame();
    void publish_data();
};


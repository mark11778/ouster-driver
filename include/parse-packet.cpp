#include "parse-packet.h"

*lidar_packet::DataBlock IMU_parse::IMU_parse(std::string_view raw) {
  struct *lidar_packet::DataBlock out = new lidar_packet::DataBlock{};
  memeset(out, 0, sizeof(out));
  std::memcpy(out, raw, sizeof(out));
  return out;
}

*LiDAR_pkt LiDAR_parse::parse(std::string_view raw) {
  *LiDAR_pkt out = new LiDAR_pkt{};
  std::memcpy(out, raw, sizeof(out));
  return out;
}

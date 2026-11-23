#include "parse-packet.h"

lidar_packet::DataBlock* IMU_parse::parse(std::string_view raw) {
  std::cout << " in imu parse\n";
  struct lidar_packet::DataBlock * out = new lidar_packet::DataBlock{};
  std::memset(out, 0, sizeof(*(out)));
  std::memcpy(out, raw.data(), sizeof(*(out)));
  printpkt(out);
  return out;
}

void IMU_parse::printpkt(const lidar_packet::DataBlock* val) const {
  std::cout << 
    "X acceleration : " << std::to_string(val->x_accel) << "\n" <<
    "Y acceleration : " << std::to_string(val->y_accel) << "\n" <<
    "Z acceleration : " << std::to_string(val->z_accel) << "\n" <<
    "X Angular Velocity: " << std::to_string(val->x_angVel) << "\n" <<
    "Y Angular Velocity: " << std::to_string(val->y_angVel) << "\n" <<
    "Z Angular Velocity: " << std::to_string(val->z_angVel) << "\n";

}

// *LiDAR_pkt LiDAR_parse::parse(std::string_view raw) {
//   *LiDAR_pkt out = new LiDAR_pkt{};
//   std::memcpy(out, raw, sizeof(out));
//   return out;
// }

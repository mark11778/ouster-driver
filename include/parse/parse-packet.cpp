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

constexpr double PI = 3.14159265358979323846;
constexpr double DEG_TO_RAD = PI / 180.0;

const double tx = LIDAR_TRANSFORM[0][3];
const double tz = LIDAR_TRANSFORM[2][3];

const double n = std::hypot(tx, tz);


void LiDAR_parse::calc_point(const lidar_packet::LiDAR_col* const col) {
  uint16_t measureID = col->hdr.MeasurementID;
  uint8_t STA = col->hdr.STA & 0x01;

  const double encoder = 2.0 * PI *
      (1.0 - static_cast<double>(measureID) / 1024.0);

  const double cos_encoder = std::cos(encoder);
  const double sin_encoder = std::sin(encoder);

  for (size_t i = 0; i < std::size(col->blk); ++i) {
    uint32_t w1 = col->blk[i].word1;
    uint32_t w2 = col->blk[i].word2;
    uint32_t w3 = col->blk[i].word3;

    uint32_t r = w1 & 0x7FFFF;
    uint8_t ref = w2 & 0xFF;
    uint16_t sig =(w2 >> 16) & 0xFFFF;
    uint16_t nir = w3 & 0xFFFF;
    uint8_t window = (w3 >> 24) & 0xFF;

    const double altitude = ALT_ANGLES.at(i) * DEG_TO_RAD;
    const double azimuth = -AZI_ANGLES.at(i) * DEG_TO_RAD;

    const double theta = encoder + azimuth;
    const double range = static_cast<double>(r) - n;

    const double x = range * std::cos(theta) * std::cos(altitude)
                    + tx * cos_encoder;

    const double y = range * std::sin(theta) * std::cos(altitude)
                    + tx * sin_encoder;

    const double z = range * std::sin(altitude) + tz;

    if (measureID >= 1024) return;

    const size_t idx = measureID * 128 + i;

    (cloud_)[idx].x = x * 0.001;
    (cloud_)[idx].y = y * 0.001;
    (cloud_)[idx].z = z * 0.001;
    (cloud_)[idx].reflectivity = ref;
  }
}

void LiDAR_parse::publish_data() {
  pc_topic_.publish_msg(cur_frame_, &cloud_);
}

void LiDAR_parse::clear_frame() {
  std::fill(cloud_.begin(), cloud_.end(), point{});
}

void LiDAR_parse::parse(std::string_view raw) {
  lidar_packet::LiDAR_pkt pkt{};
  std::memcpy(&pkt, raw.data(), sizeof(pkt));
  // printpkt(out);
  const uint16_t frameID = pkt.hdr.frameID;
  pkt_cnt_++;
  if (frameID != cur_frame_) {
    std::cout << "Frame: " << cur_frame_
      << " | Packets: " << pkt_cnt_
      << " | Next frame: " << frameID
      << '\n';
    pkt_cnt_ = 0;
    publish_data();
    clear_frame();
    cur_frame_= frameID;
  }

  for (const auto& col : pkt.cols) {calc_point(&col);}
 }

void LiDAR_parse::printpkt(const lidar_packet::LiDAR_pkt* val) {
  std::cout <<
    "FrameID : " << val->hdr.frameID << "\n" <<
    "Lower serial" << std::to_string(val->hdr.lowSer) << "\n";
}

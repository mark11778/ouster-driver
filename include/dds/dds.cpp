#include "dds/dds.h"

int DDS_mng::send_log(const std::string log_msg, const std::string log_level) {
  return ll_par_.publish_msg(log_msg, log_level);
}

int DDS_mng::send_imu(const std::string_view raw) {
  if(!imu_par_) return -1;

  return imu_par_->publish_msg(raw);
}

DDS_mng::DDS_mng() {
  // TODO: add checks for creation and participate status
  int ret = send_log("Intialized Logger", "INFO");

  if (ret != 0) {
    std::cerr << "FAILED TO CREATE LOGGER\n";
  }
}

void DDS_mng::start_imu_topic(IMU_parse p_imu) {
  // TODO: add checks for creation and participate status
  send_log("Initlaizing imu data stream", "DEBUG");
  imu_par_ = std::make_unique<IMU_par>(p_imu);
  send_log("Finished initlaizing imu data stream", "DEBUG");
}

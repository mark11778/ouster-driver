#pragma once 

#include "dds/dds_par.h"
#include "parse/parse-packet.h"

class IMU_par : public DDS_par {
  public:
    IMU_par(IMU_parse p_imu);
    ~IMU_par() override = default;

    int publish_msg(std::string_view);

  private:
    IMU_parse parser_;
    Lidar::IMUDataWriter_var writer_;
};

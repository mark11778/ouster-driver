#pragma once


#include <iostream>
#include <memory>
#include <string_view>
#include <string>

#include "dds/logger/logger_par.h"
#include "dds/lidar/imu_par.h"

class DDS_mng {
  public:
    DDS_mng();
    ~DDS_mng() {};

    int send_log(const std::string, const std::string);
    int send_imu(const std::string_view);

    void start_imu_topic(IMU_parse);

  private:
    LiDAR_logger_par ll_par_;
    std::unique_ptr<IMU_par> imu_par_;
};

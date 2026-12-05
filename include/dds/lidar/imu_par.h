#pragma once 

#include "dds/dds_par.h"


class IMU_par : public DDS_par {
  public:
    IMU_par(DDS::DomainParticipantFactory_var);
    ~IMU_par() override = default;

    int publish_msg(Lidar::IMU& msg);

  private:
    Lidar::IMUDataWriter_var writer_;
};

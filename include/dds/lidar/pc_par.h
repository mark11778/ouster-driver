#pragma once

#include "dds/dds_par.h"
#include "parse/packet/point.h"

class PC_par : public DDS_par {
  public:
    PC_par(DDS::DomainParticipantFactory_var);
    ~PC_par() override = default;

    int publish_msg(Lidar::PointCloud& pub);

  private:
    Lidar::PointCloudDataWriter_var writer_;
};

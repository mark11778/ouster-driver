#pragma once

#include "dds/dds_par.h"
#include "parse/packet/point.h"

class PC_par : public DDS_par {
  public:
    PC_par();
    ~PC_par() override = default;

    int publish_msg(
      const uint16_t frameID, 
      const std::vector<point> * const cloud
    );

  private:
    Lidar::PointCloudDataWriter_var writer_;
};

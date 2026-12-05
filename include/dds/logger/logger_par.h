#pragma once
#include "dds/dds_par.h"

// TODO: look into seeing if a map for log level would be faster
class LiDAR_logger_par : public DDS_par {
  public:
    LiDAR_logger_par(DDS::DomainParticipantFactory_var);
    ~LiDAR_logger_par() override = default;

    int publish_msg(std::string msg, std::string log_level);

  private:
    Logger::MessageDataWriter_var writer_;
};

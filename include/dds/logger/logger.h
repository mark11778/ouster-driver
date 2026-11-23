#include "MessageTypeSupportImpl.h"
#include "dds/dds_par.h"

#include <dds/DCPS/Service_Participant.h>
#include <dds/DCPS/Marked_Default_Qos.h>
#include <dds/DCPS/RTPS/RtpsDiscovery.h>
#include <dds/DCPS/StaticIncludes.h>

#include <iostream>

// TODO: look into seeing if a map for log level would be faster
class LiDAR_logger : public DDS_par {
  public:
    LiDAR_logger();

    ~LiDAR_logger() override = default;

    int publish_msg(std::string msg, std::string log_level);
};

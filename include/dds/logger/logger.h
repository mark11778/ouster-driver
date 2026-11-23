#include "MessageTypeSupportImpl.h"

#include <dds/DCPS/Service_Participant.h>
#include <dds/DCPS/Marked_Default_Qos.h>
#include <dds/DCPS/RTPS/RtpsDiscovery.h>
#include <dds/DCPS/StaticIncludes.h>

#include <iostream>

// TODO: look into seeing if a map for log level would be faster
class LiDAR_logger {
  public:
    LiDAR_logger();

    ~LiDAR_logger();

    int send_log(std::string msg, std::string log_level);
  private:
    std::string error_;
    Logger::MessageDataWriter_var writer_;
    DDS::DomainParticipantFactory_var dpf_;
    DDS::DomainParticipant_var par_;

};

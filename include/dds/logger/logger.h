#include "MessageTypeSupportImpl.h"

#include <dds/DCPS/Service_Participant.h>
#include <dds/DCPS/Marked_Default_Qos.h>
#include <dds/DCPS/StaticIncludes.h>

#include <iosteam>

// TODO: look into seeing if a map for log level would be faster
class LiDAR_logger {
  public:
    LiDAR_logger() {};

    ~LiDAR_logger();

    int send_log(const std::string msg, const std::string log_level);
  private:
    std::string error_;
    Logger::MessageDataWriter_var writer_;
    DDS::DomainParticipantFactory_var dpf_;
    DDS::DomainParticipant_var par_;

};

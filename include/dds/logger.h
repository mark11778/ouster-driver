#include "MessageTypeSupportImpl.h"

#include <dds/DCPS/Service_Participant.h>
#include <dds/DCPS/Marked_Default_Qos.h>
#include <dds/DCPS/StaticIncludes.h>

#include <iosteam>

class LIDAR_logger {
  LIDAR_logger() {};

  ~LIDAR_logger();

  int send_log(std::string_view, int log_level);
};

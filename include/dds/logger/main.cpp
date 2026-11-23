#include "logger.h"
#include <utility>
#include <unistd.h>
#include <iostream>


int main() {
  LiDAR_logger ll{};

  std::string msg = "Hello World!";
  std::string log_l = "INFO";
  while(true) {
    ll.send_log(msg, log_l);
    ACE_OS::sleep(5);
  }

  return 0;
}

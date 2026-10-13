#include <cstdint>

/*
 *
 * lock_static:
 * 2 most sig bits hold flags:
 * bit 1 - PPS lock 
 * bit 2 - NMEA lock
 */

#pragma push(pack, 1)
struct NMEA {
  uint32_t l_time;
  uint32_t h_time;
  uint32_t nmea_words[22];
  uint8_t lock_status;
  char reserved[3];


};
#pragma pop(pack)

static_assert(sizeof(NMEA) * 8 == 800);

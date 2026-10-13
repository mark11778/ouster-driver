#include <cstdint>

// STA field: only most sig bit was the 
// 1 - valid
// 0 - dropped or azimuth-masked

#pragma pack(push, 1)
struct Column_Header {
  // word 0
  uint32_t l_time;
  // word 1
  uint32_t h_time;
  //word 2 
  uint16_t MeasurementID;
  uint8_t STA;
  uint8_t reserved;

};
#pragma pack(pop)

static_assert(sizeof(Column_Header) * 8 == 96);

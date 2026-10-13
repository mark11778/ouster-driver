#include <cstdint>

#pragma pack(push, 1)
struct Header {
  // word 0
  char packetType[2];
  uint16_t frameID;
  // word 1
  char initID[3];
  uint8_t lowSer;
  // word 2
  uint32_t hiSer;
  // word 3
  uint8_t alertFlag;
  char reserved[3];
  // word 4
  uint8_t thermShutCount;
  uint8_t shotLimCount;
  uint8_t thermalState;
  uint8_t shotLimState;
  char reserced2[12];
  // word 5
};

#pragma pack(pop)

static_assert(sizeof(Header) * 8 == 256);

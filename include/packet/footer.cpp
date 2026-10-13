#include <cstdint>

#pragma push(pack, 1)
struct Footer {
  uint32_t reserved[6];
  uint32_t hCRC;
  uint32_t lCRC;
};
# pragma pop(pack)

static_assert(sizeof(Footer) * 8 == 256);

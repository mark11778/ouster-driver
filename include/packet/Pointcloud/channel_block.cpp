#include <cstdint>

/* RNG19_RFL8_SIG16_NIR16 format
 * 19 bits - Range Ret1
 * 8 bits - Reflectivity RET1 
 * 16 bits - Signal RET1 
 * 16 bits - NIR
 * 8 bits - Window
 */

#pragma push(pack, 1)
struct Column_Block {
  uint32_t word1;
  uint32_t word2;
  uint32_t word3;
};
#pragma pop(pack)

static_assert(sizeof(Column_Block) * 8 == 96);

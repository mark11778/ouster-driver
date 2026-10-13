#include <cstdint>

#pragma push(pack, 1)
struct DataBlock {
  uint64_t timeIMU;
  uint64_t timeAccel;
  uint64_t timeGyro;
  float x_accel;
  float y_accel;
  float z_accel;
  float x_angVel;
  float y_angVel;
  float z_angVel;
};
#pragma pop(pack)

static_assert(sizeof(DataBlock) * 8 == 384);

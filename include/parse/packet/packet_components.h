#pragma once

#include <cstdint>

namespace lidar_packet {
  struct Header final {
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
  }__attribute__((packed));

  static_assert(sizeof(Header) * 8 == 256);

  struct Footer final {
    uint32_t reserved[6];
    uint32_t hCRC;
    uint32_t lCRC;
  }__attribute__((packed));

  static_assert(sizeof(Footer) * 8 == 256);

  //------------------------------------------------------------------------------ 
  // Point cloud contents
  //------------------------------------------------------------------------------ 

  // STA field: only most sig bit was the 
  // 1 - valid
  // 0 - dropped or azimuth-masked

  struct Column_Header final {
    // word 0
    uint32_t l_time;
    // word 1
    uint32_t h_time;
    //word 2 
    uint16_t MeasurementID;
    uint8_t STA;
    uint8_t reserved;

  }__attribute__((packed));

  static_assert(sizeof(Column_Header) * 8 == 96);

  /* RNG19_RFL8_SIG16_NIR16 format
  * 19 bits - Range Ret1
  * 8 bits - Reflectivity RET1 
  * 16 bits - Signal RET1 
  * 16 bits - NIR
  * 8 bits - Window
  */

  struct Column_Block final {
    uint32_t word1;
    uint32_t word2;
    uint32_t word3;
  }__attribute__((packed));

  static_assert(sizeof(Column_Block) * 8 == 96);

  //------------------------------------------------------------------------------ 
  // IMU contents
  //------------------------------------------------------------------------------ 

  /*
  *
  * lock_static:
  * 2 most sig bits hold flags:
  * bit 1 - PPS lock 
  * bit 2 - NMEA lock
  */

  struct NMEA final {
    uint32_t l_time;
    uint32_t h_time;
    uint32_t nmea_words[22];
    uint8_t lock_status;
    char reserved[3];
  }__attribute__((packed));

  static_assert(sizeof(NMEA) * 8 == 800);

  struct DataBlock final {
    uint64_t timeIMU;
    uint64_t timeAccel;
    uint64_t timeGyro;
    float x_accel;
    float y_accel;
    float z_accel;
    float x_angVel;
    float y_angVel;
    float z_angVel;
  }__attribute__((packed));

  static_assert(sizeof(DataBlock) * 8 == 384);

  struct LiDAR_col final {
    Column_Header hdr;
    Column_Block blk[128];
  }__attribute((packed));


  struct LiDAR_pkt final {
    Header hdr;
    LiDAR_col cols[16];
    Footer ftr;
  }__attribute__((packed));

  static_assert(sizeof(LiDAR_pkt) == 24832);
} // lidar_packet namespace

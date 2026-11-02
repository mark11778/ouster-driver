# Ouster Driver (Packet to DDS message)

## Proposed pipeline

1.) UDP packet is received via socket 
  - Both IMU and PointCloud Data will be handled

2.) Packets are translated from network format to a defined struct format

3.) Struct is passed to a intermediate step
  - LEGACY IMU data can go straight to publish queue
  - PointCloud, needs to to be constructed, via frame ID, each LiDAR packet contains 16 channels 
  entire PointCloud can be assembled from 2-8 Packets
  - PointCloud data also requires transformations

4.) Writer class takes most update to date data from publish queue and publishes to a topic.
  - IMU and PointCloud are handled seperately

## External topic definitions

### IMU
topic: lidar_imu_data/
  float accel_x
  float accel_y
  float accel_z 
  float ang_x
  float ang_y
  float ang_z

All read time measurements were left out of topic messages due to large data requirements and minimal signfigants

### PointCloud
topic: lidar_pointcloud_data/
  @key uint16_t frame
  int status_flags
  Point points\[verital * horizontal\]

#### Points
struct:
  float x
  float y
  float z
  float nir



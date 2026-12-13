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


## Data flow diagrams


### IMU Node:
```mermaid
flowchart TD
    A[Ouster Sensor] -->|Port 7503| B(RX Socket)
    B --> |Raw Network data| D
    subgraph D [IMU Parse]
        F[Create DDS Msg] --> E[Populate DDS Msg]
    end 
    E -->|Domain 17| G[Publish data to DDS]
```

### PointCloud Node:
```mermaid
flowchart TD
    A[Ouster Sensor] -->|Port 7502| B(RX Socket)
    B --> |Raw Network data| D
    subgraph D [Pointcloud Parse]
        direction TD
        CK[Check Frame ID in MAP]
        AD[Create DDS MSG]
        CW[Create Work ticket]

        CK --> |Frame ID in Map| CW
        CK --> | Not | AD
        AD --> CW

        CW --> Z

        subgraph Z[ThreadPool]
            direction LR
            E[Worker 0] ~~~ |...| I[Worker N-1]
        end
        subgraph ZZ[Individual Worker]
            direction TD
            WT[Wait for ticket]
            PT[Pop Ticket from Q]
            PRO[Process data into protected location]
            UDP[Updated msg stats]
            PUB[No more Queued or active work for Frame]
            MV[DDS MSG to publish Q]
            SL[Sleep when Q empty]


            WT -->|Get Mutex| PT
            PT --> |Give up Mutex| PRO
            PRO --> |Get Mutex| UDP
            UDP --> PUB
            PUB --> MV
            UDP --> SL
            MV --> SL
            MV --> PT
            UDP --> PT
        end
        Z --> ZZ
    end 
    subgraph ZZZ[Publish Thread]
        TM[Take MSG from Publish Q]
        PB[publish message to DDS Network]
        TM --> PB
    end

    D --> ZZZ
```


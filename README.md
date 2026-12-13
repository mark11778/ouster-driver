# Ouster Driver (UDP Packet to DDS message)

## Setup commands

### Dependencies
Expects a version of OpenDDS to be configued for each script. Requires a cross compiled version of OpenDDS to be able to compile local code to pi.

```schell
./scripts/build.sh

./build/main imu -DCPSConfigFile config/rtps.ini
./build/main lidar -DCPSConfigFile config/rtps.ini
```

## External topic definitions
### IMU
Topic: imu_data
Domain: 18
```idl
  struct IMU {
    int64 time_create;
    int64 time_sent;

    int64 timeIMU;
    int64 timeACCEL;
    int64 timeGYRO;

    float x_accel;
    float y_accel;
    float z_accel;

    float x_angvel;
    float y_angvel;
    float z_angvel;
  };
```
### PointCloud
Topic: point_cloud
Domain: 17
```idl
  struct Point {
    float x;
    float y;
    float z;

    int8 ref;
  };

  @topic
  struct PointCloud {
    uint16 frame_id;
    int64 time_create;
    int64 time_sent;
    int64 time_sensor;

    Point cloud[1024*128];
  };
```


## Data flow diagrams


### IMU Node:
```mermaid
flowchart TD
    A[Ouster Sensor] -->|Port 7503| B[RX Socket]
    B --> |Raw Network data| D
    subgraph D [IMU Parse]
        F[Create DDS Msg] --> E[Populate DDS Msg]
    end 
    D -->|Domain 18| G[Publish data to DDS]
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


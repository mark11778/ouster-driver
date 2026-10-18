#include<string>
#include<cstring>
#include<iostream>
#include<cstdint>
#include<functional>
#include<string_view>

#include<arpa/inet.h>
#include<sys/socket.h>

class RX_sock  {
  public:

    using PacketHandler = std::function<void(std::string_view)>;

    RX_sock() = delete;

    RX_sock(int port, std::string in_ip, std::string sen_ip, int max) : 
      port_(port), local_ip_(in_ip), sensor_ip_(sen_ip), max_packet_(max) {};

    void set_callback(PacketHandler func) {
      callFunc_ = func;
    }

    void set_connection(bool t) {
      connected_ = t;
    }

    void set_num_packets(int val) {
      num_packs_ = val;
    }

    int connect();
    int status();

    void start_listening();

  private:
    int port_;
    std::string local_ip_;
    std::string sensor_ip_;
    int max_packet_;

    int num_packs_;

    int status_ = 0;
    bool connected_ = false;

    PacketHandler callFunc_ = nullptr;

    int in_sock_;
};

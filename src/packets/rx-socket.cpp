#include "packets/rx-socket.h"

int RX_sock::connect() {
  in_sock_ = socket(AF_INET, SOCK_DGRAM, 0);

  if (in_sock_ == -1) {
    std::cerr << "failed to create socket\n";
    return -1;
  }

  struct sockaddr_in addr;
  memset(&addr, 0, sizeof(addr));
  addr.sin_family = AF_INET;
  addr.sin_addr.s_addr = htonl(INADDR_ANY);
  addr.sin_port = htons(static_cast<uint16_t>(port_));

  int reuse = 1;
  if (setsockopt(in_sock_, SOL_SOCKET, SO_REUSEADDR, &reuse, sizeof(reuse)) == -1) {
    std::cerr << "failed to configure address reuse\n";
    return -1;
  }

  if (bind(in_sock_, reinterpret_cast<sockaddr*>(&addr), sizeof(addr)) == -1) {
    std::cerr << "failed to bind socket\n";
    return -1;
  }

  int buf_size = max_packet_;
  if (setsockopt(in_sock_, SOL_SOCKET, SO_RCVBUF, &buf_size, sizeof(buf_size)) == -1) {
    std::cerr << "failed to configure the receive buffer size\n";
    return -1;
  }

  struct timeval timeout {1,0};
  if (setsockopt(in_sock_, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof(timeout)) == -1) {
    std::cerr << "failed to configure the receive timeout\n";
    return -1;
  }

  connected_ = true;
  return 0;
}

//TODO: Implement
int RX_sock::status() {
  return 0;
}

void RX_sock::start_listening() {
  std::cout << "starting to accept packets \n";
  if (!connected_) {
    std::cout << "socket is not configured\n";
    return;
  }

  if(callFunc_ == nullptr) {
    std::cout << "Callback function is not defined\n";
    return;
  }

  char BUF[max_packet_];
  while(connected_ && num_packs_-- != 0) {
    auto packet_size = recv(in_sock_, BUF, sizeof(BUF), 0);
    std::string_view raw_data(BUF, packet_size);

    if (packet_size == -1) {
      std::cout << "timed out did not recieved any packets, will attempt " << num_packs_ <<" more times\n";
    } else {
      std::cout << "recieved a packet of size : " << packet_size << std::endl;
      if (callFunc_) {
        std::cout << "calling callback function \n";
        callFunc_(raw_data);
      }
    }
  }
}

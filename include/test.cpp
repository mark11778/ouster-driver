#include<cstdint>
#include<iostream>
#include<cstring>

#include <arpa/inet.h>
#include<sys/socket.h>

constexpr uint16_t MAX_PACKET = 9999; // bytes
char BUF[MAX_PACKET];

int main(int argc, char** argv) {
  int s = socket(AF_INET, SOCK_DGRAM, 0);

  if (s == -1) {
    std::cerr << "Failed to create socket\n";
    return s;
  }
  std::cout << "created socket" << std::endl;

  struct sockaddr_in addr;
  memset(&addr, 0, sizeof(addr));
  addr.sin_family = AF_INET;
  addr.sin_port = htons(7502);
  // inet_pton(AF_INET, "192.168.17.69", &addr.sin_addr));
  addr.sin_addr.s_addr = htonl(INADDR_ANY); // where to specifie in addr

  if (bind(s, (struct sockaddr*) &addr, sizeof(addr)) == -1) {
  std::cerr << "failed to bind socket\n";
  return -1;
  }

  // struct sockaddr_in lidar;
  // memset(&lidar, 0, sizeof(lidar));
  // lidar.sin_family = AF_INET;
  // lidar.sin_port = htons(7502);
  // lidar.sin_addr.s_addr = inet_addr("192.168.1.102"); // where to specifie in addr

  // connect(s, reinterpret_cast<sockaddr*>(&lidar), sizeof(lidar));

  std::cout << "Bind socket to ip and addr" << std::endl;

  int buf{};
  socklen_t s_buf = sizeof(buf);

  if(getsockopt(s, SOL_SOCKET, SO_RCVBUF,
    (void *) &buf, (socklen_t*) &s_buf) == 0) {
    if (buf < MAX_PACKET) {
      socklen_t s_max = sizeof(MAX_PACKET);
      if (setsockopt(s, SOL_SOCKET, SO_RCVBUF,
        (const void *) &MAX_PACKET, s_max) == -1) {
        std::cerr << "Failed to configure sockopt for MAX_PACKET size\n";
        return -1;
      }
    }
  } else {
    std::cerr << "Failed to read RCVBUF sockopt\n";
    return -1;
  }
  struct timeval t {1,0};
  socklen_t s_t = sizeof(t);
  if (setsockopt(s, SOL_SOCKET, SO_RCVTIMEO, (const void*) &t, s_t) == -1) {
    std::cerr << "failed to configure the recv timeout\n";
    return -1;
  }

  char BUF[MAX_PACKET];

  std::cout << "configured socket" << std::endl;

  int packet{};
  int cnt = 10;
  while(cnt-- > 0) {
    if ((packet = recv(s, (void *) &BUF,
      sizeof(BUF), 0)) != -1)
      std::cout << "Received a packet of size: " << packet << std::endl;
    else std::cout << "attemped to receive packet, more attemps: " << cnt << std::endl;
  }
}

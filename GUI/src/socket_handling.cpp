#include "socket_handling.h"
#include <arpa/inet.h>
#include <cstring>
#include <iostream>
#include <netinet/in.h>

int SocketServer::discovery_sock() {

  sockaddr_in addr{};
  addr.sin_port = htons(CONFIG_COMM_PORT);
  int discovery_send = socket(AF_INET, SOCK_DGRAM, 0);
  int option = 1;
  setsockopt(discovery_send, SOL_SOCKET, SO_BROADCAST, &option, sizeof(1));

  return discovery_send;
};

int SocketServer::tcp_connect_to_panel(sockaddr_in *panel_addr) {

  int fd = socket(AF_INET, SOCK_STREAM, 0);

  std::cout << "TCP Connection to panel...\n";
  int r =
      connect(fd, reinterpret_cast<sockaddr *>(panel_addr), sizeof(*panel_addr));

  if (r != 0) {
    std::cerr << "Failed to connect to TCP Server\n" << std::strerror(errno) << '\n';
    return 1;
  } else {
    std::cout << "Successfully connected\n";
    panel_comm_fd_ = fd;

    return 0;
  }
};

int SocketServer::panel_comm(PrivateProtocolMsg msg) {

  send(panel_comm_fd_, &msg, sizeof(msg), 0);

  return 0;
};

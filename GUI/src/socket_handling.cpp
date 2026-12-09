#include "socket_handling.h"
#include <arpa/inet.h>
#include <netinet/in.h>

int SockServer::discovery_sock() {

  sockaddr_in addr{};
  addr.sin_port = htons(42000);
  int discovery_send = socket(AF_INET, SOCK_DGRAM, 0);
  int option = 1;
  setsockopt(discovery_send, SOL_SOCKET, SO_BROADCAST, &option, sizeof(1));

  return discovery_send;
};

int SockServer::tcp_connect_to_panel(sockaddr_in *panel_addr) {

  int fd = socket(AF_INET, SOCK_STREAM, 0);

  int r = connect(fd, reinterpret_cast<sockaddr*>(panel_addr), sizeof(panel_addr));
};

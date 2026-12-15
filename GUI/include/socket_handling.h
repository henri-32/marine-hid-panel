#pragma once
#include "shared_types.h"
#include <netinet/in.h>
#include <sys/socket.h>

class SocketServer {
public:

  int discovery_sock();
  int tcp_connect_to_panel(sockaddr_in* panel_addr);
  int panel_comm(PrivateProtocolMsg msg);

private:

int panel_comm_fd_ = -1;

};



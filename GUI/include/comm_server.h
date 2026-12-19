#pragma once
#include "protocol.h"
#include <netinet/in.h>
#include <sys/socket.h>

class CommServer {
public:

  int discovery_sock();
  int tcp_connect_to_panel(sockaddr_in* panel_addr);
  int send(protocol::Msg msg);

private:

int panel_comm_fd_ = -1;

};



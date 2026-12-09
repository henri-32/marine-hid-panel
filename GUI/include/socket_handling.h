#pragma once
#include <netinet/in.h>
#include <sys/socket.h>

class SockServer {
public:

  int discovery_sock();
  
  int tcp_connect_to_panel(sockaddr_in* panel_addr);

private:

};



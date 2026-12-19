#include "callbacks.h"
#include "window_handling.h"
#include "zpp_bits/zpp_bits.h"
#include <arpa/inet.h>
#include <ifaddrs.h>
#include <iostream>
#include <net/if.h>

void connection_rcv_cb(int fd, void *data) {
  auto wdw = static_cast<MainWindow *>(data);
  uint8_t buf[sizeof(protocol::Msg)];

  sockaddr_in panel_addr{};
  socklen_t panel_len = sizeof(panel_addr);

  int recieved =
      recvfrom(fd, &buf, sizeof(buf), 0,
               reinterpret_cast<sockaddr *>(&panel_addr), &panel_len);

  if (recieved <= 0) {
    std::cerr << "Failed to recieve discovery msg\n";
    return;
  } else {
    std::cout << "Recieved discovery answer from Panel\n";
  }

  protocol::Msg msg;
  zpp::bits::in in{buf, zpp::bits::endian::big{}};
  if (failure(in(msg))) {
    std::cerr << "Failed to deserialize";
  };

  if (msg.type != protocol::msgType::HANDSHAKE) {
    return;
  }
  auto id = *std::get_if<ID_TAG>(&msg.payload);

  if (id != ID_TAG(CONFIG_FIRMWARE_IDENTIFICATION_TAG)) {
    std::cerr << "Wrong Identification Tag received during Discovery\n";
    return;
  }

  std::cout << "Correct Panel identification\n";

  int r = wdw->ctx_->commServer->tcp_connect_to_panel(&panel_addr);

  if (r == 0) {
    wdw->state_.tcp_connection = true;
  }
};

void connect_to_panel_cb(Fl_Widget *widget, void *data) {
  MainWindow *wdw = static_cast<MainWindow *>(data);
  CommServer *ss = wdw->ctx_->commServer;
  int ds_fd = ss->discovery_sock();

  protocol::Msg msg{};
  msg.type = protocol::msgType::HANDSHAKE;
  msg.payload = ID_TAG(CONFIG_GUI_IDENTIFICATION_TAG);

  uint8_t send_buf[sizeof(msg)];
  zpp::bits::out out{send_buf, zpp::bits::endian::big{}};
  if (failure(out(msg))) {
    std::cerr << "Serialization failed\n";
  };

  ifaddrs *interfaces = nullptr;
  if (getifaddrs(&interfaces) == -1) {
    std::cerr << "getifaddr failed\n";
  }

  int r = 0;
  for (ifaddrs *ifa = interfaces; ifa != nullptr; ifa = ifa->ifa_next) {
    if (!ifa->ifa_addr || ifa->ifa_addr->sa_family != AF_INET) {
      continue;
    }

    if (!(ifa->ifa_flags & IFF_UP) || !(ifa->ifa_flags & IFF_BROADCAST) ||
        !ifa->ifa_broadaddr) {
      continue;
    }

    sockaddr_in dest = *reinterpret_cast<sockaddr_in *>(ifa->ifa_broadaddr);
    dest.sin_port = htons(CONFIG_COMM_PORT);

    std::cout << "Send UDP Discovery...\n";
    r = sendto(ds_fd, &send_buf, sizeof(send_buf), 0,
               reinterpret_cast<sockaddr *>(&dest), sizeof(dest));
    char buf_addr[16];
    std::cout << "To Interface IP:"
              << inet_ntop(AF_INET, &dest.sin_addr, buf_addr, sizeof(buf_addr));

    if (r == -1) {
      std::cerr << "Failed to send discovery UDP Datagram\n";
      return;
    } else {
      std::cout << "\nSuccess\n";
    }
  }

  Fl::add_fd(ds_fd, FL_READ, connection_rcv_cb, wdw);
};

void synchronize_config_cb(Fl_Widget *Widget, void *data) {
  auto wdw = static_cast<MainWindow *>(data);
  protocol::Msg msg{};
  msg.type = protocol::msgType::REQUEST_CURRENT_CONFIG;
  msg.id = ID_TAG(CONFIG_GUI_IDENTIFICATION_TAG);
  msg.payload = true;
  wdw->ctx_->commServer->send(msg);
  wdw->state_.config_request_pending = true;
};

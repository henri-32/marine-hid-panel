#include "callbacks.h"
#include "cobs-c/cobs.h"
#include "window_handling.h"
#include "zpp_bits/zpp_bits.h"
#include <arpa/inet.h>
#include <ifaddrs.h>
#include <iostream>
#include <net/if.h>

void process_message(uint8_t *msg_buf, size_t size) {
  uint8_t decode_buf[COBS_DECODE_DST_BUF_LEN_MAX(sizeof(protocol::msg_t))];

  cobs_decode_result r =
      cobs_decode(decode_buf, sizeof(decode_buf), msg_buf, size - 1);

  if (r.status != COBS_DECODE_OK) {
    std::cerr << "Failed to Cobs decode\n";
    return;
  }

  std::span<const uint8_t> data(decode_buf, r.out_len);

  protocol::msg_t msg;

  zpp::bits::in in{data, zpp::bits::endian::big{}};

  if (failure(in(msg))) {
    std::cerr << "Failed to deserialize\n";
    return;
  };

  std::cout << "Received msg of type" << protocol::msgType_to_char(msg.type)
            << '\n';
}

void tcp_fd_ready_to_read_cb(int fd, void *data) {
  /*
    uint8_t buf[sizeof(protocol::msg_t) * 2];

    static uint8_t
        msg_buf[COBS_ENCODE_DST_BUF_LEN_MAX(sizeof(protocol::msg_t) + 1)];

    static size_t msg_len = 0;

    int received_len = recv(fd, &buf, sizeof(buf), 0);

    for (int i = 0; i < received_len; ++i) {
      if (msg_len >= sizeof(msg_buf)) {
        std::cerr << "Received protocol message is too large";
        msg_len = 0;
      }

      msg_buf[msg_len++] = buf[i];

      if (buf[i] == 0x00) {
        process_message(msg_buf, msg_len);
        msg_len = 0;
      }
    }
  */

protocol::recv_result_t result =
      protocol::recv_msg_from_ready_to_read_fd(fd, ::recv);

  if (!result.msg) {
    std::cout << "Failed to receive a message in incoming_msg_cb\n";
  }
  std::cout << protocol::msgType_to_char(result.msg.value().type) << '\n';
};

void discovery_rcv_cb(int fd, void *data) {
  auto wdw = static_cast<MainWindow *>(data);
  uint8_t buf[sizeof(protocol::msg_t) * 2];

  sockaddr_in panel_addr{};
  socklen_t panel_len = sizeof(panel_addr);

  int received =
      recvfrom(fd, &buf, sizeof(buf), 0,
               reinterpret_cast<sockaddr *>(&panel_addr), &panel_len);

  if (received <= 0) {
    // TODO Fehlerbehandlung verbindungsabbruch
    std::cerr << "Failed to receive discovery message\n";
    return;
  } else {
    std::cout << "Received discovery answer from Panel\n";
  }

  protocol::msg_t msg;
  zpp::bits::in in{buf, zpp::bits::endian::big{}};
  if (failure(in(msg))) {
    std::cerr << "Failed to deserialize\n";
  };

  if (msg.type != protocol::msgType::HANDSHAKE) {
    return;
  }
  auto id = *std::get_if<protocol::ID_t>(&msg.payload);

  if (id != protocol::ID_t(protocol::CONFIG_FIRMWARE_IDENTIFICATION_TAG)) {
    std::cerr << "Wrong Identification Tag received during Discovery\n";
    return;
  }

  std::cout << "Correct Panel identification\n";

  int r = wdw->ctx_->commServer->tcp_connect_to_panel(&panel_addr);
  Fl::add_fd(wdw->ctx_->commServer->panel_comm_fd_, FL_READ, tcp_fd_ready_to_read_cb,
             &wdw);

  if (r == 0) {
    wdw->state_.tcp_connection = true;
  }
};

void connect_to_panel_cb(Fl_Widget *widget, void *data) {
  MainWindow *wdw = static_cast<MainWindow *>(data);
  CommServer *ss = wdw->ctx_->commServer;
  int ds_fd = ss->discovery_sock();

  protocol::msg_t msg{};
  msg.type = protocol::msgType::HANDSHAKE;
  msg.payload = protocol::ID_t(protocol::CONFIG_GUI_IDENTIFICATION_TAG);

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
    dest.sin_port = htons(protocol::CONFIG_COMM_PORT);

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

  Fl::add_fd(ds_fd, FL_READ, discovery_rcv_cb, wdw);
};

void synchronize_config_cb(Fl_Widget *Widget, void *data) {
  auto wdw = static_cast<MainWindow *>(data);
  protocol::msg_t msg{};
  msg.type = protocol::msgType::REQUEST_STORED_CONFIG;
  msg.id = protocol::ID_t(protocol::CONFIG_GUI_IDENTIFICATION_TAG);
  msg.payload = true;
  wdw->ctx_->commServer->send(msg);
  wdw->state_.config_request_pending = true;
};

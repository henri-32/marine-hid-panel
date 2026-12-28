#include "callbacks.h"
#include "cobs-c/cobs.h"
#include "gui_logging.h"
#include "window_handling.h"
#include "zpp_bits/zpp_bits.h"
#include <arpa/inet.h>
#include <ifaddrs.h>
#include <net/if.h>
#include <string>

/*void process_message(uint8_t *msg_buf, size_t size) {
  uint8_t decode_buf[COBS_DECODE_DST_BUF_LEN_MAX(sizeof(protocol::msg_t))];

  cobs_decode_result r =
      cobs_decode(decode_buf, sizeof(decode_buf), msg_buf, size - 1);

  if (r.status != COBS_DECODE_OK) {
    GUI_LOGE("COBS decoding failed while processing a message");
    return;
  }

  std::span<const uint8_t> data(decode_buf, r.out_len);

  protocol::msg_t msg;

  zpp::bits::in in{data, zpp::bits::endian::big{}};

  if (failure(in(msg))) {
    GUI_LOGE("Message deserialization failed");
    return;
  };

  GUI_LOGI(std::string("Received message of type ") +
           protocol::msgType_to_char(msg.type));
}*/

void tcp_fd_ready_to_read_cb(int fd, void *data) {
  protocol::recv_result_t result =
      protocol::recv_msg_from_ready_to_read_fd(fd, ::recv);

  if (result.status != protocol::recv_status::OK || !result.msg) {
    GUI_LOGE(std::string("Failed to receive a message in ") + __func__);
  }

  // HIER MUSS DIE EIGENTLICHE MESSAGE VERARBEITUNG HIN
  //  GUI_LOGI(std::string("Received message of type ") +
  //          protocol::msgType_to_char(result.msg.value().type));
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
    GUI_LOGE("Failed to receive UDP discovery message");
    return;
  } else {
    GUI_LOGI("Received UDP discovery answer from panel");
  }

  protocol::msg_t msg;
  zpp::bits::in in{buf, zpp::bits::endian::big{}};
  if (failure(in(msg))) {
    GUI_LOGE("Discovery message deserialization failed");
  };

  if (msg.type != protocol::msgType::HANDSHAKE) {
    return;
  }
  auto id = *std::get_if<protocol::ID_t>(&msg.payload);

  if (id != protocol::ID_t(protocol::CONFIG_FIRMWARE_IDENTIFICATION_TAG)) {
    GUI_LOGW("Discovery response contains an unexpected identification tag");
    return;
  }

  GUI_LOGI("Panel identification verified");

  int r = wdw->ctx_->commServer->tcp_connect_to_panel(&panel_addr);
  Fl::add_fd(wdw->ctx_->commServer->panel_comm_fd_, FL_READ,
             tcp_fd_ready_to_read_cb, &wdw);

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
    GUI_LOGE("Failed to serialize UDP discovery message");
  };

  ifaddrs *interfaces = nullptr;
  if (getifaddrs(&interfaces) == -1) {
    GUI_LOGE("Failed to enumerate network interfaces");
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

    r = sendto(ds_fd, &send_buf, sizeof(send_buf), 0,
               reinterpret_cast<sockaddr *>(&dest), sizeof(dest));
    char buf_addr[16];
    const char *address =
        inet_ntop(AF_INET, &dest.sin_addr, buf_addr, sizeof(buf_addr));
    GUI_LOGI(std::string("Sending UDP discovery to interface IP ") +
             (address != nullptr ? address : "<unknown>"));

    if (r == -1) {
      GUI_LOGE("Failed to send UDP discovery datagram");
      return;
    } else {
      GUI_LOGI("UDP discovery datagram sent successfully");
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

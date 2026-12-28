#include "comm_server.h"
#include "cobs-c/cobs.h"
#include "gui_logging.h"
#include "zpp_bits/zpp_bits.h"
#include <arpa/inet.h>
#include <cstring>
#include <netinet/in.h>
#include <string>

int CommServer::discovery_sock() {

  sockaddr_in addr{};
  addr.sin_port = htons(protocol::CONFIG_COMM_PORT);
  int discovery_send = socket(AF_INET, SOCK_DGRAM, 0);
  int option = 1;
  setsockopt(discovery_send, SOL_SOCKET, SO_BROADCAST, &option, sizeof(1));

  return discovery_send;
};

int CommServer::tcp_connect_to_panel(sockaddr_in *panel_addr) {

  int fd = socket(AF_INET, SOCK_STREAM, 0);

  GUI_LOGI("Connecting to panel over TCP");
  int r = connect(fd, reinterpret_cast<sockaddr *>(panel_addr),
                  sizeof(*panel_addr));

  if (r != 0) {
    GUI_LOGE(std::string("TCP connection to panel failed: ") +
             std::strerror(errno));
    return 1;
  } else {
    GUI_LOGI("TCP connection to panel established");
    panel_comm_fd_ = fd;

    return 0;
  }
};

int CommServer::send(protocol::msg_t msg) {
  /*
    uint8_t buf[sizeof(protocol::msg_t)]{};

    zpp::bits::out out{buf, zpp::bits::endian::big{}};
    if (failure(out(msg))) {
      GUI_LOGE("Failed to serialize TCP message");
      return 1;
    }

    uint8_t encode_buf[COBS_ENCODE_DST_BUF_LEN_MAX(sizeof(buf)) + 1];

    auto r = cobs_encode(encode_buf, sizeof(encode_buf), buf, out.position());

    if (r.status != COBS_ENCODE_OK || r.out_len <= 0) {
      GUI_LOGE("Failed to COBS-encode TCP message");
      return 1;
    }

    encode_buf[r.out_len] = 0x00;

    if (::send(panel_comm_fd_, encode_buf, r.out_len + 1, 0) <= 0) {
      GUI_LOGE("Failed to send TCP message to panel");
      return 1;
    }

    GUI_LOGI("TCP message sent to panel");
  */

  if (protocol::send_msg_out(msg, panel_comm_fd_, ::send) != 0) {
    return 1;
  };
  return 0;
};

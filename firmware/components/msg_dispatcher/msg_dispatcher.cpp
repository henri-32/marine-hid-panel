#include "msg_dispatcher.h"
#include "cobs-c/cobs.h"
#include "configuration_service.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"
#include "lwip/sockets.h"
#include "protocol.h"
#include "zpp_bits/zpp_bits.h"
#include <cstdint>

namespace dispatcher {

namespace {

int gui_fd = -1;
QueueHandle_t gui_queue = nullptr;
const char *TAG = "MESSAGE DISPATCHER";

} // namespace

void init() { gui_queue = xQueueCreate(10, sizeof(protocol::msg_t)); }

void dispatch(const protocol::msg_t &msg) {
  auto r = xQueueSend(gui_queue, &msg, pdMS_TO_TICKS(100));
  if (r != pdPASS) {
    ESP_LOGE(TAG, "Failed to send PPmsg_t to dispatcher");
  }

  // TESTZWECKE
  protocol::msg_t msg_out{};
  switch (msg.type) {
  case protocol::msgType::REQUEST_STORED_CONFIG:
    msg_out.type = protocol::msgType::SHARE_STORED_CONFIG;
    msg_out.id = protocol::ID_t(protocol::CONFIG_FIRMWARE_IDENTIFICATION_TAG);
    msg_out.payload.emplace<protocol::configuration_t>(
        configuration_service::get_config());

    protocol::send_msg_out(msg_out, gui_fd, ::send);
    break;

  case protocol::msgType::REQUEST_CURRENT_CONFIG:
    break;

  case protocol::msgType::HANDSHAKE:
    break;

  case protocol::msgType::SHARE_STORED_CONFIG:
    break;
  }
}

void register_gui_fd(int fd) { gui_fd = fd; }

} // namespace dispatcher

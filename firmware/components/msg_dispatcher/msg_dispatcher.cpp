#include "msg_dispatcher.h"
#include "configuration_service.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"
#include "lwip/sockets.h"
#include "protocol.h"
#include "zpp_bits/zpp_bits.h"
#include <string>

namespace dispatcher {

int gui_fd = -1;

static QueueHandle_t gui_queue;
const char *TAG = "MESSAGE DISPATCHER";

void init() { gui_queue = xQueueCreate(10, sizeof(protocol::Msg)); }

void send(const protocol::Msg &msg) {
  uint8_t buf[sizeof(protocol::Msg) + 1];

  zpp::bits::out out{buf, zpp::bits::endian::big{}};
  if (failure(out(msg))) {
    ESP_LOGE(TAG, "Failed to serialize");
  }

  buf[sizeof(*buf)] = 0x00;

  if (::send(gui_fd, &buf, sizeof(buf), 0) <= 0) {
    ESP_LOGE(TAG, "Failed to send PPMsg");
  }
}

void dispatch(const protocol::Msg &msg) {
  auto r = xQueueSend(gui_queue, &msg, pdMS_TO_TICKS(100));
  if (r != pdPASS) {
    ESP_LOGE(TAG, "Failed to send PPMsg to dispatcher");
  }
  Configuration_t cfg{};
  switch (msg.type) {
  case protocol::msgType::REQUEST_CURRENT_CONFIG:
    cfg = configuration_service::get_config();
    break;

  case protocol::msgType::HANDSHAKE:
    break;
  }

  // TESTZWECKE
  const char *log = protocol::msgType_to_string(msg.type);
  ESP_LOGE(TAG, "%s", log);
}

void register_gui_fd(int fd) { gui_fd = fd; }

} // namespace dispatcher

#include "msg_dispatcher.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"
#include "protocol.h"

namespace dispatcher {
static QueueHandle_t gui_queue;
const char *TAG = "MESSAGE DISPATCHER";

void init() { gui_queue = xQueueCreate(10, sizeof(PrivateProtocolMsg)); }

void send(const PrivateProtocolMsg &msg) {
  auto r = xQueueSend(gui_queue, &msg, pdMS_TO_TICKS(100));
  if (r != pdPASS) {
    ESP_LOGE(TAG, "Failed to send PPMsg to dispatcher");
  }
}

} // namespace dispatcher

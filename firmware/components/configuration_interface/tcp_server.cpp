#include "tcp_server.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

static TaskHandle_t tcp_task_handle = nullptr;

static void tcp_server_task(void *args) {
  while (true) {
  };

  vTaskDelete(nullptr);
}

TaskHandle_t initialize_tcp_server() {

  xTaskCreate(tcp_server_task, "tcp_server", 4096, nullptr, 5,
              &tcp_task_handle);

  return tcp_task_handle;
}

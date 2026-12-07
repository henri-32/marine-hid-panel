#include "tcp_server.h" // IWYU pragma: keep
#include "esp_log.h"
#include "freertos/FreeRTOS.h" // IWYU pragma: keep
#include "freertos/task.h"

#include "lwip/inet.h" // IWYU pragma: keep
#include "lwip/sockets.h"

const static char *TAG = "TCP SERVER Task";

static void tcp_server_task(void *args) {

  int listening_socket = socket(AF_INET, SOCK_STREAM, 0);

  if (listening_socket <= 0) {
    ESP_LOGE(TAG, "Could not create Server socket");
  }

  sockaddr_in listening_addr{};
  inet_pton(AF_INET, "0.0.0.0", &listening_addr.sin_addr);
  listening_addr.sin_family = AF_INET;
  listening_addr.sin_port = htons(10110);

  if (bind(listening_socket,
           reinterpret_cast<const sockaddr *>(&listening_addr),
           sizeof(listening_addr)) != 0) {

    ESP_LOGE(TAG, "Could not bind Server Socket");
  }

  if (listen(listening_socket, 0) != 0) {
    ESP_LOGE(TAG, "Could not listen to Server socket");
  };

  sockaddr_in client_addr{};
  socklen_t client_len = sizeof(client_addr);
  pollfd fds[2]{};

  fds[0].fd = listening_socket;
  fds[0].events = POLLIN;

  fds[1].fd = -1;
  fds[1].events = POLLIN;

  while (true) {

    poll(fds, 2, -1);

    if (fds[0].revents & POLLIN) {

      int client_fd =
          accept(listening_socket, reinterpret_cast<sockaddr *>(&client_addr),
                 &client_len);
      // TODO wird in jeder iteration überschrieben
      // Listening muss nach Accept nicht mehr überwacht werden
      fds[1].fd = client_fd;
    }
    

    // TODO Sollte am besten in Irgendeinen Buffer geschrieben werden, der von
    // anderen Tasks erreichbar ist.
    if (fds[1].revents & POLLIN) {
    }
  };

  vTaskDelete(nullptr);
}

TaskHandle_t initialize_tcp_server() {

  static TaskHandle_t tcp_task_handle = nullptr;
  xTaskCreate(tcp_server_task, "tcp_server", 4096, nullptr, 5,
              &tcp_task_handle);

  return tcp_task_handle;
}

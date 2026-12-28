#include "config_server.h" // IWYU pragma: keep
#include "cobs-c/cobs.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h" // IWYU pragma: keep
#include "freertos/task.h"
#include "msg_dispatcher.h"
#include "protocol.h"
#include "zpp_bits/zpp_bits.h"

#include "lwip/inet.h" // IWYU pragma: keep
#include "lwip/sockets.h"
#include "sys/poll.h"
#include <cerrno>
#include <cstdint>
#include <cstring>
#include <optional>
#include <string>
#include <sys/types.h>

const static char *TAG = "Config Server Task";
static TaskHandle_t config_server_th = nullptr;

// Bitmaske für die Task-Notification zum kontrollierten Beenden.
constexpr const uint32_t STOP_CONFIG_NETWORK = 1U << 0;

void process_protocol_msg(void *msg, size_t len) {
  if (len == 0) {
    ESP_LOGE(TAG, "Received empty protocol message");
    return;
  }

  if (static_cast<uint8_t *>(msg)[len - 1] != 0x00) {
    ESP_LOGE(TAG,
             "received Protocol Message did not end with expected delimiter\n");
    return;
  };

  uint8_t buf[sizeof(protocol::msg_t)];

  cobs_decode_result r = cobs_decode(buf, sizeof(buf), msg, len - 1);
  if (r.status != COBS_DECODE_OK) {
    ESP_LOGE(TAG, "Cobs decode failed");
    return;
  }

  protocol::msg_t message{};
  zpp::bits::in in{buf, zpp::bits::endian::big{}};

  if (failure(in(message))) {
    ESP_LOGE(TAG, "Deserialization failed");
    return;
  }

  dispatcher::dispatch(message);
}

/* Dieser Task überwacht die vorgesehene TCP Verbindung, sowie den UDP Port
 * zur Discovery*/
static void config_server_task(void *args) {
  uint32_t notification = 0;

  int discovery_fd = socket(AF_INET, SOCK_DGRAM, 0);
  int listening_fd = socket(AF_INET, SOCK_STREAM, 0);
  int client_fd = -1;

  if (listening_fd <= 0) {
    ESP_LOGE(TAG, "Could not create Server socket");
  }

  sockaddr_in discovery_addr{};
  discovery_addr.sin_addr.s_addr = htonl(INADDR_ANY);
  discovery_addr.sin_family = AF_INET;
  discovery_addr.sin_port = htons(protocol::CONFIG_COMM_PORT);

  sockaddr_in listening_addr{};
  inet_pton(AF_INET, "0.0.0.0", &listening_addr.sin_addr);
  listening_addr.sin_family = AF_INET;
  listening_addr.sin_port = htons(protocol::CONFIG_COMM_PORT);

  if (bind(discovery_fd, reinterpret_cast<const sockaddr *>(&discovery_addr),
           sizeof(discovery_addr)) != 0) {
    ESP_LOGE(TAG, "Could not bind UDP Socket");
  } else {
    ESP_LOGI(TAG, "UDP Socket bind Success");
  }

  if (bind(listening_fd, reinterpret_cast<const sockaddr *>(&listening_addr),
           sizeof(listening_addr)) != 0) {
    ESP_LOGE(TAG, "Could not bind TCP Socket");
  } else {
    ESP_LOGI(TAG, "TCP Socket bind Success");
  }

  if (listen(listening_fd, 0) != 0) {
    ESP_LOGE(TAG, "Could not listen to Server socket");
  } else {
    ESP_LOGI(TAG, "Listening to TCP Socket");
  }

  sockaddr_in client_udp_addr{};
  socklen_t client_udp_len = sizeof(client_udp_addr);

  sockaddr_in client_addr{};
  socklen_t client_len = sizeof(client_addr);

  pollfd fds[3]{};

  fds[0].fd = discovery_fd;
  fds[0].events = POLLIN;

  fds[1].fd = listening_fd;
  fds[1].events = POLLIN;

  fds[2].fd = -1;
  fds[2].events = POLLIN;

  auto handle_client_disconnect = [&]() {
    close(fds[2].fd);
    fds[2].fd = -1;
    client_fd = -1;
    fds[1].fd = listening_fd;
    ESP_LOGW(TAG, "Client disconnected -> TCP Connection Reset");
  };

  //==============================================================================================
  //==============================================================================================
  //                                    WHILE SCHLEIFE
  //==============================================================================================
  //==============================================================================================
  while (true) {

    /* Polling der file descriptoren, um einerseits mit dem Timeout den Task
     * häufig genug in den blocked state zu versetzten, und andererseits noch
     * FreeRTOS task notifications abfragen zu können, um den Task bei
     * abschalten des Netzwerks löschen zu können */
    poll(fds, 3, 1000);

#ifdef DEBUG_LOG
    {
      {
        {
          for (int i = 0; i < 3; i++) {
            if (fds[i].revents & POLLIN) {
              ESP_LOGW(TAG, "fd %d POLLIN", i);
            }

            if (fds[i].revents & POLLOUT) {
              ESP_LOGW(TAG, "fd %d POLLOUT", i);
            }

            if (fds[i].revents & POLLERR) {
              ESP_LOGW(TAG, "fd %d POLLERR", i);
            }

            if (fds[i].revents & POLLHUP) {
              ESP_LOGW(TAG, "fd %d POLLHUP", i);
            }

            if (fds[i].revents & POLLNVAL) {
              ESP_LOGW(TAG, "fd %d POLLNVAL", i);
            }
          }
        }
      }
    }

#endif

    //========================================================================================
    // Behandlung des UDP Discovery Sockets
    //========================================================================================
    if (fds[0].revents & POLLIN) {

      // Buffer für das Datagramm
      uint8_t dgram_buf[sizeof(protocol::msg_t)];

      // Empfangen des UDP Datagrams in den Buffer und Speichern des Client
      // Sockets
      if (recvfrom(discovery_fd, &dgram_buf, sizeof(dgram_buf), 0,
                   reinterpret_cast<sockaddr *>(&client_udp_addr),
                   &client_udp_len) <= 0) {
        ESP_LOGE(TAG,
                 "Recieving from POLLIN ready UDP Discovery Socket failed");
      }

      // Aufgrund der Datagram Eigenschaften ist keine Codierung mit dem Cobs
      // Protokoll notwendig

      // Buffer für die empfangene Nachricht, als auch die nächste gesendete
      // Nachricht
      protocol::msg_t msg;

      // Deserialisierung des Datagrams
      zpp::bits::in in{dgram_buf, zpp::bits::endian::big{}};
      if (failure(in(msg))) {
        ESP_LOGE(TAG, "Serialization failed");
      }

      // Prüfung des Nachrichtentyps und des protocol::ID_tS
      if (msg.type == protocol::msgType::HANDSHAKE) {
        auto id = *std::get_if<protocol::ID_t>(&msg.payload);

        if (id != protocol::ID_t(protocol::CONFIG_GUI_IDENTIFICATION_TAG)) {
          ESP_LOGW(TAG, "Wrong IDENTIFIER received");
        }

        // Überschreiben der Nachrichtenwerten mit den eigenen Handshakewerten
        msg.type = protocol::msgType::HANDSHAKE;
        msg.payload =
            protocol::ID_t(protocol::CONFIG_FIRMWARE_IDENTIFICATION_TAG);

        // Buffer für die Serialisierung
        uint8_t serialize_buf[sizeof(msg)];

        // Serialisierung der Nachricht in den Buffer
        zpp::bits::out out{serialize_buf, zpp::bits::endian::big{}};
        if (failure(out(msg))) {
          ESP_LOGE(TAG, "Serialization failed");
        }

        // Versenden des Buffers via UDP an den Socket, von welchem die
        // Handshake Nachricht empfangen wurde
        if (sendto(discovery_fd, &serialize_buf, sizeof(serialize_buf), 0,
                   reinterpret_cast<sockaddr *>(&client_udp_addr),
                   client_udp_len) <= 0) {
          ESP_LOGE(TAG, "Failed to send discovery answer");
        }
        ESP_LOGI(TAG, "Server UDP Discovery Handshake completed");
      }
    }

    //========================================================================================
    // Behandlung des TCP Listening Sockets
    //========================================================================================
    if (fds[1].revents & POLLIN) {

      // Nur wenn kein Client verbunden ist, ist ein accept möglich
      if (fds[2].fd == -1) {
        client_fd =
            accept(listening_fd, reinterpret_cast<sockaddr *>(&client_addr),
                   &client_len);
        fds[2].fd = client_fd;
        dispatcher::register_gui_fd(client_fd);

        if (client_fd >= 0) {
          // Listening Socket aus dem poll nehmen
          fds[1].fd = -1;
          ESP_LOGI(TAG, "Client connected to TCP Server");
        } else {
          ESP_LOGE(TAG, "TCP accept client failed");
        }
      }
    }

    //========================================================================================
    // Behandlung des TCP Client sockets
    //========================================================================================
    if (fds[2].revents & POLLIN) {
      using namespace protocol;

      recv_result_t result = recv_msg_from_ready_to_read_fd(fds[2].fd, recv);

      if (result.status == recv_status::OK && result.msg) {
        dispatcher::dispatch(result.msg.value());
      }

      // TODO Aktuell umfasst ein nullopt in msg auch nicht ordnungsgemäße
      // Beendigungen der TCP Verbindung. Dies sollte differenzierter behandelt
      // werden Genauere Fehlerbehandlung nötig
      if (result.status == recv_status::RECV_LEN_ZERO) {
        handle_client_disconnect();
      }

      if (result.status == recv_status::RECV_FAILED_WITH_ERRNO_SET) {
        std::string errno_str = std::to_string(*std::strerror(result.errno_));
        ESP_LOGE(TAG, "%s", errno_str);
        handle_client_disconnect();
      }
    }

    // Verbindungsabbruch
    if (fds[2].revents & (POLLERR | POLLHUP)) {
      handle_client_disconnect();
    }

    // Erhält die config_server_task STOP_CONFIG_NETWORK task notification
    // werden die Ressourcen bereinigt und der Task gelöscht
    if (xTaskNotifyWait(0, UINT32_MAX, &notification, 0) == pdTRUE) {
      if (notification & STOP_CONFIG_NETWORK) {

        if (discovery_fd >= 0) {
          close(discovery_fd);
        }
        if (listening_fd >= 0) {
          close(listening_fd);
        }
        if (client_fd >= 0) {
          close(client_fd);
        }
        ESP_LOGI(TAG, "deleted");
        config_server_th = nullptr;
        vTaskDelete(nullptr);
      }
    }
  }
}

int initialize_config_servers() {
  if (config_server_th != nullptr) {
    return 0;
  }

  const BaseType_t task_created = xTaskCreate(
      config_server_task, "tcp_server", 4096, nullptr, 5, &config_server_th);

  if (task_created != pdPASS) {
    config_server_th = nullptr;
    ESP_LOGE(TAG, "Could not create config server task");
    return 1;
  }

  ESP_LOGI(TAG, "registered");
  return 0;
}

void stop_config_servers() {
  if (config_server_th == nullptr) {
    return;
  }

  if (xTaskNotify(config_server_th, STOP_CONFIG_NETWORK, eSetBits) != pdPASS) {
    ESP_LOGE(TAG, "Could not notify config server task");
  }
}

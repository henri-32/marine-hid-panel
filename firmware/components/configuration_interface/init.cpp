#include "init.h"
#include "esp_log.h"
#include "esp_netif.h"
#include "esp_wifi.h"
#include "freertos/FreeRTOS.h" // IWYU pragma: keep
#include "freertos/task.h"
#include "tcp_server.h"
#include <cstdint>
#include <string.h>

static const char *TAG = "WIFI AP";
static TaskHandle_t tcp_server_task_handle = nullptr;

static void wifi_event_handler(void *args, esp_event_base_t event_base,
                               int32_t event_id, void *event_data) {

  switch (event_id) {
  case WIFI_EVENT_AP_START:
    if (tcp_server_task_handle == nullptr) {
      tcp_server_task_handle = initialize_tcp_server();
    }
    break;

  case WIFI_EVENT_AP_STOP:
    if (tcp_server_task_handle != nullptr) {
    //TODO UNSICHERE RESSOURCENVERWALTUNG
      vTaskDelete(tcp_server_task_handle);
    }
    tcp_server_task_handle = nullptr;
  }
}

static void ip_event_handler(void *args, esp_event_base_t event_base,
                             int32_t event_id, void *event_data) {}

void wifi_initialize_access_point() {
  // Initialisieren der nötigen Infrastruktur
  // TODO Diese Error Checks könnten im Fehlerfall das Programm stoppen eigene
  // Fehlerbehandlung noch nötig
  ESP_ERROR_CHECK(esp_netif_init());
  ESP_ERROR_CHECK(esp_event_loop_create_default());
  esp_netif_create_default_wifi_ap();

  // wifi mit def cfg Initialisieren (siehe esp-idf documentation)
  wifi_init_config_t cfg = WIFI_INIT_CONFIG_DEFAULT();
  ESP_ERROR_CHECK(esp_wifi_init(&cfg));

  /*Den eigenen Eventhandler, ohne Übergabe von zusätzlichen Nutzdaten, für
   * alle Events der Gruppe WIFI_EVENT registrieren*/
  ESP_ERROR_CHECK(esp_event_handler_instance_register(
      WIFI_EVENT, ESP_EVENT_ANY_ID, &wifi_event_handler, nullptr, nullptr));

  ESP_ERROR_CHECK(esp_event_handler_instance_register(
      IP_EVENT, ESP_EVENT_ANY_ID, &ip_event_handler, nullptr, nullptr));

  // Konfiguration
  wifi_config_t wifi_config{};
  wifi_config.ap.authmode = WIFI_AUTH_WPA2_PSK;
  wifi_config.ap.max_connection = 1;
  memcpy(wifi_config.ap.ssid, "Marine HID", sizeof("Marine HID"));
  memcpy(wifi_config.ap.password, "TestPasswort", sizeof("TestPasswort"));

  ESP_ERROR_CHECK(esp_wifi_set_mode(WIFI_MODE_AP));
  ESP_ERROR_CHECK(esp_wifi_set_config(WIFI_IF_AP, &wifi_config));
  // Irgendwann auf den Netzwerkschalter des Panels binden
  ESP_ERROR_CHECK(esp_wifi_start());
  ESP_LOGI(TAG, "started");
}

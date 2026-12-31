#include "init_comm_service.h"
#include "comm_service.h"
#include "esp_netif.h"
#include "esp_wifi.h"
#include <cstdint>
#include <string.h>

static void wifi_event_handler(void *args, esp_event_base_t event_base,
                               int32_t event_id, void *event_data) {

  /* Dieser Eventhandler bindet die tcp_server Task an den AP Status des ESP,
   * ergo wenn das Netzwerk abgeschaltet wird, braucht die tcp task nicht
   * bestehen*/
  switch (event_id) {
  case WIFI_EVENT_AP_START:
    initialize_comm_service();
    break;

  case WIFI_EVENT_AP_STOP:
    stop_comm_service();
    break;
  }
}

static void ip_event_handler(void *args, esp_event_base_t event_base,
                             int32_t event_id, void *event_data) {}

void init_config_network() {
  // Initialisieren der nötigen WLAN Infrastruktur
  // TODO Diese Error Checks könnten im Fehlerfall das Programm stoppen eigene
  // Fehlerbehandlung noch nötig
  ESP_ERROR_CHECK(esp_netif_init());
  ESP_ERROR_CHECK(esp_event_loop_create_default());
  esp_netif_create_default_wifi_ap();

  // wifi mit der cfg Initialisieren (siehe esp-idf documentation)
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
}

void stop_config_network() { esp_wifi_stop(); }
void start_config_network() { esp_wifi_start(); }

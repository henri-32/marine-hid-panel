#include "components/configuration_interface/init.h"
#include "configuration_service.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "msg_dispatcher.h"
#include "nvs_flash.h"

static const char *TAG = "MAIN ENTRY";

extern "C" void app_main() {
  esp_err_t ret = nvs_flash_init();
  if (ret == ESP_ERR_NVS_NO_FREE_PAGES ||
      ret == ESP_ERR_NVS_NEW_VERSION_FOUND) {
    ESP_ERROR_CHECK(nvs_flash_erase());
    ESP_LOGW(TAG, "NVS init needed NVS erase");
    ret = nvs_flash_init();
  }

  ESP_ERROR_CHECK(ret);
  ESP_LOGI(TAG, "NVS initialized");
  configuration_service::init();
  init_config_network();
  dispatcher::init();

  // TESTZWECKE
  start_config_network();
};

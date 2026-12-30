#include "configuration_service.h"
#include "esp_log.h"
#include "nvs.h"
#include "nvs_flash.h"
#include <string>

namespace {

constexpr const char *CONFIGURATION_STORAGE = "cfg_str";
constexpr const char *CONFIG_KEY = "cfg";
const protocol::configuration_t default_config{};

class ConfigurationService {
public:
  void init();
  int change_hot_config(const protocol::configuration_t cfg);
  int save_config();
  const protocol::configuration_t get_stored_config();

private:
  protocol::configuration_t hot_cfg_ = default_config;
  protocol::configuration_t stored_cfg_;
  const char *TAG = "CONFIGURATION_SERVER";
};

ConfigurationService& service_instance() {
  static ConfigurationService instance;
  return instance;
}

void ConfigurationService::init() {
  nvs_handle_t handle;
  esp_err_t err;

  err = nvs_open(CONFIGURATION_STORAGE, NVS_READWRITE, &handle);
  if (err != ESP_OK) {
    ESP_LOGE(TAG, "Failed to open NVS");
    ESP_LOGE(TAG, "with error %s", esp_err_to_name(err));
    return;
  }

  protocol::configuration_t cfg;
  size_t cfg_size = sizeof(cfg);
  err = nvs_get_blob(handle, "cfg", &cfg, &cfg_size);

  if (err != ESP_OK) {
    ESP_LOGE(TAG, "Failed to read from NVS");
    ESP_LOGE(TAG, "with error %s", esp_err_to_name(err));
    hot_cfg_ = default_config;
    ESP_LOGW(TAG, "Config set to default value");

    return;
  }

  hot_cfg_ = cfg;
}

int ConfigurationService::save_config() {
  nvs_handle_t handle;
  esp_err_t err;

  err = nvs_open(CONFIGURATION_STORAGE, NVS_READWRITE, &handle);
  if (err != ESP_OK) {
    ESP_LOGE(TAG, "Error (%s) opening NVS handle", esp_err_to_name(err));
    ESP_LOGE(TAG, "with error %s", esp_err_to_name(err));
    return 1;
  }

  err = nvs_set_blob(handle, CONFIG_KEY, &hot_cfg_, sizeof(hot_cfg_));
  if (err != ESP_OK) {
    ESP_LOGE(TAG, "Failed write data to NVS");
    ESP_LOGE(TAG, "with error %s", esp_err_to_name(err));
    nvs_close(handle);
    return 1;
  }

  err = nvs_commit(handle);
  if (err != ESP_OK) {
    ESP_LOGE(TAG, "Failed to commit data to NVS");
    ESP_LOGE(TAG, "with error %s", esp_err_to_name(err));
  }

  nvs_close(handle);

  return 0;
}

const protocol::configuration_t ConfigurationService::get_stored_config() {
  nvs_handle_t handle;
  esp_err_t err;

  err = nvs_open(CONFIGURATION_STORAGE, NVS_READONLY, &handle);
  if (err != ESP_OK) {
    ESP_LOGE(TAG, "Failed to open NVS");
    ESP_LOGE(TAG, "with error %s", esp_err_to_name(err));
    ESP_LOGW(TAG, "Returned default config");
    return default_config;
  }

  protocol::configuration_t cfg;
  size_t cfg_size = sizeof(cfg);
  err = nvs_get_blob(handle, CONFIG_KEY, &cfg, &cfg_size);

  if (err != ESP_OK) {
    ESP_LOGE(TAG, "Failed to read from NVS ");
    ESP_LOGE(TAG, "with error %s", esp_err_to_name(err));
    ESP_LOGW(TAG, "Returned default config");
    return default_config;
  }
  stored_cfg_ = cfg;
  return stored_cfg_;
}

} // namespace

namespace configuration_service {

void init() { service_instance().init(); }

int save_config() { return service_instance().save_config(); }

const protocol::configuration_t get_config() {
  return service_instance().get_stored_config();
}

} // namespace configuration_service

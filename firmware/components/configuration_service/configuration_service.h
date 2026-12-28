#pragma once
#include "protocol.h"
#include "nvs.h"
#include <string>

static  protocol::configuration_t default_config{};

static class ConfigurationService {
public:
  void init();
  int change_hot_config(const protocol::configuration_t cfg);
  int save_config();
  const protocol::configuration_t get_stored_config();

private:
  protocol::configuration_t hot_cfg_ = default_config;
  protocol::configuration_t stored_cfg_;
  const char *TAG = "CONFIGURATION_SERVER";
} cs;

namespace configuration_service {
inline void init() { cs.init(); }
inline const protocol::configuration_t get_config() { return cs.get_stored_config(); }

} // namespace configuration_service

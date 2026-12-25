#pragma once
#include "nvs.h"
#include "shared_types.h"
#include <string>

static const Configuration_t default_config{};

static class ConfigurationService {
public:
  void init();
  int change_hot_config(const Configuration_t cfg);
  int save_config();
  const Configuration_t get_stored_config();

private:
  Configuration_t hot_cfg_ = default_config;
  Configuration_t stored_cfg_;
  const char *TAG = "CONFIGURATION_SERVER";
} cs;

namespace configuration_service {
inline void init() { cs.init(); }
inline const Configuration_t get_config() { return cs.get_stored_config(); }

} // namespace configuration_service

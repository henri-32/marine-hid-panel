#pragma once
#include "shared_types.h"

class ConfigurationService {
public:
  const Configuration_t get_config();

private:
  Configuration_t cfg_;
} cs;

namespace configuration_service {
const Configuration_t get_config() { return cs.get_config(); }

} // namespace configuration_service

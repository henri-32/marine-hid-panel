#pragma once

#include "protocol.h"

namespace configuration_service {

void init();
int save_config();
const protocol::configuration_t get_config();

} // namespace configuration_service

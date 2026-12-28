#pragma once
#include "protocol.h"

namespace dispatcher {

void init();
void dispatch(const protocol::msg_t &msg);
void register_gui_fd(int fd);

} // namespace dispatcher

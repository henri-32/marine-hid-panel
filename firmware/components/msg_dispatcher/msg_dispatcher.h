#pragma once
#include "protocol.h"

namespace dispatcher {

void init();
void dispatch(const protocol::Msg &msg);
void register_gui_fd(int fd);

} // namespace dispatcher

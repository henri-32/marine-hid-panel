#pragma once
#include "shared_types.h"
#include <cstdint>
#include <variant>


enum class msgType : uint8_t {
  HANDSHAKE,
};

struct PrivateProtocolMsg {
  msgType type{};
  std::variant<ID_TAG, CONFIG_MSG> payload;
};

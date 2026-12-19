#pragma once
#include "shared_types.h"
#include <cstdint>
#include <string_view>
#include <variant>

namespace protocol {
enum class msgType : uint8_t {
  HANDSHAKE,
  REQUEST_CURRENT_CONFIG,
};

const constexpr char *msgType_to_string(msgType type) {
  switch (type) {

  case protocol::msgType::HANDSHAKE:
    return "HANDSHAKE";
    break;

  case msgType::REQUEST_CURRENT_CONFIG:
    return "REQUEST_CURRENT_CONFIG";
    break;

  default:
    return "Unknown msgType";
    break;
  }
}


struct Msg {
  msgType type{};
  ID_TAG id;
  std::variant<ID_TAG, CONFIG_MSG, bool> payload;
};
} // namespace protocol

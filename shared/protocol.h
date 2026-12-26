#pragma once
#include "shared_types.h"
#include <cstdint>
#include <string_view>
#include <variant>

namespace protocol {
enum class msgType : uint8_t {
  HANDSHAKE,
  REQUEST_CURRENT_CONFIG,
  REQUEST_STORED_CONFIG,

  SHARE_STORED_CONFIG,
};

struct Msg {
  msgType type{};
  ID_TAG id;
  std::variant<ID_TAG, Configuration_t, bool> payload;
};

const constexpr char *msgType_to_char(msgType type) {
  switch (type) {
  case protocol::msgType::HANDSHAKE:
    return "HANDSHAKE";
    break;

  case msgType::REQUEST_CURRENT_CONFIG:
    return "REQUEST_CURRENT_CONFIG";
    break;

  case msgType::REQUEST_STORED_CONFIG:
    return "REQUEST_STORED_CONFIG";
    break;

  case msgType::SHARE_STORED_CONFIG:
    return "SHARE_STORED_CONFIG";
    break;

  default:
    return "Unknown msgType";
    break;
  }
}

const constexpr char *payload_to_char(bool payload) {
  if (payload == true) {
    return "true";
  } else {
    return "false";
  };
}

const constexpr char *payload_to_string(ID_TAG tag) {
  if (tag == ID_TAG{CONFIG_GUI_IDENTIFICATION_TAG}) {
    return "CONFIG_GUI_IDENTIFICATION_TAG";
  } else if (tag == ID_TAG{CONFIG_FIRMWARE_IDENTIFICATION_TAG}) {
    return "CONFIG_FIRMWARE_IDENTIFICATION_TAG";
  }
  return "Unknown ID TAG";
}

} // namespace protocol

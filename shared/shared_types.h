#pragma once
#include <array>
#include <cstdint>
#include <string>

struct ID_TAG {
  uint16_t value;
  bool operator==(const ID_TAG &) const = default;
};

struct Configuration_t {
  std::array<char, 26> test = std::to_array("Test Configuration Struct");
};

constexpr uint16_t CONFIG_GUI_IDENTIFICATION_TAG = 0x0F0F;
constexpr uint16_t CONFIG_FIRMWARE_IDENTIFICATION_TAG = 0xF0F0;
constexpr uint16_t CONFIG_COMM_PORT = static_cast<uint16_t>(10110);
constexpr uint8_t MAXIMUM_ALLOWED_MSG_SEND = 5;

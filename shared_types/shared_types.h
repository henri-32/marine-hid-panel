#pragma once
#include <cstdint>


constexpr uint16_t CONFIG_GUI_IDENTIFICATION_TAG = 0x0F0F;
constexpr uint16_t CONFIG_FIRMWARE_IDENTIFICATION_TAG = 0xF0F0;
constexpr uint16_t CONFIG_COMM_PORT = static_cast<uint16_t>(101110);

struct PrivateProtocolHeader{};
struct PrivateProtocolPayload{};

struct PrivateProtocolMsg{
PrivateProtocolHeader header{};
PrivateProtocolPayload payload{};
};

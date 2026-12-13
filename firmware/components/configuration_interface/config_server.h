#pragma once 
#include "freertos/FreeRTOS.h" // IWYU pragma: keep
#include "freertos/task.h"

// Bitmasken für die TaskNotifications
constexpr uint32_t STOP_CONFIG_NETWORK = 1U << 0;

TaskHandle_t initialize_config_servers();

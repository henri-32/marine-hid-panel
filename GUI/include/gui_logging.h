#pragma once

#include <source_location>
#include <string_view>

namespace gui_logging {

// Loggt I: message mit grüner Farbe
void info(std::string_view message);

// Loggt W: message mit gelber Farbe
void warning(std::string_view message);

// Loggt E [Betreffende Code Zeile und Funktionsname] message mit roter Farbe
void error(std::string_view message,
           std::source_location location = std::source_location::current());

} // namespace gui_logging


// Zusätzliche Makros für einfaches Tippen beim Logging
#define GUI_LOGI(message) ::gui_logging::info(message)
#define GUI_LOGW(message) ::gui_logging::warning(message)
#define GUI_LOGE(message) ::gui_logging::error(message)

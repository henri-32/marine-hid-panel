#include "gui_logging.h"

#include <iostream>
#include <string>

namespace {

constexpr std::string_view GREEN = "\033[32m";
constexpr std::string_view YELLOW = "\033[33m";
constexpr std::string_view RED = "\033[31m";
constexpr std::string_view RESET = "\033[0m";

void write_log(std::ostream &stream, std::string_view color,
               std::string_view level, std::string_view message) {
  stream << color << level << ": " << message << RESET << '\n';
}

} // namespace

namespace gui_logging {

void info(std::string_view message) {
  write_log(std::cout, GREEN, "I", message);
}

void warning(std::string_view message) {
  write_log(std::cout, YELLOW, "W", message);
}

void error(std::string_view message, std::source_location location) {
  write_log(std::cerr, RED,
            "E [" + std::string(location.file_name()) + ":" +
                std::to_string(location.line()) + " in function \n" +
                location.function_name() + "]",
            message);
}

} // namespace gui_logging

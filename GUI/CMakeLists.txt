cmake_minimum_required(VERSION 3.15)
project(marine_HID_GUI LANGUAGES C CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_subdirectory(
	../third_party/fltk
	${CMAKE_BINARY_DIR}/fltk-build
)

add_executable(marine_HID_GUI
	src/main.cpp
	src/window_handling.cpp
	src/comm_service.cpp
	src/button_callbacks.cpp
    src/network_callbacks.cpp
	src/application_callbacks.cpp
	src/gui_logging.cpp
	../third_party/cobs-c/cobs.c
)

target_link_libraries(marine_HID_GUI PRIVATE
	fltk::fltk
)

target_include_directories(marine_HID_GUI PRIVATE
	"${CMAKE_CURRENT_SOURCE_DIR}/include"
	"../shared"
	"../third_party"
)

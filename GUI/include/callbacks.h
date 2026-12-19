#pragma once

#include <FL/Fl_Widget.H>


void connection_rcv_cb(int fd, void* data);
void connect_to_panel_cb(Fl_Widget * widget, void* data);
void synchronize_config_cb(Fl_Widget* Widget, void* data);


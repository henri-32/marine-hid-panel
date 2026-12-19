#pragma once

#include <FL/Fl_Box.H>
#include <FL/Fl_Button.H>
#include <FL/Fl_Menu_Bar.H>
#include <FL/Fl_Window.H>
#include <FL/Fl_Widget.H>


void connection_rcv_cb(int fd, void* data);
void connect_to_panel_cb(Fl_Widget * widget, void* data);


#include "window_handling.h"
#include "shared_types.h"
#include "zpp_bits/zpp_bits.h"
#include <arpa/inet.h>
#include <ifaddrs.h>
#include <iostream>
#include <net/if.h>
#include <netinet/in.h>

MainWindow::MainWindow(int x, int y, WindowContext *ctx)
    : Fl_Window(x, y), ctx_(ctx) {
  init();
  this->show();
};

void MainWindow::init() {

  resizable(this);
  Fl::scheme("gtk+");
  Fl::background(41, 51, 71);
  Fl::foreground(174, 189, 242);
  Fl::visible_focus(0);
  menu_bar_ = new Fl_Menu_Bar(0, 0, this->w(), 15);
  menu_bar_->show();
  init_connect_to_panel_button();
};


void MainWindow::init_connect_to_panel_button() {
  connect_to_panel_button_ =
      new Fl_Button(20, 20, 140, 30, "Connect to Panel\n");
  connect_to_panel_button_->show();
  connect_to_panel_button_->callback(connect_to_panel_cb, this);
};

void MainWindow::redraw_connection_status() {};

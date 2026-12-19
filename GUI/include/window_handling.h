#pragma once
#include "socket_handling.h"
#include "callbacks.h"
#include <FL/Fl.H>
#include <FL/Fl_Box.H>
#include <FL/Fl_Button.H>
#include <FL/Fl_Menu_Bar.H>
#include <FL/Fl_Window.H>

struct WindowContext {
  SocketServer *sockServer{};
};

class MainWindow : public Fl_Window {
public:
  MainWindow(int x, int y, WindowContext *ctx);

  void init();
  void init_connect_to_panel_button();
  void init_sync_config_button();
  void redraw_connection_status();

  WindowContext *ctx_;

  struct State {
    bool tcp_connection = false;

  } state;

private:
  Fl_Menu_Bar *menu_bar_;
  Fl_Button *connect_to_panel_button_;
  Fl_Button *sync_config_button_;
};

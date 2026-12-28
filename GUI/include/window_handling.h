#pragma once
#include "callbacks.h"
#include "comm_server.h"
#include <FL/Fl.H>
#include <FL/Fl_Box.H>
#include <FL/Fl_Button.H>
#include <FL/Fl_Menu_Bar.H>
#include <FL/Fl_Window.H>
#include <unistd.h>

struct WindowContext {
  CommServer *commServer{};
};

class MainWindow : public Fl_Window {
public:
  MainWindow(int x, int y, WindowContext *ctx);
  ~MainWindow() { close(ctx_->commServer->panel_comm_fd_); }

  void init();
  void init_connect_to_panel_button();
  void init_sync_config_button();
  void redraw_connection_status();

  WindowContext *ctx_;

  struct State {
    bool tcp_connection = false;
    bool config_request_pending = false;

  } state_;

private:
  Fl_Menu_Bar *menu_bar_;
  Fl_Button *connect_to_panel_button_;
  Fl_Button *sync_config_button_;
};

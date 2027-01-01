#pragma once
#include "button_callbacks.h"
#include "comm_service.h"
#include <FL/Fl.H>
#include <FL/Fl_Box.H>
#include <FL/Fl_Button.H>
#include <FL/Fl_Menu_Bar.H>
#include <FL/Fl_Window.H>
#include <unistd.h>

class MainWindow : public Fl_Window {
public:
  MainWindow(int x, int y);

  void init();
  void init_connect_to_panel_button();
  void init_sync_config_button();
  void redraw_connection_status();
  void urgent_notification(std::string note);

  struct ApplicationState {
    bool tcp_connection = false;
    protocol::configuration_t local_cfg_;
    protocol::configuration_t current_panel_cfg_;

  } app_state_;

  Fl_Menu_Bar *menu_bar_;
  Fl_Button *connect_to_panel_button_;
  Fl_Button *sync_config_button_;
};

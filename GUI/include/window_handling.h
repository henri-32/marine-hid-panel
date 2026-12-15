#pragma once
#include "socket_handling.h"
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
  void init_discover_();

  WindowContext *ctx_;

private:
  Fl_Menu_Bar *menu_bar_;
  Fl_Button *discover_;
};

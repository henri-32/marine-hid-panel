#include "socket_handling.h"
#include "window_handling.h"
#include <FL/Fl.H>
#include <FL/Fl_Box.H>
#include <FL/Fl_Window.H>
#include <unistd.h>

SocketServer sockServer{};
WindowContext ctx{
    .sockServer = &sockServer,
};


int main(int argc, char **argv) {
  MainWindow *mywindow = new MainWindow(900, 500, &ctx);

  return Fl::run();
};

#include "comm_service.h"
#include "window_handling.h"
#include <FL/Fl.H>
#include <FL/Fl_Box.H>
#include <FL/Fl_Window.H>
#include <unistd.h>

int main(int argc, char **argv) {

  MainWindow *mywindow = new MainWindow(900, 500);

  return Fl::run();
};

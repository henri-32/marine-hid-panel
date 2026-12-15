#include "window_handling.h"
#include "shared_types.h"
#include <arpa/inet.h>
#include <iostream>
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
  init_discover_();
};

void recieve_discovery_cb(int fd, void *data) {
  uint16_t buf;

  sockaddr_in panel_addr{};
  socklen_t panel_len = sizeof(panel_addr);

  int recieved =
      recvfrom(fd, &buf, sizeof(buf), 0,
               reinterpret_cast<sockaddr *>(&panel_addr), &panel_len);

  if (recieved <= 0) {
    std::cerr << "Failed to recieve discovery msg\n";
    return;
  }

  if (buf & CONFIG_FIRMWARE_IDENTIFICATION_TAG) {
    static_cast<WindowContext *>(data)->sockServer->tcp_connect_to_panel(
        &panel_addr);
  } else {
    std::cerr << "Wrong Identification Tag received during Discovery\n";
  }

  return;
};

void discover_callback(Fl_Widget *widget, void *data) {
  MainWindow *wdw = static_cast<MainWindow *>(data);
  SocketServer *ss = wdw->ctx_->sockServer;
  int ds_fd = ss->discovery_sock();

  uint16_t msg = CONFIG_GUI_IDENTIFICATION_TAG;

  sockaddr_in dest{};
  dest.sin_port = htons(CONFIG_COMM_PORT);
  dest.sin_family = AF_INET;
  inet_pton(AF_INET, "255.255.255.255", &dest.sin_addr);
  int r = sendto(ds_fd, &msg, sizeof(msg), 0,
                 reinterpret_cast<sockaddr *>(&dest), sizeof(dest));

  if (r == -1) {
    std::cerr << "Failed to send discovery UDP Datagram\n";
    return;
  };

  Fl::add_fd(ds_fd, FL_READ, recieve_discovery_cb, wdw->ctx_);
};

void MainWindow::init_discover_() {
  discover_ = new Fl_Button(20, 20, 140, 30, "Discover Panel\n");
  discover_->show();
  discover_->callback(discover_callback, this);
};

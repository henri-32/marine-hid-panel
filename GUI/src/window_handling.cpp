#include "window_handling.h"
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
  socklen_t panel_l = sizeof(panel_addr);

  int recieved = recvfrom(fd, &buf, sizeof(buf), 0,
                          reinterpret_cast<sockaddr *>(&panel_addr), &panel_l);

  if (recieved <= 0) {
    std::cerr << "Failed to recieve discovery msg";
    return;
  }

  if (buf != 0x0F0F) {
    std::cerr << "Discovery msg received but contained wrong identifier";
    return;
  }

  int r = static_cast<WindowContext *>(data)->sockServer->tcp_connect_to_panel(
      &panel_addr);

  return;
};

void discover_callback(Fl_Widget *widget, void *data) {
  MainWindow *wdw = static_cast<MainWindow *>(data);
  SockServer *ss = wdw->ctx_->sockServer;
  int ds_fd = ss->discovery_sock();

  uint16_t buf = 0x0F0F;

  sockaddr_in dest{};
  dest.sin_port = htons(42000);
  dest.sin_family = AF_INET;
  inet_pton(AF_INET, "255.255.255.255", &dest.sin_addr);
  int r = sendto(ds_fd, &buf, sizeof(buf), 0,
                 reinterpret_cast<sockaddr *>(&dest), sizeof(dest));

  if (r == -1) {
    std::cerr << "Failed to send discovery UDP Datagram";
    return;
  };

  Fl::add_fd(ds_fd, FL_READ, recieve_discovery_cb, wdw->ctx_);
};

void MainWindow::init_discover_() {
  discover_ = new Fl_Button(20, 20, 140, 30, "Discover Panel");
  discover_->show();
  discover_->callback(discover_callback, this);
};

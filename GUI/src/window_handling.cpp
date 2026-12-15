#include "window_handling.h"
#include "shared_types.h"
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
  } else {
    std::cout << "Recieved discovery answer from Panel\n";
  }

  if (buf & CONFIG_FIRMWARE_IDENTIFICATION_TAG) {
    std::cout << "Correct Panel identification\n";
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

  ifaddrs *interfaces = nullptr;
  if (getifaddrs(&interfaces) == -1) {
    std::cerr << "getifaddr failed";
  }

  int r = 0;
  for (ifaddrs *ifa = interfaces; ifa != nullptr; ifa = ifa->ifa_next) {
    if (!ifa->ifa_addr || ifa->ifa_addr->sa_family != AF_INET) {
      continue;
    }

    if (!(ifa->ifa_flags & IFF_UP) || !(ifa->ifa_flags & IFF_BROADCAST) ||
        !ifa->ifa_broadaddr) {
      continue;
    }

    sockaddr_in dest = *reinterpret_cast<sockaddr_in *>(ifa->ifa_broadaddr);
    dest.sin_port = htons(CONFIG_COMM_PORT);

    std::cout << "Send UDP Discovery...\n";
    r = sendto(ds_fd, &msg, sizeof(msg), 0, reinterpret_cast<sockaddr *>(&dest),
               sizeof(dest));
    char buf_addr[16];
    std::cout << "To Interface IP:"
              << inet_ntop(AF_INET, &dest.sin_addr, buf_addr, sizeof(buf_addr));

    if (r == -1) {
      std::cerr << "Failed to send discovery UDP Datagram\n";
      return;
    } else {
      std::cout << "\nSuccess\n";
    }
  }

  Fl::add_fd(ds_fd, FL_READ, recieve_discovery_cb, wdw->ctx_);
};

void MainWindow::init_discover_() {
  discover_ = new Fl_Button(20, 20, 140, 30, "Discover Panel\n");
  discover_->show();
  discover_->callback(discover_callback, this);
};

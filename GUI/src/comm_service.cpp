#include "comm_service.h"
#include "FL/Fl.H"
#include "cobs-c/cobs.h"
#include "gui_logging.h"
#include "netinet/tcp.h"
#include "zpp_bits/zpp_bits.h"
#include <arpa/inet.h>
#include <cerrno>
#include <cstring>
#include <netinet/in.h>
#include <string>
#include <unistd.h>

namespace {

// Interne Implementierungsklasse; nicht Teil der öffentlichen API.
class CS {
public:
  int get_discovery_fd();
  int tcp_connect_to_panel(sockaddr_in *panel_addr);
  int send(protocol::msg_t msg);
  void close_tcp_connection();

  int discovery_fd_ = -1;
  int panel_comm_fd_ = -1;
};

// Gibt die statische Instanz für die Wrapperfunktionen zurück
CS &cs_instance() {
  static CS instance;
  return instance;
}

/********************************************************************************
 * Stellt einen UDP-Socket für die Discovery bereit.
 *
 * Ein bereits gespeicherter Deskriptor wird direkt zurückgegeben.
 *
 * returns: Deskriptor des UDP-Sockets oder -1 bei einem Fehler
 */
int CS::get_discovery_fd() {
  // Gespeicherten Deskriptor zurückgeben, falls bereits einer vorhanden ist.
  if (discovery_fd_ != -1) {
    GUI_LOGW("Tried to request Dicovery file descriptor more than once");
    return discovery_fd_;
  }

  // Adresse und Kommunikationsport für die Discovery vorbereiten.
  sockaddr_in addr{};
  addr.sin_port = htons(protocol::CONFIG_COMM_PORT);

  // UDP-Socket erzeugen, speichern und Broadcast-Nachrichten aktivieren.
  discovery_fd_ = socket(AF_INET, SOCK_DGRAM, 0);
  int option = 1;
  setsockopt(discovery_fd_, SOL_SOCKET, SO_BROADCAST, &option, sizeof(1));

  return discovery_fd_;
};

/********************************************************************************
 * Baut eine TCP-Verbindung zum Panel auf.
 *
 * panel_addr: Pointer auf die Socket-Adresse des Panels
 *
 * returns:    0 bei erfolgreichem Verbindungsaufbau/bestehender Verbindung, 1
 * bei einem Fehler;
 */
int CS::tcp_connect_to_panel(sockaddr_in *panel_addr) {
  // Vorhandenen Deskriptor zurückgeben, statt eine weitere Verbindung
  // aufzubauen.
  if (panel_comm_fd_ != -1) {
    GUI_LOGW("Tried to request Discovery file descriptor more than once");
    return 0;
  }

  // TCP-Socket für die Panel-Verbindung erzeugen.
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  int enable = 1;

  int opt_r =
      setsockopt(sock, SOL_SOCKET, SO_KEEPALIVE, &enable, sizeof(enable));

  if (opt_r != 0) {
    GUI_LOGE("Failed to set sockopt SO_KEEPALIVE");
  }

  int keep_count = 5;
  opt_r = setsockopt(sock, IPPROTO_TCP, TCP_KEEPCNT, &keep_count,
                     sizeof(keep_count));
  if (opt_r != 0) {
    GUI_LOGE("Failed to set sockopt TCP_KEEPCNT");
  }

  int keep_idle = 5;
  opt_r = setsockopt(sock, IPPROTO_TCP, TCP_KEEPIDLE, &keep_idle,
                     sizeof(keep_idle));

  if (opt_r != 0) {
    GUI_LOGE("Failed to set sockopt TCP_KEEPIDLE");
  }

  int keep_interval = 3;
  opt_r = setsockopt(sock, IPPROTO_TCP, TCP_KEEPINTVL, &keep_interval,
                     sizeof(keep_interval));

  if (opt_r != 0) {
    GUI_LOGE("Failed to set sockopt TCP_KEEPINTVL");
  }

  // TCP-Verbindung zur übergebenen Panel-Adresse aufbauen.
  GUI_LOGI("Connecting to panel over TCP");
  int connect_r = connect(sock, reinterpret_cast<sockaddr *>(panel_addr),
                          sizeof(*panel_addr));

  if (connect_r != 0) {
    // Fehler mit der Systemfehlermeldung protokollieren.
    GUI_LOGE(std::string("TCP connection to panel failed: ") +
             std::strerror(errno));
    return 1;
  } else {
    // Erfolg protokollieren und den Deskriptor speichern.
    GUI_LOGI("TCP connection to panel established");
    panel_comm_fd_ = sock;

    return 0;
  }
};

/********************************************************************************
 * Sendet eine Protokollnachricht über die TCP-Verbindung zum Panel.
 *
 * msg:       Zu sendende Protokollnachricht
 *
 * returns:   0 bei Erfolg, 1 bei Fehler
 */
int CS::send(protocol::msg_t msg) {

  if (panel_comm_fd_ == -1) {
    GUI_LOGW("Tried to send message while no active TCP connection");
    return 1;
  }
  // Nachricht serialisieren, COBS-codieren und über den TCP-Socket senden.
  if (protocol::send_msg_out(msg, panel_comm_fd_, ::send) != 0) {
    return 1;
  };
  return 0;
}

/********************************************************************************
 * Schließt die TCP-Verbindung zum Panel.
 */
void CS::close_tcp_connection() {
  // Gespeicherten TCP-Deskriptor aus der FL Überwachung nehmen und schließen.
  Fl::remove_fd(panel_comm_fd_);
  close(panel_comm_fd_);
  // Verbindung als getrennt markieren.
  panel_comm_fd_ = -1;
};

} // namespace

namespace comm_service {

// Alle öffentlichen Funktionen verwenden dieselbe verborgene Instanz.
int get_discovery_fd() { return cs_instance().get_discovery_fd(); }

int tcp_connect_to_panel(sockaddr_in *panel_addr) {
  return cs_instance().tcp_connect_to_panel(panel_addr);
}

int send(protocol::msg_t msg) { return cs_instance().send(msg); }

int get_panel_comm_fd() { return cs_instance().panel_comm_fd_; }

void close_tcp_connection() { cs_instance().close_tcp_connection(); }

} // namespace comm_service

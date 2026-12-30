#include "comm_service.h"
#include "cobs-c/cobs.h"
#include "gui_logging.h"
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
CS& cs_instance() {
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
  int fd = socket(AF_INET, SOCK_STREAM, 0);

  // TCP-Verbindung zur übergebenen Panel-Adresse aufbauen.
  GUI_LOGI("Connecting to panel over TCP");
  int r = connect(fd, reinterpret_cast<sockaddr *>(panel_addr),
                  sizeof(*panel_addr));

  if (r != 0) {
    // Fehler mit der Systemfehlermeldung protokollieren.
    GUI_LOGE(std::string("TCP connection to panel failed: ") +
             std::strerror(errno));
    return 1;
  } else {
    // Erfolg protokollieren und den Deskriptor speichern.
    GUI_LOGI("TCP connection to panel established");
    panel_comm_fd_ = fd;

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
  // Gespeicherten TCP-Deskriptor schließen.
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

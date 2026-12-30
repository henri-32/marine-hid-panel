#include "comm_server.h"
#include "FL/Fl.H"
#include "cobs-c/cobs.h"
#include "gui_logging.h"
#include "zpp_bits/zpp_bits.h"
#include <arpa/inet.h>
#include <cstring>
#include <netinet/in.h>
#include <string>
#include <unistd.h>

/********************************************************************************
 * Stellt einen UDP-Socket für die Discovery bereit.
 *
 * Ein bereits gespeicherter Deskriptor wird direkt zurückgegeben.
 *
 * returns: Deskriptor des UDP-Sockets oder -1 bei einem Fehler
 */
int CS::discovery_sock() {
  // Gespeicherten Deskriptor zurückgeben, falls bereits einer vorhanden ist.
  if (discovery_fd_ != -1) {
    GUI_LOGW("Tried to request Dicovery file descriptor more than once");
    return discovery_fd_;
  }

  // Adresse und Kommunikationsport für die Discovery vorbereiten.
  sockaddr_in addr{};
  addr.sin_port = htons(protocol::CONFIG_COMM_PORT);

  // UDP-Socket erzeugen und Broadcast-Nachrichten aktivieren.
  int discovery_send = socket(AF_INET, SOCK_DGRAM, 0);
  int option = 1;
  setsockopt(discovery_send, SOL_SOCKET, SO_BROADCAST, &option, sizeof(1));

  return discovery_send;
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
 * Schließt die TCP-Verbindung zum Panel und setzt den Deskriptor zurück.
 */
void CS::close_tcp_connection() {
  // Gespeicherten TCP-Deskriptor schließen.
  close(panel_comm_fd_);
  // Verbindung als getrennt markieren.
  panel_comm_fd_ = -1;
};

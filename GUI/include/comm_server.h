#pragma once
#include "protocol.h"
#include <netinet/in.h>
#include <sys/socket.h>

// Verwaltet die Sockets für die Discovery und die Panel-Kommunikation.
static class CS {
public:
  /********************************************************************************
   * Stellt einen UDP-Socket für die Discovery bereit.
   *
   * Ein bereits gespeicherter Deskriptor wird direkt zurückgegeben.
   *
   * returns: Deskriptor des UDP-Sockets oder -1 bei einem Fehler
   */
  int discovery_sock();

  /********************************************************************************
   * Baut eine TCP-Verbindung zum Panel auf.
   *
   * panel_addr: Pointer auf die Socket-Adresse des Panels
   *
   * returns:    0 bei erfolgreichem Verbindungsaufbau/bestehender Verbindung, 1
   * bei einem Fehler;
   */
  int tcp_connect_to_panel(sockaddr_in *panel_addr);

  /********************************************************************************
   * Sendet eine Protokollnachricht über die TCP-Verbindung zum Panel.
   *
   * msg:       Zu sendende Protokollnachricht
   *
   * returns:   0 bei Erfolg, 1 bei Fehler
   */
  int send(protocol::msg_t msg);

  /********************************************************************************
   * Schließt die TCP-Verbindung zum Panel und setzt den Deskriptor zurück.
   *
   * Der Rückgabewert von close() wird derzeit nicht ausgewertet.
   */
  void close_tcp_connection();

  int discovery_fd_ = -1;
  int panel_comm_fd_ = -1;
} cs;

namespace comm_server {
// Wrapper um die Klasse, um sie ohne Durchreichen der Instanzen erreichbar zu
// machen

inline int discovery_sock() { return cs.discovery_sock(); }

inline int tcp_connect_to_panel(sockaddr_in *panel_addr) {
  return cs.tcp_connect_to_panel(panel_addr);
}

inline int send(protocol::msg_t msg) { return cs.send(msg); }

inline int get_panel_comm_fd() { return cs.panel_comm_fd_; }

inline void close_tcp_connection() { cs.close_tcp_connection(); }

}; // namespace comm_server

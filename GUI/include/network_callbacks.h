#pragma once
#include "protocol.h"

namespace network {

/********************************************************************************
 * Serialisiert eine Discovery-Nachricht und sendet sie über die geeigneten
 * IPv4-Broadcast-Schnittstellen.
 *
 * fd:        Deskriptor des UDP-Sockets für die Discovery
 * msg:       Zu sendende Discovery-Nachricht
 *
 * returns:   0 bei Erfolg 1 bei Fehler
 */
int send_udp_discovery_via_wifi_if(int fd, protocol::msg_t msg);

/********************************************************************************
 * Empfängt eine UDP-Discovery-Antwort und prüft die Panel-Kennung.
 *
 * Bei einer gültigen Handshake-Nachricht wird die TCP-Verbindung zum Panel
 * aufgebaut und der zugehörige Socket in die FLTK-Ereignisschleife
 * aufgenommen.
 *
 * fd:        Deskriptor des lesebereiten Discovery-Sockets
 * data:      Pointer auf das Hauptfenster
 */
void discovery_rcv_cb(int fd, void *data);

}; // namespace network

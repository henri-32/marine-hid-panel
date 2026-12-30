#pragma once

#include "protocol.h"
#include <netinet/in.h>
#include <sys/socket.h>

namespace comm_service {

/********************************************************************************
 * Stellt einen UDP-Socket für die Discovery bereit.
 *
 * Ein bereits vorhandener Deskriptor wird wiederverwendet.
 *
 * returns: Deskriptor des UDP-Sockets oder -1 bei einem Fehler
 */
int get_discovery_fd();

/********************************************************************************
 * Baut eine TCP-Verbindung zum Panel auf.
 *
 * panel_addr: Pointer auf die Socket-Adresse des Panels
 *
 * returns:    0 bei erfolgreichem Verbindungsaufbau/bestehender Verbindung, 1
 *             bei einem Fehler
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
 * Gibt den Deskriptor der aktuellen TCP-Verbindung zum Panel zurück.
 *
 * returns: Deskriptor oder -1, wenn keine Verbindung gespeichert ist
 */
int get_panel_comm_fd();

/********************************************************************************
 * Schließt die TCP-Verbindung zum Panel und setzt den Deskriptor zurück.
 *
 * Der Rückgabewert von close() wird derzeit nicht ausgewertet.
 */
void close_tcp_connection();

} // namespace comm_service

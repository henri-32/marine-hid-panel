#include "network_callbacks.h"
#include "gui_logging.h"
#include "window_handling.h"
#include <arpa/inet.h>
#include <ifaddrs.h>
#include <net/if.h>
#include <netinet/in.h>

namespace network {

// Vorwärtsdeklaration
void tcp_fd_ready_to_read_cb(int fd, void *data);

/********************************************************************************
 * Serialisiert eine Discovery-Nachricht und sendet sie über die geeigneten
 * IPv4-Broadcast-Schnittstellen.
 *
 * fd:        Deskriptor des UDP-Sockets für die Discovery
 * msg:       Zu sendende Discovery-Nachricht
 *
 * returns:   0 bei Erfolg 1 bei Fehler
 */
int send_udp_discovery_via_wifi_if(int fd, protocol::msg_t msg) {

  // Nachricht für die Übertragung serialisieren.
  uint8_t send_buf[sizeof(msg)];

  zpp::bits::out out{send_buf, zpp::bits::endian::big{}};

  if (failure(out(msg))) {
    GUI_LOGE("Failed to serialize UDP discovery message");
  };

  // Verfügbare Netzwerkschnittstellen ermitteln.
  ifaddrs *interfaces = nullptr;
  if (getifaddrs(&interfaces) == -1) {
    GUI_LOGE("Failed to enumerate network interfaces");
  }

  int r = 0;
  // Alle Netzwerkschnittstellen der Reihe nach prüfen.
  for (ifaddrs *ifa = interfaces; ifa != nullptr; ifa = ifa->ifa_next) {
    // Einträge ohne IPv4-Adresse überspringen.
    if (!ifa->ifa_addr || ifa->ifa_addr->sa_family != AF_INET) {
      continue;
    }

    // Nur aktive Schnittstellen mit Broadcast-Adresse berücksichtigen.
    if (!(ifa->ifa_flags & IFF_UP) || !(ifa->ifa_flags & IFF_BROADCAST) ||
        !ifa->ifa_broadaddr) {
      continue;
    }

    // Broadcast-Adresse und Kommunikationsport als Ziel festlegen.
    sockaddr_in dest = *reinterpret_cast<sockaddr_in *>(ifa->ifa_broadaddr);
    dest.sin_port = htons(protocol::CONFIG_COMM_PORT);

    // Discovery-Nachricht an die Broadcast-Adresse senden.
    r = sendto(fd, &send_buf, sizeof(send_buf), 0,
               reinterpret_cast<sockaddr *>(&dest), sizeof(dest));

    // Zieladresse für die Logausgabe aufbereiten.
    char buf_addr[16];

    const char *address =
        inet_ntop(AF_INET, &dest.sin_addr, buf_addr, sizeof(buf_addr));
    GUI_LOGI(std::string("Sending UDP discovery to interface IP ") +
             (address != nullptr ? address : "<unknown>"));

    // Ergebnis des Sendevorgangs protokollieren.
    if (r == -1) {
      GUI_LOGE("Failed to send UDP discovery datagram");
      return 1;
    } else {
      GUI_LOGI("UDP discovery datagram sent successfully");
    }
  }
  return 0;
}

/********************************************************************************
 * Empfängt eine UDP-Discovery-Antwort und prüft die Panel-Kennung.
 *
 * Bei einer gültigen Handshake-Nachricht wird die TCP-Verbindung zum Panel
 * aufgebaut und der zugehörige Socket in die FLTK-Ereignisschleife
 * aufgenommen.
 * Außerdem wird der app_state und das Label des aufrufenden Buttons
 * aktualisiert.
 *
 * fd:        Deskriptor des lesebereiten Discovery-Sockets
 * data:      Pointer auf das Hauptfenster
 */
void discovery_rcv_cb(int fd, void *data) {
  auto wdw = static_cast<MainWindow *>(data);
  uint8_t buf[sizeof(protocol::msg_t) * 2];

  sockaddr_in panel_addr{};
  socklen_t panel_len = sizeof(panel_addr);

  // Discovery-Antwort einschließlich der Absenderadresse empfangen.
  int received =
      recvfrom(fd, &buf, sizeof(buf), 0,
               reinterpret_cast<sockaddr *>(&panel_addr), &panel_len);

  if (received <= 0) {
    // TODO Fehlerbehandlung

    GUI_LOGE("Failed to receive UDP discovery message");
    return;
  } else {
    GUI_LOGI("Received UDP discovery answer from panel");
  }

  // Empfangene Daten deserialisieren.
  protocol::msg_t msg;
  zpp::bits::in in{buf, zpp::bits::endian::big{}};
  if (failure(in(msg))) {
    GUI_LOGE("Discovery message deserialization failed");
  };

  // Nur Handshake-Nachrichten weiterverarbeiten.
  if (msg.type != protocol::msgType::HANDSHAKE) {
    GUI_LOGW(
        "Received protocol of type other than HANDSHAKE during UDP Discovery");
    return;
  }

  // Identifikationstag der Firmware überprüfen.
  auto id = *std::get_if<protocol::ID_t>(&msg.payload);

  if (id != protocol::ID_t(protocol::CONFIG_FIRMWARE_IDENTIFICATION_TAG)) {
    GUI_LOGW("Discovery response contains an unexpected identification tag");
    return;
  }

  GUI_LOGI("Panel identification verified");

  // TCP-Verbindung zur Adresse des antwortenden Panels aufbauen.
  int r = comm_service::tcp_connect_to_panel(&panel_addr);

  // Verbindungsstatus bei erfolgreichem Verbindungsaufbau aktualisieren.
  if (r != 0) {
    return;
  }
  wdw->app_state_.tcp_connection = true;
  wdw->connect_to_panel_button_->label("Connection established");
  wdw->connect_to_panel_button_->labelcolor(fl_rgb_color(166, 218, 151));
  wdw->connect_to_panel_button_->redraw();

  // TCP-Socket für eingehende Daten in die FLTK-Ereignisschleife aufnehmen.
  Fl::add_fd(comm_service::get_panel_comm_fd(), FL_READ, tcp_fd_ready_to_read_cb,
             wdw);
};

/********************************************************************************
 * Empfängt eine Protokollnachricht von einem lesebereiten TCP-Socket.
 *
 * fd:        Deskriptor des lesebereiten TCP-Sockets
 * data:      Datapointer für den FLTK-Callback; derzeit ungenutzt aber
 * notwendig für FLTK callback Signatur
 */
void tcp_fd_ready_to_read_cb(int fd, void *data) {
  // Nachricht über die zentrale Protokollfunktion empfangen, decodieren und
  // deserialisieren.
  protocol::recv_result_t result =
      protocol::recv_msg_from_ready_to_read_fd(fd, ::recv);

  // Empfangs- oder Decodierungsfehler protokollieren.
  if (result.status != protocol::recv_status::OK || !result.msg) {
    auto wdw = static_cast<MainWindow *>(data);

    comm_service::close_tcp_connection();
    wdw->app_state_.tcp_connection = false;
    wdw->connect_to_panel_button_->label("Connect to panel");
    wdw->connect_to_panel_button_->labelcolor(FL_FOREGROUND_COLOR);
    wdw->connect_to_panel_button_->redraw();

    GUI_LOGE(std::string("Failed to receive a message in ") + __func__ +
             "TCP Connection terminated");
  }

  // TODO HIER MUSS DIE EIGENTLICHE MESSAGE VERARBEITUNG HIN
};

}; // namespace network

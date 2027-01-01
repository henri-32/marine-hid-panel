#include "button_callbacks.h"
#include "cobs-c/cobs.h"
#include "gui_logging.h"
#include "network_callbacks.h"
#include "window_handling.h"
#include "zpp_bits/zpp_bits.h"

/********************************************************************************
 * Callback des Buttons „Connect to Panel“.
 *
 * Startet die UDP-Discovery und registriert anschließend den Empfangs-Callback
 * für Antworten des Panels in der FLTK-Ereignisschleife.
 *
 * widget:    Das auslösende FLTK-Widget; wird hier nicht verwendet, ist aber
 *            für die FLTK-Callback-Signatur erforderlich
 * data:      Pointer auf das Hauptfenster
 */
void connect_to_panel_cb(Fl_Widget *widget, void *data) {
  MainWindow *wdw = static_cast<MainWindow *>(data);

  // Verbindungsstatus prüfen
  if (wdw->app_state_.tcp_connection) {
    GUI_LOGW("Try to connect to panel, while connection established");
    return;
  }

  // Socket für die UDP-Discovery abrufen.
  int ds_fd = comm_service::get_discovery_fd();

  // Handshake-Nachricht mit der Kennung der GUI zusammenstellen.
  protocol::msg_t msg{};
  msg.type = protocol::msgType::HANDSHAKE;
  msg.payload = protocol::ID_t(protocol::CONFIG_GUI_IDENTIFICATION_TAG);

  // Discovery-Nachricht über die WLAN-Schnittstellen versenden.
  network::send_udp_discovery_via_wifi_if(ds_fd, msg);

  // Sobald am Discovery-Socket Daten lesbar sind, soll FLTK den
  // Empfangs-Callback aufrufen
  Fl::add_fd(ds_fd, FL_READ, network::discovery_rcv_cb, wdw);
};

/********************************************************************************
 * Callback des Buttons „Synchronize Configuration with Panel“.
 * Fordert die aktuell im Panel gespeicherte Konfiguration an.
 *
 * Widget:    Das auslösende FLTK-Widget; wird hier nicht verwendet, ist aber
 *            für die FLTK-Callback-Signatur erforderlich
 * data:      Pointer auf das zugehörige Hauptfenster
 */
void synchronize_config_cb(Fl_Widget *Widget, void *data) {
  auto wdw = static_cast<MainWindow *>(data);

  // Anfrage mit der GUI-Kennung über den Kommunikationsserver senden.
  comm_service::send(
      {.type = protocol::msgType::REQUEST_STORED_CONFIG,
       .id = protocol::ID_t(protocol::CONFIG_GUI_IDENTIFICATION_TAG),
       .payload = true});
};

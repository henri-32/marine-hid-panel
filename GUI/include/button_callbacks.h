#pragma once

#include <FL/Fl_Widget.H>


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
void discovery_rcv_cb(int fd, void* data);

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
void connect_to_panel_cb(Fl_Widget * widget, void* data);

/********************************************************************************
 * Callback des Buttons „Synchronize Configuration with Panel“.
 * Fordert die aktuell im Panel gespeicherte Konfiguration an.
 *
 * Widget:    Das auslösende FLTK-Widget; wird hier nicht verwendet, ist aber
 *            für die FLTK-Callback-Signatur erforderlich
 * data:      Pointer auf das zugehörige Hauptfenster
 */
void synchronize_config_cb(Fl_Widget* Widget, void* data);


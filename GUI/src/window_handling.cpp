#include "window_handling.h"
#include "zpp_bits/zpp_bits.h"
#include <arpa/inet.h>
#include <ifaddrs.h>
#include <net/if.h>
#include <netinet/in.h>

/********************************************************************************
 * Erstellt das Hauptfenster und initialisiert die Bedienungselemente der GUI.
 *
 * x:        Breite des Fensters (erster Parameter von Fl_Window)
 * y:        Höhe des Fensters (zweiter Parameter von Fl_Window)
 */
MainWindow::MainWindow(int x, int y) : Fl_Window(x, y) {
  // Bedienungselemente erzeugen und das Fenster anschließend anzeigen.
  init();
  this->show();
};

/********************************************************************************
 * Initialisiert Layout, Farben und Bedienungselemente des Hauptfensters.
 */
void MainWindow::init() {

  // Größe des Fensters veränderbar machen.
  resizable(this);

  // FLTK-Schema und Farben der GUI festlegen.
  Fl::scheme("gtk+");
  Fl::background(41, 51, 71);
  Fl::foreground(174, 189, 242);
  Fl::visible_focus(0);

  // Menüleiste am oberen Fensterrand erstellen und anzeigen.
  menu_bar_ = new Fl_Menu_Bar(0, 0, this->w(), 15);
  menu_bar_->show();

  // Buttons für Verbindungsaufbau und Konfigurationssynchronisation erzeugen.
  init_connect_to_panel_button();
  init_sync_config_button();
};

/********************************************************************************
 * Erstellt und registriert den Button „Connect to Panel“.
 *
 * Als Callback-Daten wird dieses MainWindow-Objekt übergeben.
 */
void MainWindow::init_connect_to_panel_button() {
  // Button für den Verbindungsaufbau erzeugen und anzeigen.
  connect_to_panel_button_ =
      new Fl_Button(20, 20, 140, 30, "Connect to Panel\n");
  connect_to_panel_button_->show();

  // Callback registrieren.
  connect_to_panel_button_->callback(connect_to_panel_cb, this);
};

/********************************************************************************
 * Erstellt und registriert den Button „Synchronize Configuration with Panel“.
 *
 * Als Callback-Daten wird dieses MainWindow-Objekt übergeben.
 */
void MainWindow::init_sync_config_button() {
  // Button für die Konfigurationssynchronisation erzeugen und anzeigen.
  sync_config_button_ =
      new Fl_Button(20, 80, 140, 30, "Synchronize Configuration with Panel");
  sync_config_button_->show();

  // Callback registrieren.
  sync_config_button_->callback(synchronize_config_cb, this);
};

/********************************************************************************
 * Aktualisiert die Anzeige des Verbindungsstatus.
 */
void MainWindow::redraw_connection_status() {};

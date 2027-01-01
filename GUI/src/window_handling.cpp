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
 * Blendet das übergebene Widget aus und löscht es anschließend.
 *
 * Der Callback entfernt temporäre Benachrichtigungs-Buttons nach einem Klick.
 * Beim Löschen entfernt FLTK das Widget auch aus seiner Parent-Group.
 *
 * wdg:  Pointer auf das auszublendende und zu löschende Widget
 * data: Ungenutzt, für die FLTK-Callback-Signatur erforderlich
 */
void hide_itself_cb(Fl_Widget *wdg, void *data) {
  wdg->hide();
  delete wdg;
}

/********************************************************************************
 * Erstellt einen temporären Button für eine dringende Benachrichtigung.
 *
 * Der Button wird dem Hauptfenster hinzugefügt und mit dem übergebenen Text
 * beschriftet.
 * Ein Klick löscht den Button über hide_delete_itself.
 *
 * note: Anzuzeigender Benachrichtigungstext
 */
void MainWindow::urgent_notification(std::string notification) {
  auto notification_btn = new Fl_Button(300, 300, 300, 300, "");
  this->add(notification_btn);

  notification_btn->copy_label(notification.c_str());
  notification_btn->show();
  notification_btn->color(fl_rgb_color(219, 78, 25));
  notification_btn->labelcolor(fl_rgb_color(40, 43, 61));
  notification_btn->callback(hide_itself_cb);
  this->redraw();
}

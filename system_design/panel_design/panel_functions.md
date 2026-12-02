<!-- Bei Änderungen dieser Datei müssen mindestens folgende Dateien aktualisiert 
werden:
- Panel Layout.tex
--> 

## Übersicht
Dieses Dokument beschreibt die Softwarefunktionen der Zielanwendung OpenCPN, 
welche durch das Bedienpanel des Projekts aufgerufen werden sollen. <br>
Die Menge dieser Funktionen, welche das Panel aufrufen kann und soll wird durch 
eine Beschränkung und eine Designentscheidung eingegrenzt.

- OpenCPN ermöglicht keine Zuordnung von Tastaturereignissen zu internen 
  Funktionen. Es bietet eine feste Liste von Shortcuts an:<br>
[Link zu OpenCPN Keyboard 
Shortcuts](https://opencpn.org/wiki/dokuwiki/doku.php?id=opencpn:manual_basic:ui_user_interface:keyboard_shortcuts:keysort) 
<br>

    Funktionen, die OpenCPN nicht als Shortcut nach außen anbietet, können durch 
einen generischen HID-Controller welcher Tastaturereignisse überträgt 
selbstverständlich nicht angesprochen werden.

- Funktionen, die zwar als Shortcut angeboten werden, jedoch in der bisherigen 
  praktischen Nutzung von OpenCPN nicht regelmäßig während des Segelns benutzt 
wurden, werden zugunsten der Kompaktheit nicht bei der physischen Gestaltung des 
Panels berücksichtigt.<br>
    Sie sollen allerdings über die Desktopanwendung als Konfigurationsoptionen 
angeboten werden.<br>

Die im Folgenden aufgeführten (fettgedruckten) Funktionen sin diejenigen, welche 
durch das Bedienpanel tatsächlich mittels direkter Tastendrücke aufgerufen 
werden sollen.


## OpenCPN Kartenmanipulation 
Verschieben der Seekarte, Zoomen, sowie die Zentrierung der Karte auf die eigene
Schiffsposition sind die praktisch am häufigsten genutzten Interaktionen. 
Verschieben und Zoomen ist auf kleineren Bildschirmen nötig, um 
"Situational Awareness" aufrecht erhalten zu können. 

Daraus ergeben sich folgende OpenCPN Funktionen die aufgerufen werden 
sollten:<br>
- **Zoom in**<br>
- **Zoom out**<br> 
- **Pan right**<br>
- **Pan left**<br>
- **Pan up**<br>
- **Pan down**<br><br>
- **Center Ship/Auto Follow**<br>
Die aktuelle Schiffsposition wird auf der Karte zentriert und die Kartenansicht 
folgt dem Schiff, wenn es sich bewegt. Das ist vergleichbar mit gängigen 
Navigationsanwendungen in Pkw.<br>
Diese Funktion muss deaktiviert sein, um die Karte verschieben zu können.


## OpenCPN Optionen
Neben den Kartenmanipulationen gibt es einige OpenCPN Optionen die im Laufenden 
Betrieb regelmäßig geändert werden.

- **Cycle Light Scheme** (Day Night) <br>
Das Umschalten des Beleuchtungsschemas ist
für Nachtfahrten relvant, da helle Ansichten die Nachtsicht nachhaltig
beeinträchtigen können. Bei wechselnden Lichtverhältnissen sollte die Helligkeit
schnell für bessere Sichtbarkeit umgeschaltet werden können.

Die folgenden Optionen beeinflussen die Menge an Informationen, welche auf der
Karte dargestellt werden. Da diese auf kleinen Bildschirmen optisch sehr präsent
sein können, kann es sinnvoll sein, diese nur bei Bedarf einzuschalten.

- **Toggle ENC Text**<br>
Textbeschreibung von Ortschaften markanten Gebäuden und ähnlichem auf der 
Karte<br><br>

- **Toggle ENC Lights**<br>
Anzeigen von Leuchtfeuersektoren auf der Karte<br><br>

- **Toggle ENC Soundings**<br>
Anzeigen von Tiefenmessungen auf der Karte<br><br>

## OpenCPN Route
- **Activate Next Waypoint** \
    Beim Verkürzen von vorgeplanten Routen, aktiviert diese Aktion den nächsten
    Wegpunkt und aktualisiert damit Distanzen zum Ziel, Estimated Time of 
Arrival und Sollkurse. 

- **Measure** <br>
Das Measure Instrument wird aktiviert. Dies ermöglicht das Messen von Distanzen 
und Kompasspeilungen auf der Karte. Diese Messungen werden dann mittels Maus 
durchgeführt.

## Mouse Interaktion <br>
Mittels eines Joysticks sollen die folgenden Mouse Interaktionen eine 
vollständige Bedienung der Anwendung ermöglichen:<br>
- **Mouse Movement**<br>
- **LMSB**<br>
- **RMSB**<br>

## Wartung
Folgende von der Zielanwendung unabhängige Funktionen sollte das Panel 
anbieten:<br>
- **Power**<br>
Die Stromversorgung des Panels und des verbundenen Mikrocontrollers sollte 
vollständig getrennt werden können.<br>
- **Status**<br><br>
Ein Minimum an Statusinformationen wie Verbindungsstatus und Power sollten 
ablesbar sein. Die Spezifierung dieser Statusinformationen erfolgt zu einem 
späteren Zeitpunkt. Diese sollen mittels einer Kombination weniger LEDs 
verständlich dargestellt werden können.<br>
- **Netzwerk**<br><br>
Da die WLAN-Schnittstelle ausschließlich der Wartung und Konfiguration des 
Bedienpanels dient, ist deren dauerhafter Betrieb nicht nötig. Sie soll daher 
über ein physisches Bedienelement aktiviert und deaktiviert werden können. 
Dadurch sollen der Energieverbrauch, die Beanspruchung von Systemressourcen und 
die Beeinträchtigung der Bluetooth-Kommunikation im regulären Betrieb begrenzt 
werden.<br><br>

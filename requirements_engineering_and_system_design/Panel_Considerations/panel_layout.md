# Mechanical Layout
Diese Datei wurde als logische Beschreibung genutzt, um das unten zu sehende
KI generierte Rendering des Panel Layouts erstellen zu lassen. 

--------------------------------------------------------------------------
```
            [ TS ]              [ LED ]      [ TS ] 
            (Layer Schalter)                 (NetzwerkSchalter)  



[ PB 1 ]       [ PB 3 ]                     [ PB 6 ]                [ JS ] 



[ PB 2 ]       [ PB 4 ]       [ PB 5 ]      [ PB 7 ]        [ PB 8 ]      [ PB 9 ]  
```
--------------------------------------------------------------------------

PB = Push Button\
TS = Toggle Switch\ 
JS = Joystick\
LED = Status LED\ 


Der Layer Schalter schaltet zwischen folgenden zwei Belegungsvarianten: 

| Button | Layer 1 (Standard)| Layer 2 (Optionen)|
|--------|--------------|------------------------|
| PB1    | Center Ship  | Activate Next Waypoint |
| PB2    | Pan Left     | Cycle Light Scheme     |
| PB3    | Pan Up       | Toggle ENC Text        |
| PB4    | Pan Down     | Toggle ENC Soundings   |
| PB5    | Pan Right    | Toggle ENC Lights      |
| PB6    | Zoom In      | Unused                 |
| PB7    | Zoom Out     | Unused                 |
| PB8    | Left Click   | Unused                 |
| PB9    | Right Click  | Unused                 |
| JS     | Mouse        | Unused                 |


![](./ControlPanelLayout.png) 






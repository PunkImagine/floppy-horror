# Floppy Horror · Auftrag 1B · Ausbau

**Auftrag 1B · E3 im Bau.** Bis einschließlich Rufanlage spielbar, erste zwei Oberflächen geprüft. 375.296 Bytes, 357.888 ohne Prüfer. Fensterprüfungen stehen aus.

1. Beim nächsten freien Bildschirm E1 am bytegleichen Neubau `Build/20261218-182953-081103` und E2 in `Build/20261218-185420-734006` prüfen. Anwesenheitsabfrage unmittelbar vor dem Start, bei `frei` an `python -B Tests/live.py full` übergeben. Die 26 Vorproben je Stand gelangen.
2. E3 nach `AUSBAU.md`. Als Nächstes Oberflächen und Bewegungsbad, dann Maschinenhaus, Wasser, Rettung und Rückkehr. Kürzesten brauchbaren Weg separat prüfen.
3. Am fertigen Stand vollständige Bildzeitreihe im aktiven Vollbild, alle Inhalte nachweisen, E4 und Schlussbilanz.

Auftrag 1 ist abgeschlossen (Commit `b802985`, Marke `v1-95kb`). Seine Tabellen und Schlussbilanz stehen in `Status\AUFTRAG_1_BILANZ.md`.

## E1 · Spielerbefunde

| Kriterium | Nachweis | Urteil |
|---|---|---|
| Ausgangsstand gesichert | Git-Marke `v1-95kb` zeigt auf `b802985`. Beide Dateien in `Release` mit den zugehörigen Git-Objekten verglichen. | ERFÜLLT |
| Menüs | `-ui` in `Build/20261218-140058-648613` und `-loss` in `140059-463252`. Auswahl, Hilfe, Niederlage angesehen, Klicks gehört. Echte Eingabe noch ausstehend. | ERFÜLLT MIT ANMERKUNG |
| Licht und Verstecke | `-finish` 141721-390024 und `-ambush` 141716-703549. Selbe Position an Spind 3, 7,71 m Abstand. Im Dunkeln geschützt, mit Lampe gesehen und gefasst. Bilder und Geräusche geprüft. | ERFÜLLT |
| Flucht | `-kiting` 141718-666619 nach 3.489 Schritten gefasst, W und Shift durchgehend, keine Wandkontakte. `-finish` mit Spind, Dusche, Schleichen und Pfiff gewinnt in 2:25. Dauerlauf 141734-188564 mit allen sechs Ventilfolgen und 172.439 Schritten je Figur, keine Kollisionen außerhalb der Regeln. | ERFÜLLT |
| Dunkelheit | Neun Bilder in `Status/Bildpaare`. Takt und Positionen von `-test` und `-off` mit dem Original 141841-931124 verglichen. Schilder und Wege bleiben erkennbar. | ERFÜLLT MIT ANMERKUNG |
| Schreckmomente | `-finish` 142503-866401 und `-ghost` 142509-626615. Bei denselben Gehschritten erscheinen Hand, Schlund und Gesicht an verschiedenen Orten in anderer Reihenfolge. Alle drei angesehen und angehört. Dauerlauf 142625-458421 bestanden. `-journey` und `-replay` mit 26 identischen Bildern, Ton und fünf identischen Spielprotokollen. | ERFÜLLT |
| Verstecke | `-interiors` 182536-025066. Alle elf in derselben Runde erreicht, betreten, angesehen und verlassen, drei unterschiedliche Sicht- und Hörsituationen. `-ambush` 182552-396030 bestätigt die Ausnahme bei Sichtkontakt. | ERFÜLLT |
| Bedienprüfung und Vollbild | Fensterloser Gesamttest bestanden. Sichtbare Prüfung ausstehend. | NICHT GEPRÜFT |
| Einzeldatei und Diskette | Neubau aus Git `ac29aac` unter 182953-081103 ergab beide Dateien bytegleich. 182950-982271 mit 7-Zip als FAT12 gelesen, extrahierte EXE gestartet und Dreierprobe geprüft. | ERFÜLLT |

## E2 · Fundbüro

| Kriterium | Nachweis | Urteil |
|---|---|---|
| Platzplan | `AUSBAU.md`, 1.398.472 Bytes geplant, korrigiert nach dem ersten Abschnitt. | ERFÜLLT |
| Erster Abschnitt | `-finish` 185305-747546. 13.814 Schritte, ohne Wandkontakt, Rückkehr über Fach 17 und Dienstgang. Drehkreuz, Rotlicht, Negativ, Fächer, Hand und Ausgang angesehen, Rattern, Stimme und Schreck gehört. Der Vergleich findet alle 98.304 Bildpunkte und die Prüfsumme über 128.640 Tonwerte. | ERFÜLLT |
| Erreichbarkeit | `-test` 185302-370328, 42.577 verbundene Wegpunkte im Fundbüro. Beide Radien im Außenmauertest. Alle Ziele erreichbar. `-ghost`, `-journey`, `-kiting`, `-ambush` und `-ui` bestanden. | ERFÜLLT |
| Einzeldatei und Diskette | `baca422` aus 78 Eingabedateien in 185420-734006 neu gebaut. EXE und IMG bytegleich. Als FAT12 mit 7-Zip nach 185424-082712 extrahiert, EXE bytegleich und spielbar. | ERFÜLLT |
| Bedienung und Vollbild | 26 Vorproben mit simulierten Verzögerungen, teils beide falschen Fächer vor dem richtigen. Die Anzeigetests stehen aus. | NICHT GEPRÜFT |

## E3 · Die letzte Marke

| Kriterium | Nachweis | Urteil |
|---|---|---|
| Rufanlage | 20261219-215853-243152, 22.470 Schritte. Zwei Abzüge, zwei Tonfolgen und drei Hörner. Die Glocke verdeckte zuerst das Schild. Schild nach vorn versetzt, Lampen und verschiedene Fassungen geprüft. `listen.bmp` und `listener.bmp` zeigen den Sucher beim Spind und nach dem Nordruf. Ton ab 239,1 s und ab 342,9 s gehört. `-journey` 215907-547799 mit 23.818 Schritten. | ERFÜLLT |
| Flucht vor dem Sucher | Direkter Weg im Labor nach dem Osthorn gescheitert. Schleichen, Spind und Rückruf erfolgreich. 26 Vorproben mit 0 bis 10 % verzögerten Tastenwechseln. | ERFÜLLT |
| Gesamtspiel, Größe, Dauer, Vollbild | Zwischenstand. | NICHT GEPRÜFT |
| Oberflächen | 220422-756660. In `bath-hatch.bmp` 175.230 sichtbare Emaillepixel und in `chart-room.bmp` 169.404 Pixel Akustikverkleidung. Hörner im Nahbild geprüft. Der Zähler verwendet im HUD-freien Ausschnitt den vordersten Treffer aus der Tiefenprüfung. | ERFÜLLT |

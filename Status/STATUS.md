# Floppy Horror · Auftrag 1B · Ausbau

**Auftrag 1B · E1 gebaut, sichtbare Prüfung offen. E2 begonnen.** Originale gesichert. Stand `ac29aac` mit 107.008 Bytes, davon 92.672 ohne Prüfungen. Ziel sind mindestens 1.384.781 Bytes ohne Prüfschalter und höchstens 1.457.664 Bytes insgesamt.

1. E2 zuerst nur Fundbüro und Dunkelkammer. Plan in `AUSBAU.md`.
2. Sobald frei, E1 am bytegleichen Neubau `Build/20261218-182953-081103` prüfen. Dort Ausgabe der Anwesenheitsabfrage unmittelbar an `python -B Tests/live.py full` übergeben. Alle 26 Vorproben gelangen. Danach Sichtprüfung auch am nächsten Meilenstein.
3. E2 spielen, ansehen, anhören und Größenplan nachmessen, erst danach verbreitern.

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
| Platzplan | `AUSBAU.md`, 1.402.472 Bytes geplant. | ERFÜLLT |
| Erster Abschnitt | In Arbeit. | NICHT GEPRÜFT |

# Floppy Horror · Auftrag 1B · Ausbau

**Auftrag 1B · E3 im Bau.** 1.443.328 Bytes, 1.421.312 ohne Prüfer. Die neuen Aufnahmen sind geprüft. E1 und E2 vollständig mit Windows-Eingaben gespielt.

1. `-interiors` auf alle neun Teile ausdehnen. Erprobte Eingaben für die weiteren Spinde liegen als nächster Arbeitsschritt vor.
2. Die Beiträge zum Bild und den Platzbedarf bei halber Größe belegen, alle neuen Verstecke und Räume nachweisen.
3. Am fertigen Stand vollständige Bildzeitreihe im aktiven Vollbild, alle Inhalte nachweisen, E4 und Schlussbilanz.

Auftrag 1 ist abgeschlossen (Commit `b802985`, Marke `v1-95kb`). Seine Tabellen und Schlussbilanz stehen in `Status\AUFTRAG_1_BILANZ.md`.

## E1 · Spielerbefunde

| Kriterium | Nachweis | Urteil |
|---|---|---|
| Ausgangsstand gesichert | Git-Marke `v1-95kb` zeigt auf `b802985`. Beide Dateien in `Release` mit den zugehörigen Git-Objekten verglichen. | ERFÜLLT |
| Menüs | `-ui` in `Build/20261218-140058-648613` und `-loss` in `140059-463252`. Auswahl, Hilfe, Niederlage angesehen, Klicks gehört. Tastenprüfung unten. | ERFÜLLT |
| Licht und Verstecke | `-finish` 141721-390024 und `-ambush` 141716-703549. Selbe Position an Spind 3, 7,71 m Abstand. Im Dunkeln geschützt, mit Lampe gesehen und gefasst. Bilder und Geräusche geprüft. | ERFÜLLT |
| Flucht | `-kiting` 141718-666619 nach 3.489 Schritten gefasst, W und Shift durchgehend, keine Wandkontakte. `-finish` mit Spind, Dusche, Schleichen und Pfiff gewinnt in 2:25. Dauerlauf 141734-188564 mit allen sechs Ventilfolgen und 172.439 Schritten je Figur, keine Kollisionen außerhalb der Regeln. | ERFÜLLT |
| Dunkelheit | Neun Bilder in `Status/Bildpaare`. Takt und Positionen von `-test` und `-off` mit dem Original 141841-931124 verglichen. Schilder und Wege bleiben erkennbar. | ERFÜLLT MIT ANMERKUNG |
| Schreckmomente | `-finish` 142503-866401 und `-ghost` 142509-626615. Bei denselben Gehschritten erscheinen Hand, Schlund und Gesicht an verschiedenen Orten in anderer Reihenfolge. Alle drei angesehen und angehört. Dauerlauf 142625-458421 bestanden. `-journey` und `-replay` mit 26 identischen Bildern, Ton und fünf identischen Spielprotokollen. | ERFÜLLT |
| Verstecke | `-interiors` 182536-025066. Alle elf in derselben Runde erreicht, betreten, angesehen und verlassen, drei unterschiedliche Sicht- und Hörsituationen. `-ambush` 182552-396030 bestätigt die Ausnahme bei Sichtkontakt. | ERFÜLLT |
| Vollbild | `-pace` am Neubau von `ac29aac` unter `20261219-221220-033019`. 2.560 × 1.440, 495 Bilder in 4,569 s, 108,3 Bilder/s. Median 9,062 ms, P95 13,913 ms, Maximum 17,763 ms. | ERFÜLLT |
| Bedienprüfung | `20261220-074239-192738` ohne Schalter. Titel, alle Richtungen, Hilfe, F11, Mausachsen, Klick und E, Tab, F, Q, Strg, Shift und Pfiff. 8.717 Takte bis zum Sieg, über das Schlussmenü wieder hinein, verloren, R, Esc. 21.229 Bilder, 0 Kontakte und Tonaussetzer. Über 173 s Vollbild mindestens 119 Bilder/s, Median 8,262 ms, P95 9,774 ms, Maximum 11,752 ms. | ERFÜLLT |
| Einzeldatei und Diskette | Neubau aus Git `ac29aac` unter 182953-081103 ergab beide Dateien bytegleich. 182950-982271 mit 7-Zip als FAT12 gelesen, extrahierte EXE gestartet und Dreierprobe geprüft. | ERFÜLLT |

## E2 · Fundbüro

| Kriterium | Nachweis | Urteil |
|---|---|---|
| Platzplan | `AUSBAU.md`, 1.398.472 Bytes zum Zeitpunkt E2, laufend nachgeführt. | ERFÜLLT |
| Erster Abschnitt | `-finish` 185305-747546. 13.814 Schritte, ohne Wandkontakt, Rückkehr über Fach 17 und Dienstgang. Drehkreuz, Rotlicht, Negativ, Fächer, Hand und Ausgang angesehen, Rattern, Stimme und Schreck gehört. Der Vergleich findet alle 98.304 Bildpunkte und die Prüfsumme über 128.640 Tonwerte. | ERFÜLLT |
| Erreichbarkeit | `-test` 185302-370328, 42.577 verbundene Wegpunkte im Fundbüro. Beide Radien im Außenmauertest. Alle Ziele erreichbar. `-ghost`, `-journey`, `-kiting`, `-ambush` und `-ui` bestanden. | ERFÜLLT |
| Einzeldatei und Diskette | `baca422` aus 78 Eingabedateien in 185420-734006 neu gebaut. EXE und IMG bytegleich. Als FAT12 mit 7-Zip nach 185424-082712 extrahiert, EXE bytegleich und spielbar. | ERFÜLLT |
| Vollbild | `-pace` im Neubau `baca422` unter 20261220-073712-524267. 2.560 × 1.440, 495 Bilder in 6,619 s, 74,8 Bilder/s. Median 13,729 ms, P95 15,392 ms, Maximum 16,566 ms. | ERFÜLLT |
| Bedienung | 26 Vorproben. `20261220-213834-271791` mit der EXE aus `baca422` ohne Schalter. Rotlicht, beide falschen Fächer, Klick auf 17, nach 15.205 Takten am Ausgang. Über das Schlussmenü zurück, Niederlage, R und Esc. 34.203 Bilder. Mindestens 119 Bilder in jeder Sekunde über 282 s Vollbild, Median 8,287 ms, P95 9,744 ms, Maximum 11,578 ms. Kein Kontakt, kein verlorener Audiopuffer. | ERFÜLLT |

## E3 · Die letzte Marke

| Kriterium | Nachweis | Urteil |
|---|---|---|
| Rufanlage | 20261219-215853-243152, 22.470 Schritte. Zwei Abzüge, zwei Tonfolgen und drei Hörner. Die Glocke verdeckte zuerst das Schild. Schild nach vorn versetzt, Lampen und verschiedene Fassungen geprüft. `listen.bmp` und `listener.bmp` zeigen den Sucher beim Spind und nach dem Nordruf. Ton ab 239,1 s und ab 342,9 s gehört. `-journey` 215907-547799 mit 23.818 Schritten. | ERFÜLLT |
| Flucht vor dem Sucher | Direkter Weg im Labor nach dem Osthorn gescheitert. Schleichen, Spind und Rückruf erfolgreich. 26 Vorproben mit 0 bis 10 % verzögerten Tastenwechseln. | ERFÜLLT |
| Gesamtspiel, Größe, Dauer, Vollbild | Zwischenstand. | NICHT GEPRÜFT |
| Oberflächen | 220422-756660. In `bath-hatch.bmp` 175.230 sichtbare Emaillepixel und in `chart-room.bmp` 169.404 Pixel Akustikverkleidung. Hörner im Nahbild geprüft. Der Zähler verwendet im HUD-freien Ausschnitt den vordersten Treffer aus der Tiefenprüfung. | ERFÜLLT |
| Bewegungsbad | `-finish` 222024-346360, 27.106 Schritte, `-journey` 222041-393047, 28.454. Kein Wandkontakt. 42.842 Wegpunkte. `ward-close.bmp`, `exposure.bmp` und `mirror.bmp` angesehen, Ton bei 374, 389,7 und 399,5 s gehört. Drei verschiedene Aufnahmen und alle Tonprüfsummen erreicht. 26 Vorproben. Gegenproben ohne Licht, Blick weg, oben und direkt bei B abgewiesen, nach 300 Takten Festhalten im Dunkeln gefasst (222054-505456). | ERFÜLLT |
| Maschinenhaus | `-test` 20261220-072206-869389, `-finish` 072210-825483 und `-journey` 072233-817337. 41.985 Wegpunkte, 33.440 und 34.788 Schritte ohne Wandkontakte. Schaltplan, Sicherung, Kessel, Torgang und Verfolger angesehen, Motor mit Klopfen ab 486,3 s gehört. 26 Vorproben. 072301-758410 prüft 19.591 Flächen, gesperrtes Gitter, zwei Sicherungen, Rückgabe, Niederlage und beide Neustartarten. Beim ersten Versuch ohne Pfiff nach 29.611 Spielschritten gefasst. | ERFÜLLT |
| Schwallbecken | `-test` 074123-896844, `-finish` 074128-662458. 26.709 Wegpunkte und 786.432 Lichtwerte geprüft, 38.248 Schritte bis zum Neustart ohne Wandkontakt. Wasser und Hand am Wellenkamm in `breaker.bmp`, Durchgänge, Lichtwechsel und Warnkarte angesehen, ab 558,1 s und 566,6 s angehört. `-journey` 073619-911142 mit 39.596 Schritten vor der letzten Änderung an der Wasserkante. 074233-037176 prüft 21.349 Flächen, beide blauen Grenzfälle und Ertrinken bei Rot. | ERFÜLLT |
| Bahn 17 | `-test` 075643-514388 mit 38.311 Wegpunkten, `-finish` 075739-483200 mit 44.505 Schritten ohne Wandkontakt, `-journey` 075509-317188 vor der Überarbeitung von Leine und Marke. `curtain.bmp`, `rope.bmp`, `flight.bmp`, `swimmer.bmp` und `bracelet.bmp` angesehen, Windengeräusch und Laute ab 710,8 s, Schreck ab 719,9 s gehört. 26 Vorproben. 075714-336528 mit 22.781 Flächen, Loslassen bei drei Fehlern und zweitem Wurf. | ERFÜLLT |
| Räumungsprotokoll | `-test` 130013-848811 mit 42.058 Wegpunkten. `-finish` 130019-410737 mit 48.406 Schritten ohne Wandkontakt, `-journey` 125832-689124 mit 49.754 vor dem letzten Aufdruck. `ledger.bmp`, `lure.bmp`, `footprint.bmp`, `tray-east.bmp` und Flucht angesehen, Druck, Rollen und Stimmen ab 773,6 s und 777,55 s gehört. 26 Vorproben. 130055-466354 mit 25.508 Flächen und Gegenproben auf der Matte, ohne Pfiff, mit Licht und nach Wiederholung. | ERFÜLLT |
| Kasse und Wahl | `-test` 130921-028482, 44.468 erreichbare Wegpunkte. `-finish` 130926-890611 und `-journey` 131003-047937 in 50.673 und 52.021 Takten, ohne Wandkontakt, alle acht Blätter und acht Klänge geprüft. Beide Schlussbilder, Uhr und Marke angesehen, die drei Schläge und beide Übergänge gehört. 26 Vorproben mit simulierten Eingabeverzögerungen. | ERFÜLLT |
| Letzte Schalter | `-finish` 131911-525748, `-journey` 131948-495654 und `-ghost` 132024-898965. Beide Schaukästen und Haken 17 angesehen, `final-grip.bmp` und Ton bei 830,6 s geprüft. Gleicher Weg, letzte Erscheinung bei (−663, 2505) und (−1469, 2404). 131945-487035 mit 28.885 Flächen, allen 60 Minuten, Fehlversuch 03:15, Korrektur und beiden Ausgängen. | ERFÜLLT |
| Wiederholungen | 131945-487035 gegen 132501-713835, alle 28.885 statischen Flächen bytegleich. `-finish` 131911-525748 gegen 132513-539943, 147 Dateien mit Bildern, Ton und Spielprotokollen bytegleich. `-test` 132402-632275 nach Umstellung der Räume. 41.472 Bytes weniger. | ERFÜLLT |
| Wachbild | 133111-473366 prüft 43.986 Wegpunkte an der Kasse. 133117-436643 und 133152-697188 beide Ausgänge ohne Wandkontakt, neun Abzüge und neun Klangfolgen vollständig. `cut.bmp`, `watch.bmp`, `developed.bmp` und Ton ab 837,36 s geprüft. 133121-909832 belegt Abbruch, Fortsetzung, eine fehlende Raste, Sperre und Freigabe. 26 Vorproben mit Zeitversatz. | ERFÜLLT |
| Mindestens acht Minuten mit Ortskenntnis | `Tests/pacer.py`, 20261220-211744-331625 und 211725-759776. Start mit Enter, B–A–C, Ende beim ersten erfolgreichen Einwurf. Alle 32.282 Takte in zwei unabhängigen Instanzen geprüft, 0 Kontakte und Fehler. 11.981 Sprint- und 18.847 weitere Gehtakte ergeben schon 8:33,8 in Bewegung. 612 Takte im Versteck und 842 übrige. `motion.inc` bytegleich mit `v1-95kb`, Schrittweiten 3,65 / 5,85 / 1,80 cm und Haltezeit 126 unverändert. | ERFÜLLT |
| Platz und Beschilderung | `212421-997687` und `212508-515476`. Alle 64 Schildzeilen, neun Abzüge und 28.911 Raumflächen geprüft. Westpfeil und Therapieschild in `relay.bmp` und `ward.bmp` angesehen, Ton bei 374 s gehört. `-finish` 212428-037239, `-journey` 212506-545270, `-ghost` 212544-144550. Je neun korrekte Bild- und Tonfolgen und 0 Wandkontakte. Zweite Linkfassung ohne Messzähler 1.420.800 Bytes. | ERFÜLLT |
| Gegenversuch mit halbem Platz | `Tests/budget.py` mit Gut- und Gegenproben, Pilot 213106-864449. 213123-247964 enthält 30 erneut kodierte, zurückgelesene Gegenstücke. Abzüge und Oberflächen angesehen, alle neun Tonpaare gehört. Zu 213251-543732 die Vergleichswege 213501-451558, 213539-262804, 213617-356260 und 213655-626854. Bewegungen und sichtbare Flächen bytegleich. Die Änderung am Sicherungskasten trifft 26.159 Bildpunkte im zentralen Ausschnitt. Bei den Wasserbahnen wird das Licht getrennt von der Wand geprüft. | ERFÜLLT |
| Licht, Oberflächen und Ton | 214439-521835 und 083551-007372 prüfen 96 Zwischenstände aller vier Lichtfelder samt Rändern. In den Vergleichen 214525-365738 und 214604-324032 zeigen 7.655 Pixel bei Glas und 5.050 am Mosaik mindestens zwölf Stufen Unterschied in einem Kanal. Tafelrahmen, Gummi, alle Wasserbahnen und neun Klangpaare im Spiel geprüft (083122-482555). Abzug 06 zeigte Uhrzeit und Bahnnummer übereinander. Die Textprüfung verwirft Kollisionen und Beschnitt. Tafel neu gezeichnet und im Spiel geprüft (083557-169428). | ERFÜLLT |

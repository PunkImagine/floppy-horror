# Floppy Horror · Auftrag 1B · Die letzte Marke

**E3 läuft.** Der Renderer verteilt acht feste Streifen auf die jeweils freien Threads. Die neue Auslieferung (`b6f6aeb6…`) ist bytegleich mit dem Vergleichsbau ohne künstliche Verzögerung. 143054-708045 brach am dritten Steg bei einer unbekannten Eingabe ab. Das Spiel schloss regulär. Der Neubau aus `c8b555c` ist bestätigt. Die Wiederholung der automatischen Reihe ab 185238-164057 läuft. Der vorige Dauerlauf bezieht sich auf `276ec46`.

1. Vollbildlauf wiederholen. Nur bei `frei` die positive Zeile der aktuellen Anwesenheitsprüfung an `python -B Tests/live.py full` übergeben. Schutz bei anderer Eingabe oder Fokusverlust beibehalten.
2. `build.bat --all` auswerten. Nach dem neuen Testbau die Eingabevorproben und den Einzelbildvergleich mit der bisherigen Verteilung vervollständigen. Keine parallele Messlast beim Vollbildlauf.
3. `alternate`, `smoke` und `quit` prüfen für Neustarts, zweiten Ausgang und Beenden in allen Menüs. Erst danach E3 und E4 abschließen. Kein weiterer Auftrag.

[Auftrag 1](AUFTRAG_1_BILANZ.md) ist mit `b802985` und der Marke `v1-95kb` abgeschlossen. [Zwischenstände](HISTORY.md), [Ausbauplan](AUSBAU.md), [Größenbilanz mit Bildern und Ton](GROESSE.md) und [offene Befunde](FEHLLISTE.md) liegen hier im Ordner. Zahlenfolgen sind Namen der Rohdatenordner in `Build`. Die Kurzformen für die Schlussprüfung beginnen mit `20261221-`.

## E1 · Spielerbefunde

| Kriterium | Nachweis | Urteil |
|---|---|---|
| Bedienung und Flucht | `ac29aac`, 107.008 Bytes. Alle Menüs und Tasten, beide Mausachsen, Klick, Sieg, Rückkehr, Niederlage, R und Esc in 20261220-074239-192738 ohne Spielschalter. Im aktiven Vollbild 173 Sekunden mit mindestens 119 Bildern/s, P95 9,774 ms. | ERFÜLLT |
| Verfolgung, Lampe und Verstecke | Reiner Sprint und beobachteter Einstieg enden mit Niederlage. Elf Verstecke, Umwege, Schleichweg, Pfiff und erfolgreicher Ausgang im [Prüfprotokoll](HISTORY.md). | ERFÜLLT |
| Dunkelheit und Schreck | [Neun Aufnahmen am gleichen Ort und Takt](Bildpaare/), Hand, Gesicht und Schlund samt Ton und wechselnden Orten. Wirkung auf fremde Spieler offen. | ERFÜLLT MIT ANMERKUNG |

## E2 · Fundbüro

| Kriterium | Nachweis | Urteil |
|---|---|---|
| Plan und erster neuer Abschnitt | Anfängliche Summe 1.398.472 Bytes. Fundbüro mit Dunkelkammer und Schlüsselfach in `baca422`, 210.944 Bytes. Negativ und Ton vor dem weiteren Ausbau geprüft. | ERFÜLLT |
| Bedienung und Vollbild | 20261220-213834-271791. 15.205 Takte bis zum Ausgang, beide falschen Fächer, Klick auf 17 und Neustart. Über 282 Sekunden mindestens 119 Bilder/s, P95 9,744 ms. Aus Rohdaten nachgezählt in 090245-777245. | ERFÜLLT |

## E3 · Ausbau

| Kriterium | Nachweis | Urteil |
|---|---|---|
| 1.384.781 bis 1.457.664 Bytes | 1.444.864 Bytes mit Prüfschaltern, 1.422.336 ohne diese. Schon vor der PE-Struktur 1.411.045 Bytes. Beide Karten gemessen. `Tests/report.py` gleicht den Ausbauplan, die Bildberechnung und alle 30 Datensätze ab. 184938-184359 bestätigt die 38 Belege bytegenau. | ERFÜLLT |
| Kein Füllmaterial | Neun Abzüge, neun Tonfolgen, acht Oberflächen und vier Lichtfelder in einem Durchgang erreicht. [Vergleich bei halber Größe](GROESSE.md) mit 29 Bildern und neun Tonpaaren. Gemeinsame Geometrie statt wiederholter Anweisungen spart 41.472 Bytes. | ERFÜLLT |
| Mindestens acht Minuten mit Ortskenntnis | 140413-909711, B–A–C. 32.282 echte Simulationstakte, 8:58,033 bis zum ersten Einwurf. Ohne Tode, Fehler, Wandkontakt oder Menüs. 8:33,8 allein in Bewegung. In `motion.inc` gegenüber v1 nur die Messzähler geändert. 3,65 / 5,85 / 1,80 cm und 126 Takte am Ventil unverändert. | ERFÜLLT |
| Ein Ort und eine Geschichte | Das Protokoll behauptet um 03:15, alle seien draußen. Der Hilferuf von Bahn 17 kommt um 03:17. Dunkelkammer, Rufanlage, Lichttherapie, Stromverteilung, Wasser, Leine, Abdruck, Uhr und Wachbild klären den Widerspruch. Beide Entscheidungen gespielt, angesehen und angehört. | ERFÜLLT |
| Erste Partie | 185627-131191. Derselbe Weg im Testbau mit kurzen Blicken 14:15,5, bei freiwillig zwei Sekunden je Plan und vier Sekunden je Fund 15:03,2, mit zwei falschen Fächern 15:27,3. Über alle Verstecke 17:52. Die Zeiten einer Person ohne Vorwissen sind nicht gemessen. | ERFÜLLT MIT ANMERKUNG |
| Start, Spielen und sichtbares Vollbild | 143054-708045, bedienbar nach 925,58 ms und erstes Spielbild nach 15,638 ms. Bis zum Abbruch in 631 vollen Sekunden mindestens 119 Bilder/s, auch gleitend. Median/P95/Maximum 8,285/9,696/11,993 ms. Nur die ersten sechs Bereiche erreicht. | NICHT GEPRÜFT |

## E4 · Abschlussprüfungen

| Kriterium | Nachweis | Urteil |
|---|---|---|
| Zeitbasis und Schaltfolge | 133851-075010 zeigte beim Wechsel nach 1.000 Sekunden nur 1.556 statt 16.667 µs. Mit gesichertem Register fünfmal 16.667 µs in 133912-274300. 133932-230433 prüft auch Pumpe vor Motor, leisen und lauten Spindausstieg und das Gitter nach einem Abschnittsneustart. 133944-754466 mit 151 bytegleichen Dateien. | ERFÜLLT |
| Dauerlauf | `build.bat --all` ab 134536-206091. `-marathon` 135602-568888, 594.639 Takte, 2:45:10,65 simuliert. Sechs Ventilfolgen, zehn Siege abwechselnd an beiden Ausgängen, zehn Niederlagen, 20 Neustarts. 24.000 absichtliche Wandkontakte, keine Durchdringung, Blockade, Such- oder Tonfehler. 475.711.200 Stereopaare, kein Übersteuern. | ERFÜLLT |
| Jeder Bereich und Inhalt | `-interiors` 134618-384909 mit 23 Ein- und Ausstiegen an allen 20 Verstecken ohne Wandkontakt. `-test` prüft beide Radien, neun verbundene Wegenetze und 96 Zwischenstände des Wasserlichts. 140409-439880 prüft 28.955 Raumflächen, 64 Schilder und Gegenproben zu den Aufgaben. | ERFÜLLT |
| Wiederholbarkeit | 134803-347687 und 134836-531259. Alle 52.416 Bilder des zweiten Laufs gezeichnet. 146 Bilder, Ton und zehn Datendateien bytegleich. Auf allen 19 Wegen 1.181 Dateien genauso wie vor der Zeitkorrektur. Ausgenommen sind Laufzeiten und Geschwindigkeitsmessungen. Die Zeitmessungen aus `Tests/cputime.py` sind im [Verlauf](HISTORY.md) getrennt von der Vollbildabnahme dokumentiert. | ERFÜLLT |
| E1 erneut | 185157-600655 prüft die Menüs, einschließlich Sicht- und Hörprobe. 134657-582511 nach 3.489 Lauftakten gefasst. 134655-096075 nach beobachtetem Einstieg gefasst. 134700-821228 und 134732-261232 zeigen bei gleicher Bewegung veränderte Schrecke. Neue Bildpaare gegen 184631-844301 bytegleich mit den hinterlegten PNG. Spindversuche auch in Rufanlage, Maschinenhaus und Archiv jeweils mit und ohne Lampe. | ERFÜLLT |
| Vollständiger Durchgang mit Windows-Eingaben | Auslieferung offen. 26 Vorproben des zweiten Wegs inklusive R und Enter aus dem Bewegungsbad erfolgreich. Auswerter mit den 191 Eingabepaketen der realen E2-Partie geprüft (184600-464990). Bei einem Wechsel des Zeitstempels vor dem Senden wird der noch nicht versandte Tastenblock neu markiert. Unbekannte Zeiten brechen den Lauf ab. | NICHT GEPRÜFT |
| Diskette, Quellen und Anleitung | 184452-094919 aus 122 Git-Dateien von `c8b555c` ohne Cache neu gebaut. EXE und IMG bytegleich. 184635-635676 mit 7-Zip als FAT12 erkannt, genau eine Datei extrahiert und gestartet, Bilder angesehen und Ton gehört. Beide v1-Dateien stimmen mit der Marke überein. [Anleitung](../README.md) und Größenbilanz aktualisiert. | ERFÜLLT |

# Floppy Horror · Auftrag 1B · Die letzte Marke

> **Kein Auftrag offen (22.12.2026).** Auftrag 4 (Linux-Fassung) ist abgeschlossen, Bilanz in [LINUX.md](LINUX.md). Darunter die abgeschlossene Bilanz von Auftrag 1B.

**Auftrag 1B abgeschlossen.** [FloppyHorror.exe](../Release/FloppyHorror.exe) belegt 1.444.864 Bytes und damit 99,12 % des nutzbaren Platzes. [Das FAT12-Abbild](../Release/FloppyHorror.img) enthält genau diese Datei. Die Fassung aus Auftrag 1 liegt daneben unter dem Zusatz `-v1`.

Neun Bereiche, zwei Ausgänge und 20 Verstecke. Der schnelle fehlerfreie Prüfweg dauert 8:58 Minuten. Der vollständige Durchgang mit Windows-Eingaben erreichte in jeder vollen und jeder gleitenden Sekunde mindestens 119 Bilder. [Sekundenwerte](Belege/seconds.csv) ab dem ersten Spielbild.

Keine offenen technischen Schritte. Die Wirkung des Horrors und die Spieldauer einer Person ohne Vorwissen bleiben Einschätzungen. Es wurde kein weiterer Auftrag begonnen.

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
| Mindestens acht Minuten mit Ortskenntnis | 190817-117896, B–A–C. 32.282 echte Simulationstakte, 8:58,033 bis zum ersten Einwurf. Ohne Tode, Fehler, Wandkontakt oder Menüs. 8:33,8 allein in Bewegung. In `motion.inc` gegenüber v1 nur die Messzähler geändert. 3,65 / 5,85 / 1,80 cm und 126 Takte am Ventil unverändert. | ERFÜLLT |
| Ein Ort und eine Geschichte | Das Protokoll behauptet um 03:15, alle seien draußen. Der Hilferuf von Bahn 17 kommt um 03:17. Dunkelkammer, Rufanlage, Lichttherapie, Stromverteilung, Wasser, Leine, Abdruck, Uhr und Wachbild klären den Widerspruch. Beide Entscheidungen gespielt, angesehen und angehört. | ERFÜLLT |
| Erste Partie | 190828-433646. Derselbe Weg im Testbau mit kurzen Blicken 14:15,5, bei freiwillig zwei Sekunden je Plan und vier Sekunden je Fund 15:03,2, mit zwei falschen Fächern 15:27,3. Über alle Verstecke 17:52. Die Zeiten einer Person ohne Vorwissen sind nicht gemessen. | ERFÜLLT MIT ANMERKUNG |
| Start, Spielen und sichtbares Vollbild | 192625-499204, vom Prozessstart bis zur bedienbaren Auswahl 926,051 ms, nach Spielen bis zum ersten Bild 6,828 ms. 2.560 × 1.440, 109.192 Bildausgaben ab Spielbeginn, 909 volle Sekunden. In jeder mindestens 119 Bilder, auch gleitend. Median **8,292 ms**, P95 **9,672 ms**, Maximum **11,757 ms** im Fundbüro. [Messreihe](Belege/seconds.csv) aus 194145-566333. | ERFÜLLT |

## E4 · Abschlussprüfungen

| Kriterium | Nachweis | Urteil |
|---|---|---|
| Zeitbasis und Schaltfolge | 133851-075010 zeigte beim Wechsel nach 1.000 Sekunden nur 1.556 statt 16.667 µs. Mit gesichertem Register fünfmal 16.667 µs in 133912-274300. 133932-230433 prüft auch Pumpe vor Motor, leisen und lauten Spindausstieg und das Gitter nach einem Abschnittsneustart. 133944-754466 mit 151 bytegleichen Dateien. | ERFÜLLT |
| Dauerlauf | `build.bat --all` ab 185238-164057. `-marathon` 190229-504046, 594.639 Takte, 2:45:10,65 simuliert. Sechs Ventilfolgen, zehn Siege abwechselnd an beiden Ausgängen, zehn Niederlagen, 20 Neustarts. 24.000 absichtliche Wandkontakte, keine Durchdringung, Blockade, Such- oder Tonfehler. 475.711.200 Stereopaare, kein Übersteuern. | ERFÜLLT |
| Jeder Bereich und Inhalt | `-interiors` 185350-368797 mit 23 Ein- und Ausstiegen an allen 20 Verstecken ohne Wandkontakt. `-test` prüft beide Radien, neun verbundene Wegenetze und 96 Zwischenstände des Wasserlichts. 190812-544634 prüft 28.955 Raumflächen, 64 Schilder und Gegenproben zu den Aufgaben. | ERFÜLLT |
| Wiederholbarkeit | 185607-775178 und 185642-310018. 52.416 Bilder des zweiten Laufs gezeichnet. In zwei Vergleichsbauten alle 52.416 Einzelbilder gleich, einschließlich aller 146 gespeicherten Ansichten. 153,9 Bilder/s auf der Speicherfläche, Minimum 127, P95 8,653 ms. Auf allen 19 Wegen 1.181 geprüfte Dateien bytegleich mit der festen Arbeitsverteilung. Ausgenommen sind Laufzeit- und Geschwindigkeitsmessungen. Die Zeitmessungen aus `Tests/cputime.py` sind im [Verlauf](HISTORY.md) getrennt von der Vollbildabnahme dokumentiert. | ERFÜLLT |
| E1 erneut | 185157-600655 prüft die Menüs, einschließlich Sicht- und Hörprobe. 185457-988993 nach 3.489 Lauftakten gefasst. 185455-523785 nach beobachtetem Einstieg gefasst. 185501-173890 und 185534-213512 zeigen bei gleicher Bewegung unterschiedliche Schreckmomente. Neue Bildpaare gegen 184631-844301 bytegleich mit den hinterlegten PNG-Dateien. Spindversuche auch in Rufanlage, Maschinenhaus und Archiv jeweils mit und ohne Lampe. | ERFÜLLT |
| Vollständiger Durchgang mit Windows-Eingaben | 192625-499204, 555 Eingabepakete. Steuerung, F11, Maus und Tastatur, alle neun Pläne und Abzüge, fünf Verstecke, Rettung, Stechuhr und Wachbild. „Sie geht“ bei Takt 52.877. Noch einmal, Niederlage, R und Esc, Rückgabe 0. Kein Wandkontakt, kein Pufferverlust. Beenden mit Enter aus dem Titel (192541-510263) und nach Niederlage (192548-752880). | ERFÜLLT |
| Anderer Ausgang und Neustarts | 194153-320213, 723 Eingabepakete. Im Bewegungsbad setzt R alles zurück, Enter wiederholt den Abschnitt bei offenen Ventilen. 03:15 abgewiesen, 03:17 angenommen. „Ich gehe“, Beenden mit Enter. [1.249 volle Sekunden](Belege/alternate.csv), jeweils mindestens 119 Bilder, auch gleitend. Median/P95/Maximum 8,281/9,670/15,059 ms. Am Zeitwechsel 240 Takte in 3,99838 Sekunden. | ERFÜLLT |
| Diskette, Quellen und Anleitung | 184452-094919 aus 122 Git-Dateien von `c8b555c` ohne Cache neu gebaut. EXE und IMG bytegleich. 184635-635676 mit 7-Zip als FAT12 erkannt, genau eine Datei extrahiert und gestartet, Bilder angesehen und Ton gehört. Beide v1-Dateien stimmen mit der Marke überein. [Anleitung](../README.md) und Größenbilanz aktualisiert. | ERFÜLLT |

## Schlussbilanz

Nach dem Öffnen der drei Ventile zählt das Drehkreuz noch einen Badegast. Erst auf Bahn 17 wird klar, wen es zählt. Man muss die Leine befestigen, den Ring werfen und selbst rückwärts ziehen. Für diese Rettung und die spätere Entscheidung hat sich der zusätzliche Platz am meisten gelohnt. Die Pfeife, die in der Halle den Verfolger auf Abstand hält, beantwortet später die Rufanlage und lockt die Wache zur Presse.

Von den 1.444.864 Bytes der Auslieferung bleiben 1.422.336 ohne Prüfer. Die neun Klangfolgen beanspruchen 670.236 Bytes. Das ist der größte Posten. Am deutlichsten hört man den Gewinn an Spritzwasser, Kontakten und Papier. Die Stimmen bleiben als synthetisch erkennbar. Bei Wiederholungen kennt man die drei Schreckmotive, auch wenn sie anders verteilt sind. Wie lange jemand ohne Vorwissen braucht und wie viel Angst dabei entsteht, ist offen.

Heute würde ich beim ersten Raum schon die echten Eingaben, die Zeit jedes sichtbaren Bildes und die zweite Linkfassung ohne Prüfer mitbauen. Damit wären die Menülücke, die Wartezeit beim Zeichnen der Bildstreifen und der Platzbedarf früher aufgefallen. Jeden neuen Klang würde ich sofort im fertigen Raum mit einer halb so großen Fassung vergleichen. Das hätte vor allem beim Fernruf Arbeit gespart.

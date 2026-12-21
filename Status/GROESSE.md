# Dateigröße

Obergrenze 1.457.664 Bytes. Alle Werte sind Bytes auf dem Datenträger.

| Stand | Bild | Welt | Ton | Gegner | Rest | Gesamt | Frei |
|---|---:|---:|---:|---:|---:|---:|---:|
| M1 | 9.102 | 40.056 | 102 | 0 | 12.180 | 61.440 | 1.396.224 |
| M2 | 9.102 | 40.056 | 4.021 | 0 | 12.357 | 65.536 | 1.392.128 |
| M3 | 9.348 | 46.727 | 6.222 | 4.749 | 23.066 | 90.112 | 1.367.552 |
| M4 | 9.348 | 47.272 | 6.221 | 5.275 | 27.628 | **95.744** | **1.361.920** |

`Tests/measure.py` liest aus der Linkerkarte die Differenzen der Code- und Datenmarken in `Source/game.asm`. Im Rest stecken unter anderem Fenster, Prüfschalter, gemeinsame Routinen, Header, Importe, Relokationen und Ausrichtung. Nicht initialisierte Arbeitspuffer kosten Arbeitsspeicher, keine Nutzdaten auf der Diskette.

## M4 im Detail

| Bereich | Code | Initialisierte Daten | Summe |
|---|---:|---:|---:|
| Bild mit Rasterung, Oberflächen, Spiegelung und Schrift | 8.567 | 781 | 9.348 |
| Welt mit Grundriss, Einrichtung, Ventilen, Licht und Bewegung | 47.061 | 211 | 47.272 |
| Ton mit Synthese, Raumklang und Musik | 6.017 | 204 | 6.221 |
| Gegner mit Wegsuche, Verhalten und Körper | 4.951 | 324 | 5.275 |
| Spielablauf, Anzeigen, Fenster, Audiogerät und Prüfschalter | 10.380 | 7.607 | 17.987 |

Die fünf markierten Bereiche ergeben 86.103 Bytes. Dazu kommen 434 Bytes vor der ersten Marke und 9.207 Bytes für PE-Struktur, Windows-Aufrufe, Relokationen und Ausrichtung. Die letzten beiden Posten bilden mit 17.987 Bytes aus der letzten Tabellenzeile den Rest von 27.628 Bytes.

Das Abbild hat 2.880 Sektoren zu 512 Bytes. Für Bootsektor, beide FAT-Kopien und Hauptverzeichnis gehen 33 Sektoren ab. Die EXE belegt genau 187 der 2.847 Datensektoren, also 6,57 % des nutzbaren Platzes. 2.660 Sektoren bleiben frei. Das böte Platz für weitere Gebäudeflügel mit eigenen Geräuschen und Verfolgungswegen. Zum Vergleich passen rechnerisch noch 14 vollständige Programme dieser Größe in die freien Datensektoren.

## Auftrag 1B · E1

`build.bat` baut zusätzlich die eigenständige Messfassung `Build/content.exe` mit `GAME_ONLY`. Sie enthält weder Prüfdaten noch Schaltererkennung, Dateiausgabe, Bildprotokoll oder versteckte Ausgabefläche. `Tests/measure.py` kontrolliert auch die beiden Link-Karten und Importlisten.

| Stand | Spiel ohne Prüfungen | Prüfungen inkl. PE-Differenz | EXE | Frei auf FAT12 |
|---|---:|---:|---:|---:|
| E1 | 92.672 | 14.336 | 107.008 | 1.350.656 |

Die Messfassung besteht aus 9.671 Bytes Bild, 47.277 Welt, 7.389 Ton, 8.614 Gegner und Verstecke, 10.782 Spielablauf und Fenster, 87 Einstieg und 8.852 Bytes vor der ersten Marke und PE-Struktur. Der zusammenhängende Prüfbereich der Release-Datei belegt 12.103 Bytes. Die restliche Differenz entsteht unter anderem durch bedingte Zweige, Windows-Aufrufe und die Sektorausrichtung.

## Auftrag 1B · E2

| Stand | Spiel ohne Prüfungen | Prüfungen inkl. PE-Differenz | EXE | Frei auf FAT12 |
|---|---:|---:|---:|---:|
| E2 | 195.072 | 15.872 | 210.944 | 1.246.720 |

Die zweite Linkkarte enthält 25.598 Bytes für den Abzug (`negative.bmp`) und 64.324 für das Rattern mit der Stimme (`sound.wav`, ab 146,23 s in 185305-747546), 10.085 Bild, 56.160 Welt, 7.823 Ton, 8.624 Gegner, 1.703 Schleusen und Aufgaben, 11.863 Spielablauf und Fenster, 82 Einstieg und 8.810 übrige Bytes. Der zusammenhängende Prüfbereich der Auslieferung umfasst 12.997 Bytes.

## Auftrag 1B · Die letzte Marke

E3 und E4 verwenden dieselbe Auslieferung aus `c8b555c`. Bei der Abnahme wurden nur noch die Prüfprogramme außerhalb des Spiels und die Nachweise ergänzt. Die SHA-256-Prüfsummen beginnen mit `b6f6aeb615934ca8` für die EXE und `9733c41c9d15a9fd` für das Diskettenabbild.

| Fassung | Bytes | Anteil an 1.457.664 | Freie Sektoren |
|---|---:|---:|---:|
| Spiel ohne Prüfungen, `GAME_ONLY` | 1.422.336 | 97,58 % | 69 |
| Auslieferung mit Prüfungen | **1.444.864** | **99,12 %** | **25** |

Die 1.384.781 Bytes Mindestgröße sind bereits mit den 1.411.045 Bytes zwischen den Marken des reinen Spiels erreicht. Dazu kommen 11.291 Bytes für die Windows-Datei. Die Prüffunktionen mit allen Folgekosten belegen 22.528 Bytes. Auf dem Datenträger bleiben 12.800 Bytes frei. Beide EXE-Dateien werden aus derselben Quelle gelinkt. Die zweite Linkkarte verhindert, dass Messanweisungen im Spiel als Inhalt mitgezählt werden.

### Linkerkarten

`Tests/measure.py` liest in `Build/content.map` und `Build/game.map` jeweils die Differenzen der benachbarten Code- und Datenmarken. Die mittleren Spalten zeigen das Spiel ohne Prüfer. Die Spalte rechts enthält ausschließlich die Mehrkosten der Prüfer. Die Summe enthält jeden Bereich einmal.

| Marke | x86 | Daten | Spiel | Mehrkosten |
|---|---:|---:|---:|---:|
| Framework | 7 | 14 | 21 | 80 |
| Shared | 75 | 146 | 221 | 0 |
| Target | 0 | 52 | 52 | 0 |
| Rules | 0 | 40 | 40 | 0 |
| Prints | 0 | 217.424 | 217.424 | 0 |
| Tracks | 0 | 670.236 | 670.236 | 0 |
| Skins | 0 | 208.621 | 208.621 | 0 |
| Fields | 0 | 202.515 | 202.515 | 0 |
| Artwork | 5.531 | 1.554 | 7.085 | 0 |
| Image | 4.784 | 110 | 4.894 | 0 |
| Geometry | 1.573 | 44 | 1.617 | 0 |
| Light | 1.054 | 76 | 1.130 | 0 |
| World | 44.416 | 902 | 45.318 | 0 |
| Movement | 915 | 48 | 963 | 18 |
| Sound | 8.298 | 218 | 8.516 | 62 |
| Enemy | 4.321 | 492 | 4.813 | 45 |
| Actors | 6.228 | 52 | 6.280 | 9 |
| Journey | 11.396 | 248 | 11.644 | 180 |
| Play | 1.682 | 0 | 1.682 | 87 |
| Overlay | 9.441 | 5.903 | 15.344 | 0 |
| Host | 2.504 | 43 | 2.547 | 600 |
| Diagnostics | 0 | 0 | 0 | 19.501 |
| Entry | 82 | 0 | 82 | 21 |
| **Markierte Bereiche** | **102.307** | **1.308.738** | **1.411.045** | **20.603** |
| Rest der PE-Datei | | | 11.291 | 1.925 |
| **Gesamtsumme** | | | **1.422.336** | **22.528** |

**Bildberechnung auf der CPU.** Der reine Kern umfasst 208.591 Bytes. `Target` legt Bildformat und Projektion fest, `Image` projiziert, rastert und schattiert einschließlich Spiegelung, Tiefentest und Bildfiltern. `Light` berechnet die Raumbeleuchtung beim Start. `Fields` sind 202.515 Bytes ausschließlich für das vorab berechnete Wasserlicht. Die 96 Zwischenstände, Nebel-, Tiefen- und Lichttabellen, die Raumlichtkarten und die Bildpuffer liegen nur im Arbeitsspeicher. `Artwork` ergänzt 7.085 Bytes für das Zeichnen von Schrift, Schildern und Materialien, einschließlich Schildertexten und der Leser für die Bildformate. Mit dieser Gruppe sind es 215.676 Bytes. Die 1.617 Bytes `Geometry` dienen zugleich Schatten, Körpern und der Kollision. Die in `AUSBAU.md` zusammengefassten 14.778 Bytes ergeben sich mit `Geometry` und ohne die dort separat aufgeführten Lichtfelder. Abzüge und Oberflächen sind die eigentlichen Bildinhalte. Welt, Akteure und Anzeigen sind getrennt gezählt.

**Betriebssystem und Prüfungen.** Der Rest im reinen Spiel setzt sich aus 1.024 Bytes Kopf, 2.048 Bytes `.rdata` mit Importen, 7.168 Bytes `.reloc`, 605 Bytes außerhalb der Codemarken in `.text` und 446 Bytes hinter der letzten Datenmarke zusammen. Für die Auslieferung sind es in derselben Reihenfolge 1.024, 2.560, 8.704, 530 und 398 Bytes. Der Linker erzeugt die Sprungziele, Adresskorrekturen und die Ausrichtung. Ohne diese Einträge könnte Windows die Datei nicht so laden und verschieben. `Diagnostics` enthält 4.613 Bytes Code und 14.888 Bytes Daten, darunter die wiederverwendeten Eingabefolgen, Bildnamen und die Ausgabeprotokolle. Dazu kommen 1.102 Bytes verteilte Schalter, Aufrufe und Zähler und die PE-Differenz. Der Versuch ohne diese Teile liefert den vollständigen Spielumfang, aber keine Prüfaufnahmen.

### Was größere Codebereiche leisten

| Bereich | Stelle und Bild | Was bei Kürzung wegfiele |
|---|---|---|
| World, 45.318 | [Ventil A](Belege/valve-a.png), [Kesselgang](Belege/boiler.png) | Neun begehbare Bereiche mit unterschiedlichen Sperren, Leitungen, Geräten und Sichtachsen. Aus Grundkörpern entstehen 28.955 statische Flächen und 331 feste Hindernisse. Spinde, Flansche, Schubladen und Streben teilen sich Schleifen. Eine erste Umstellung von Wiederholungen auf gemeinsame Routinen sparte 41.472 Bytes bei gleicher Geometrie. |
| Journey, 11.644 | [Ringwurf](Belege/flight.png), [Wachbild](Belege/cut.png) | Eigene Regeln für Lichtweg im Spiegel, Motor und Pumpe, Wellen, Leinenzug, Abdruck, Uhr und vier verschiebbare Streifen. Dieselben Prüfungen entscheiden sichtbar über Erfolg, Fehlschlag und erneuten Versuch. |
| Overlay, 15.344 | [Titel](Belege/title.png), [Lageplan](Belege/ward-map.png), [Schlussmenü](Belege/won.png) | Bedienung, erklärende Texte, situationsabhängige Hilfe bei Gefahr und Plan mit aktueller Position. Ein gemeinsamer Zeichensatz und gemeinsame Zeichenroutinen bedienen die Menüs und alle neun Bereiche. |
| Bildaufbau und Licht | [Patientin](Belege/ward-close.png), [Spiegel](Belege/silver.png), [Wasser](Belege/ripples.png) | Freie Threads übernehmen die acht Streifen mit demselben Rastercode. Raumlicht und Wasser verwenden denselben Interpolationskern. Ein zweiter Blick in den Spiegel und die bewegten Lichtkanten geben Hinweise für die nächste Handlung. |

### Vergleich mit halbem Platz

Die Bilder und Klänge belegen zusammen 1.298.796 Bytes. Die eigenen Helfer erzeugen nur Daten. Die Bilddaten verwenden Farbpaletten mit tatsächlich verwendeten Farben, Kantenvorhersage und einen eigenen Huffman-Code. Die neun Tonstücke umfassen 55,85 Sekunden, aus synthetischen Quellen bei 96 kHz erzeugt und mit vier Bit pro Differenz bei 24 kHz gespeichert. Weitere Geräusche, Musik, Ortung und Raumantwort laufen im Spiel. Die acht Oberflächen entstehen unter anderem durch Abtrag, Materialschichten und Selbstverschattung. Für die Lichtfelder werden 48 Phasenbilder mit je 768 × 768 Abtastpunkten und vier Lichtpositionen berechnet. Übliche Materialien, Buchstaben, Schriftzüge, Zeiger und Licht auf den festen Wänden berechnet die EXE selbst.

`Tests/budget.py --render` prüft alle 30 Datensätze mit höchstens halbem Speicher. Für die Bilder konkurrieren kleinere Auflösung und weniger Farben. Der Prüfer liest die Kandidaten wieder ein, vergleicht auch die Rekonstruktion mit und ohne lineare Interpolation und nimmt den geringsten quadratischen Fehler der getesteten Varianten. Die Vergleichs-EXE erhält das rekonstruierte Bild im gewohnten Raster. Die Spalte **Test** gibt die Bytes des kleineren Datensatzes vor diesem Schritt an. Die vier Läufe haben identische Eingaben, Bewegungen und sichtbare Flächen. Pro ausgewertetem Bildausschnitt ändert sich nur das angegebene Motiv.

In den PNG-Dateien steht oben das Spielbild. Unten sind dieselben 480 × 224 Bildpunkte links aus der Auslieferung und rechts aus der kleineren Fassung zu sehen. **Δ** zählt Bildpunkte mit mindestens zwölf Stufen Abweichung in einem Farbkanal über das ganze Bild der Abzüge bzw. die 335 mittleren Zeilen bei Oberflächen und Licht. Die Auflösungen und Farbzahlen beziehen sich auf die Gegenprobe.

#### Abzüge · 384 × 256

| Stelle und Bild | Bytes | Test | Raster · Farben | Δ | Verlust im Test |
|---|---:|---:|---|---:|---|
| [Dunkelkammer](Belege/negative.png) | 25.599 | 12.601 | 255 × 170 · 32 | 142.504 | Die feinen Fensterstege, Fingerspitzen und Buchstaben der Nachtkontrolle laufen zusammen. |
| [Rufanlage](Belege/switchboard.png) | 24.726 | 12.363 | 260 × 173 · 31 | 108.108 | Die Schraffur des Trichters und die kleinen Wörter unter West, Ost und Nord verschwimmen. |
| [Bewegungsbad](Belege/exposure.png) | 23.723 | 11.643 | 257 × 171 · 27 | 107.272 | Die Rippen und die Umrandung der Marke verlieren ihre getrennten Konturen. Der Spiegelhinweis wird weicher. |
| [Maschinenhaus](Belege/circuit.png) | 23.290 | 11.631 | 261 × 174 · 30 | 157.808 | Die schmalen Kontakte und die roten Windungen des Motors sind schlechter zu zählen. |
| [Schwallbecken](Belege/tide.png) | 24.568 | 12.229 | 262 × 175 · 30 | 109.092 | Die parallelen Wellenlinien und die Anweisung für den nächsten Steg verlieren an Trennschärfe. |
| [Bahn 17](Belege/tow.png) | 24.465 | 11.825 | 253 × 169 · 29 | 115.464 | Seilwindungen und Lücken im Verband verschmelzen. Die vier kurzen Anweisungen fransen aus. |
| [Räumungsakte](Belege/ledger.png) | 24.710 | 12.171 | 263 × 175 · 29 | 159.704 | Die Rillen des Abdrucks bilden falsche Muster, die kleinen Ziffern beider Uhrzeiten werden weich. |
| [Letzte Ausgabe](Belege/punch.png) | 24.062 | 11.952 | 253 × 169 · 30 | 166.956 | Die Schraffur über der jeweils zurückgelassenen Person und die Durchlochung der Marke verlieren Kanten. |
| [Wachbild](Belege/watch.png) | 22.281 | 11.013 | 259 × 173 · 31 | 114.816 | Die kleinen Zähne gehen ineinander über. Risse und Passlinien der vier Streifen sind undeutlicher. |

#### Oberflächen · 256 × 256

| Stelle und Bild | Bytes | Test | Raster · Farben | Δ | Verlust im Test |
|---|---:|---:|---|---:|---|
| [Tür unter dem Sprungturm](Belege/vitreous.png) | 24.280 | 12.028 | 197 × 197 · 27 | 34.556 | Kleine blanke Stellen an der rostigen Mittelnaht verschwinden im grünen Lack. |
| [Raum mit dem Schaltbild](Belege/baffle.png) | 30.512 | 14.870 | 256 × 256 · 5 | 4.802 | Das Lochblech verliert die Abstufungen an den Innenkanten der Waben. |
| [Wand am Patientenblatt](Belege/mosaic.png) | 23.930 | 11.946 | 185 × 185 · 30 | 5.050 | Dunkle Fugen, abgeplatzte Ecken und der dünne helle Rand einzelner Steine fließen ineinander. |
| [Spiegel der Lichttherapie](Belege/silver.png) | 27.154 | 12.410 | 256 × 256 · 3 | 64.370 | Aus abgestuftem Belag wird eine flächige Kruste, die den Blick auf die Spiegelung verändert. |
| [Rote Sicherung](Belege/ferric.png) | 24.433 | 12.113 | 179 × 179 · 28 | 26.159 | Die körnigen Rostblasen um den Schalter werden zu breiten weichen Flecken. |
| [Zugbahn am Rettungsring](Belege/matting.png) | 22.275 | 11.041 | 183 × 183 · 30 | 6.578 | Die hellen Kanten der geriffelten Fußtritte verlieren sich in der schrägen Ansicht. |
| [Überlauf am ersten Steg](Belege/sinter.png) | 25.056 | 12.266 | 256 × 256 · 4 | 68.011 | Die dünnen, verschiedenfarbigen Kalkfahnen werden zu breiten Bändern. |
| [Vorhang im Verbandraum](Belege/dressing.png) | 30.981 | 13.974 | 256 × 256 · 4 | 19.026 | Die Richtung von Fäden und eingezogenen Flecken ist schlechter zu unterscheiden. |

#### Wasserlicht · je zwölf Phasen mit 128 × 128 Punkten

| Stelle und Bild | Bytes | Test | Raster · Farben | Δ | Verlust im Test |
|---|---:|---:|---|---:|---|
| [Erster Wellenkamm](Belege/ripples.png) | 55.491 | 27.384 | 82 × 82 · 31 | 35.096 | Helle Lichtlinien trennen sich später und wirken breiter. Das Wasserlicht unter dem Arm verliert feine Verästelungen. |
| [Wand hinter Steg eins](Belege/louvres.png) | 52.035 | 25.984 | 83 × 83 · 32 | 19.294 | Die Lichtkante im Schlagschatten des Steges verliert ihre feinen, hellen Unterbrechungen. |
| [Wand hinter Steg zwei](Belege/glass.png) | 50.347 | 24.824 | 80 × 80 · 32 | 7.655 | Der grüne Lichtreflex des gebrochenen Drahtglases geht an den dünnen Splittern in den Hintergrund über. |
| [Wand hinter Steg drei](Belege/undertow.png) | 44.642 | 22.201 | 80 × 80 · 32 | 22.179 | Die hellen Gabelungen am Rand des wandernden Handschattens verlaufen. |

#### Klangfolgen

Jedes WAV spielt zuerst 2,2 Sekunden aus der normalen Stereomischung, nach 0,25 Sekunden Stille dieselbe Stelle aus dem zweiten Spiel. Die Lautstärke bleibt gleich. Die Gegenprobe hat dieselbe Dauer, Tiefpass vor der Reduktion auf 12 kHz und ebenfalls vier Bit pro Differenz. Die Signal-Rausch-Abstände in dB beziehen sich auf das ganze Tonstück vor der Raummischung und die originale 24-kHz-Quelle. Für den kleineren Datensatz wird dabei ideal bandbegrenzt interpoliert. Die hörbaren Unterschiede sind bei den Stimmen feiner als bei den Geräuschen.

| Stelle und Ton | Bytes | Test | Sekunden | dB voll / Test | Verlust im Test |
|---|---:|---:|---:|---:|---|
| [Drehkreuz im Fundbüro](Belege/claim.wav) | 64.324 | 32.162 | 5,36 | 29,22 / 19,20 | Die Luft hinter der synthetischen Stimme und der Anschlag des Riegels werden stumpfer. |
| [Anruf in der Rufanlage](Belege/ringer.wav) | 72.964 | 36.482 | 6,08 | 28,54 / 19,92 | Das Knacken der Kontaktfeder trennt sich schlechter vom dumpfen Telefonklang. |
| [Atem der Patientin](Belege/radiograph.wav) | 71.044 | 35.522 | 5,92 | 28,21 / 20,38 | Hinter dem pulsierenden Ton fehlt vor allem das feine Luftgeräusch. |
| [Anlauf des Gittermotors](Belege/dynamo.wav) | 81.124 | 40.562 | 6,76 | 28,22 / 20,24 | Der Schleifer hat weniger Biss, das Zischen zwischen den Klopfern klingt matter. |
| [Zulauf im Schwallbecken](Belege/intake.wav) | 86.764 | 43.382 | 7,23 | 26,77 / 17,79 | Das scharfe Sprühen geht im tieferen Stromgeräusch unter. |
| [Auftauchen auf Bahn 17](Belege/lifeline.wav) | 84.724 | 42.362 | 7,06 | 27,57 / 19,20 | Die feinen Spritzer um den Atemzug liegen weniger deutlich über dem Wasser. |
| [Presse im Protokollraum](Belege/impression.wav) | 89.524 | 44.762 | 7,46 | 29,23 / 19,93 | Die trockenen Typenanschläge und der Abriss der Perforation sind weniger deutlich getrennt. |
| [Zählwerk an der Kasse](Belege/curfew.wav) | 91.684 | 45.842 | 7,64 | 29,45 / 20,93 | Der metallische Nachschlag und das Kreisen der losen Marke klingen stumpfer. |
| [Erkennen der Wache](Belege/recognition.wav) | 28.084 | 14.042 | 2,34 | 28,15 / 20,64 | Dem hohen Pfiff fehlt der feine raue Rand über dem gläsernen Nachklang. |

Referenz 20261221-184540-709310, Gegenproben 184624-221198 mit 184700-958761, 184737-754542, 184813-486065 und 184846-582830. Die 38 Ausschnitte aus 184938-184359 stimmen bytegenau mit den abgehörten und angesehenen Belegen überein. `python -B Tests/report.py` prüft die Tabellen am lokalen Build. Mit den vier von `Tests/budget.py --render` gemeldeten Spielwegen als Argumenten prüft der Befehl zusätzlich die Messwerte und erzeugt die Belege zum Bytevergleich neu. Die Vergleiche zeigen die Verluste in den geprüften Verfahren. Sie beweisen keine mathematische Untergrenze für alle denkbaren Formate.

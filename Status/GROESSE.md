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

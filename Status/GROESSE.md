# Dateigröße

Obergrenze 1.457.664 Bytes. Alle Werte sind Bytes auf dem Datenträger.

| Stand | Bild | Welt | Ton | Gegner | Rest | Gesamt | Frei |
|---|---:|---:|---:|---:|---:|---:|---:|
| M1 | 9.102 | 40.056 | 102 | 0 | 12.180 | 61.440 | 1.396.224 |
| M2 | 9.102 | 40.056 | 4.021 | 0 | 12.357 | 65.536 | 1.392.128 |
| M3 | 9.348 | 46.727 | 6.222 | 4.749 | 23.066 | 90.112 | 1.367.552 |
| M4 | 9.348 | 47.272 | 6.221 | 5.275 | 27.116 | **95.232** | **1.362.432** |

`Tests/measure.py` liest aus der Linkerkarte die Differenzen der Code- und Datenmarken in `Source/game.asm`. Im Rest stecken unter anderem Fenster, Prüfschalter, gemeinsame Routinen, Header, Importe, Relokationen und Ausrichtung. Nicht initialisierte Arbeitspuffer kosten Arbeitsspeicher, keine Nutzdaten auf der Diskette.

## M4 im Detail

| Bereich | Code | Initialisierte Daten | Summe |
|---|---:|---:|---:|
| Bild mit Rasterung, Oberflächen, Spiegelung und Schrift | 8.567 | 781 | 9.348 |
| Welt mit Grundriss, Einrichtung, Ventilen, Licht und Bewegung | 47.061 | 211 | 47.272 |
| Ton mit Synthese, Raumklang und Musik | 6.017 | 204 | 6.221 |
| Gegner mit Wegsuche, Verhalten und Körper | 4.951 | 324 | 5.275 |
| Spielablauf, Anzeigen, Fenster, Audiogerät und Prüfschalter | 10.367 | 6.991 | 17.358 |

Die fünf markierten Bereiche ergeben 85.474 Bytes. Dazu kommen 434 Bytes vor der ersten Marke und 9.324 Bytes für PE-Struktur, Windows-Aufrufe, Relokationen und Ausrichtung. Die letzten beiden Posten bilden mit 17.358 Bytes aus der letzten Tabellenzeile den Rest von 27.116 Bytes.

Das Abbild hat 2.880 Sektoren zu 512 Bytes. Für Bootsektor, beide FAT-Kopien und Hauptverzeichnis gehen 33 Sektoren ab. Die EXE belegt genau 186 der 2.847 Datensektoren, also 6,53 % des nutzbaren Platzes. 2.661 Sektoren bleiben frei. Das böte Platz für weitere Gebäudeflügel mit eigenen Geräuschen und Verfolgungswegen. Zum Vergleich passen rechnerisch noch 14 vollständige Programme dieser Größe in die freien Datensektoren.

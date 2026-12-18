# Floppy Horror · Auftrag 1 · Assembly

M4 in Arbeit. 94.720 Bytes. Neuer Zugriff und korrigierte Handräder. Beide Bildfolgen stimmen überein. Das Bauskript erstellt und liest nach den Prüfungen ein FAT12-Abbild.

1. Dauerlauf mit neuem Raster wiederholen und Vollbild messen.
2. Finale Diskette mit zweitem Leser und isoliertem Start prüfen, Größe aufschlüsseln.
3. Englische Anleitung, Schlussbilanz und lokaler M4-Commit.

## M1 · Der Ort

| Kriterium | Nachweis | Urteil |
|---|---|---|
| Ein Befehl, Einzeldatei | `build.bat`, x86 PE32, vier Windows-DLLs, 61.440 B | ERFÜLLT |
| Fenster, F11, Esc, Gehen und Blick | Echtes verdecktes Fenster, Nachrichten für W, F11 und Esc. Blick- und Bewegungslogik per Eingabefolge, Bank stoppt bei 24 cm. Physische Maus nicht geprüft. | ERFÜLLT MIT ANMERKUNG |
| Stand, Gang, Nahaufnahme, Ton | `-test`, `Build/20261218-012949-399055`, drei Bilder angesehen und tiefer Prüfton gehört | ERFÜLLT |
| Schauplatz und Atmosphäre | `-hall`, `-west`, `-east`, `-north`. Bad mit Kasse, Wasser, Turm, Spinden, Duschen, Kesseln, Tropfspuren und Hand auf der Uhr. | ERFÜLLT |
| Bildrate | M1 aus `68a8d5e`, `Build/20261218-015724-848593`, Vollbild 2560 × 1440, 495 Bilder in 942.161 µs. | ERFÜLLT MIT ANMERKUNG |

## M2 · Der Ton

| Kriterium | Nachweis | Urteil |
|---|---|---|
| Raum, Schritte, Richtung | `-test`, `-hall`, `-west` gehört. Schlag an der Kasse bei 2,2 s links/rechts 7.466/2.955 RMS. 48 kHz, Stereo, Hall. | ERFÜLLT |
| Steigerung bei Gefahr | Vorläufiger Gefahrenbereich am Becken. `-hall` RMS in den ersten/letzten zwei Sekunden 1.899/3.574, atmende Geräusche und gegeneinander gleitende Töne. M3 bindet sie an den Gegner. | ERFÜLLT MIT ANMERKUNG |
| Hör- und Bildprüfung | `Build/20261218-013214-659352` und `20261218-013234-473727`. Unangenehm durch den einzelnen Schlag links und die anschwellende Dissonanz. Stand, Gang und Kasse angesehen. | ERFÜLLT |
| Lauf und Größe | M2 aus `366fb43`, 65.536 B, `Build/20261218-015733-545293`, Vollbild 2560 × 1440, 495 Bilder in 952.898 µs. | ERFÜLLT MIT ANMERKUNG |

## M3 · Bedrohung und Spiel

| Kriterium | Nachweis | Urteil |
|---|---|---|
| Gegner | `-loss`: sucht um das Becken herum, sieht und verfolgt die Figur, greift nach 35 s zu. Nahansicht und Ton geprüft. | ERFÜLLT |
| Verständliches Ziel, Anfang, Sieg, Niederlage, Neustart | Startbild, Lageplan, Druckanzeige, Ventile A/B/C, blockierter und freier Ausgang, Endbilder. `-finish`, `-loss` und `-journey` weisen die Zustandswechsel einschließlich Neustart nach. | ERFÜLLT |
| Spielzeit | 1:35 auf direktem Weg, 2:29 bei mehreren Umwegen mit Lageplan, Schleichen und verfrühtem Rückweg. Spielzeit aus 60-Hz-Schritten. Kein menschlicher Erstspieler-Test. | ERFÜLLT MIT ANMERKUNG |
| Bild, Ton und Größe | `Build/20261218-015647-261871`, `20261218-015654-418893` und `20261218-015603-401776`, 90.112 B. Stand, Gang, Nahaufnahme, Zugriff und Ausgänge angesehen, WAV gehört. | ERFÜLLT |
| Lauf | `Build/20261218-015714-524388`, sichtbares Vollbild 2560 × 1440, 495 Bilder in 952.897 µs. | ERFÜLLT MIT ANMERKUNG |

M1–M3: 525,4 / 519,5 / 519,5 Bilder pro Sekunde sind ungedrosselte GDI-Übergaben inklusive `GdiFlush`, keine Messung der Monitoraktualisierungen. Speicherziel derselben Größe mit M1–M3 bei 159,5 / 157,3 / 134,4 Bildern pro Sekunde.

## M4 · Abschluss in Arbeit

| Kriterium | Nachweis | Urteil |
|---|---|---|
| Dauerlauf | Zwischenstand `aaa6b67`, `Build/20261218-081458-518468`, 159.860 Schritte bei 60 Hz, davon 10.830 gerendert. 10 Siege, 10 Niederlagen, 20 Neustarts. Neues Raster noch im Dauerlauf prüfen. | ERFÜLLT MIT ANMERKUNG |
| Ecken und Wege | `Build/20261218-082051-693994` hinter dem Pfeiler. 23.522 verbundene Wegpunkte für 24.964 Zielzellen. Beide Siege mit neuem Raster in `20261218-082055-668185` und `20261218-082239-538575`. | ERFÜLLT |
| Spiegelung und Bildfolge | `Build/20261218-083340-234159` und `20261218-083347-649224` mit 662 bzw. 9.227 Bildern. Alle 23 Aufnahmen, PCM und vier Spielprotokolle bytegleich. 136,6 Bilder/s verdeckt in 2560 × 1440. | ERFÜLLT |
| Vollbild, Abbild und Dokumentation | Schlussprüfung steht aus. | NICHT GEPRÜFT |

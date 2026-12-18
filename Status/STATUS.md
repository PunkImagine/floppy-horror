# Floppy Horror · Auftrag 1 · Assembly

M4 in der Schlussprüfung. Alle 13 Wege von `build.bat --all` mit der 95.744-Byte-EXE bestanden. Alle sechs Ventilfolgen gelöst und Abbild unabhängig ausgelesen. Sichtbares Vollbild und Neubau der Schlussfassung noch offen.

1. EXE und Abbild aus dem lokalen Commit nachbauen und vergleichen.
2. Beim freien Rechner das Vollbild mit `python -B Tests/check.py -pace` messen.
3. Endstand und Schlussbilanz lokal sichern. Kein Folgeauftrag.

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

Laufnummern beziehen sich auf `Build/20261218-<Nummer>`.

| Kriterium | Nachweis | Urteil |
|---|---|---|
| Dauerlauf | `132555-551273`, 151.994 Schritte bei 60 Hz (42 min 13 s Spielzeit), 10.310 gerenderte Bilder, 24.075 Kontakte und 45.852 Schritte Verfolgung. Kein Absturz, keine verletzten Abstände oder Suchfehler. | ERFÜLLT |
| Flucht und Neustart | 10 Siege in allen sechs Ventilfolgen, 10 Niederlagen und 20 Neustarts in einem Prozess. Die vier zusätzlichen Fluchtwege stimmen über 22.060 Schritte mit den Einzelversuchen überein. | ERFÜLLT |
| Ecken und Wege | `132427-530316` um den Kessel, `132428-911614` hinter dem Pfeiler, `132432-773883` beim Erscheinen am Sprungturm und `132434-738943` im Sprint zum Gegner. 23.522 verbundene Wegpunkte für 24.964 Zielzellen. | ERFÜLLT |
| Bild und Ton | `132419-020090` Stand, Gang und Kasse. Flügel, Plan, beide Enden und Zugriff angesehen. WAV mit Schritten, Pfeife, Druckablass, Zugriff und Schluss gehört. Ausgabe am Lautsprecher nicht geprüft. | ERFÜLLT |
| Spiegelung und Bildfolge | `132448-681896` und `132455-239510` mit 662 bzw. 9.227 Bildern. 23 Aufnahmen, Ton und vier Spielprotokolle bytegleich. 156,2 Bilder/s verdeckt in 2560 × 1440. | ERFÜLLT |
| Vollbild | `132719-835157` verdeckt mit `DwmFlush` 98,9 Bilder/s. Sichtbare Messung der Schlussfassung noch offen. | NICHT GEPRÜFT |
| FAT12 und Größe | 1.474.560 Bytes, 95.744 Bytes EXE. Eigener Leser und `7-Zip` lieferten dieselben Bytes. Isolierter Start der entpackten EXE in `132726-243000` mit denselben Bildern, Tönen und Protokollen wie `-test`. Aufschlüsselung in `GROESSE.md`. | ERFÜLLT |
| Neubau | Letzter bytegleicher Neubau bezog sich auf `bedc839`. | NICHT GEPRÜFT |
| Anleitung | `README.md` mit Start, Steuerung, Regeln, Prozessor, Bau und Prüfschaltern. Das Titelbild ist pixelgleich mit `-journey`. | ERFÜLLT |

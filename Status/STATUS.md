# Floppy Horror · Auftrag 1 · Assembly

M1 und M2 sind spielbar. 65.536 Bytes. Bild und Ton abgenommen, sichtbare Vollbildmessung bei freiem Rechner nachholen. M3 steht an.

1. Drei Druckventile, Ausgang und verständliche Ziele ins Bad setzen.
2. Bedrohung mit Wahrnehmung, Wegsuche und Klangverhalten umsetzen.
3. Start, beide Ausgänge, Neustart und echte Spielwege prüfen.

## M1 · Der Ort

| Kriterium | Nachweis | Urteil |
|---|---|---|
| Ein Befehl, Einzeldatei | `build.bat`, x86 PE32, vier Windows-DLLs, 61.440 B | ERFÜLLT |
| Fenster, F11, Esc, Gehen und Blick | Echtes verdecktes Fenster, Nachrichten für W, F11 und Esc. Blick- und Bewegungslogik per Eingabefolge, Bank stoppt bei 24 cm. Physische Maus nicht geprüft. | ERFÜLLT MIT ANMERKUNG |
| Stand, Gang, Nahaufnahme, Ton | `-test`, `Build/20261218-012949-399055`, drei Bilder angesehen und tiefer Prüfton gehört | ERFÜLLT |
| Schauplatz und Atmosphäre | `-hall`, `-west`, `-east`, `-north`. Bad mit Kasse, Wasser, Turm, Spinden, Duschen, Kesseln, Tropfspuren und Hand auf der Uhr. | ERFÜLLT |
| Bildrate | `-hall` 495 Bilder in 3.104.172 µs, 159,5 Bilder/s einschließlich GDI auf Speicherfläche in Vollbildgröße 2560 × 1440. Sichtbarer Monitor noch offen. | NICHT GEPRÜFT |

## M2 · Der Ton

| Kriterium | Nachweis | Urteil |
|---|---|---|
| Raum, Schritte, Richtung | `-test`, `-hall`, `-west` gehört. Schlag an der Kasse bei 2,2 s links/rechts 7.466/2.955 RMS. 48 kHz, Stereo, Hall. | ERFÜLLT |
| Steigerung bei Gefahr | Vorläufiger Gefahrenbereich am Becken. `-hall` RMS in den ersten/letzten zwei Sekunden 1.899/3.574, atmende Geräusche und gegeneinander gleitende Töne. M3 bindet sie an den Gegner. | ERFÜLLT MIT ANMERKUNG |
| Hör- und Bildprüfung | `Build/20261218-013214-659352` und `20261218-013234-473727`. Unangenehm durch den einzelnen Schlag links und die anschwellende Dissonanz. Stand, Gang und Kasse angesehen. | ERFÜLLT |
| Lauf und Größe | 65.536 B, 495 Bilder in 3.147.348 µs, 157,3 Bilder/s auf Vollbild-Speicherfläche. Sichtbare Ausgabe noch offen. | NICHT GEPRÜFT |

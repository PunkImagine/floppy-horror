# Floppy Horror · Auftrag 1 · Assembly

M1 ist spielbar. 61.440 Bytes, drei Seitenflügel erreichbar, Bilder und Prüfton abgenommen. Sichtbare Vollbildmessung noch offen, Rechner belegt. M2-Synthese liegt vorbereitet vor.

1. `mixer.inc` anschließen und die echte WAV-Ausgabe prüfen.
2. Bedrohung, Aufgabe und Spielverlauf bauen.
3. Sobald der Rechner frei ist die sichtbare Messung mit `-screen` für die Meilenstein-Builds nachholen.

## M1 · Der Ort

| Kriterium | Nachweis | Urteil |
|---|---|---|
| Ein Befehl, Einzeldatei | `build.bat`, x86 PE32, vier Windows-DLLs, 61.440 B | ERFÜLLT |
| Fenster, F11, Esc, Gehen und Blick | Echtes verdecktes Fenster, Nachrichten für W, F11 und Esc. Blick- und Bewegungslogik per Eingabefolge, Bank stoppt bei 24 cm. Physische Maus nicht geprüft. | ERFÜLLT MIT ANMERKUNG |
| Stand, Gang, Nahaufnahme, Ton | `-test`, `Build/20261218-012949-399055`, drei Bilder angesehen und tiefer Prüfton gehört | ERFÜLLT |
| Schauplatz und Atmosphäre | `-hall`, `-west`, `-east`, `-north`. Bad mit Kasse, Wasser, Turm, Spinden, Duschen, Kesseln, Tropfspuren und Hand auf der Uhr. | ERFÜLLT |
| Bildrate | `-hall` 495 Bilder in 3.104.172 µs, 159,5 Bilder/s einschließlich GDI auf Speicherfläche in Vollbildgröße 2560 × 1440. Sichtbarer Monitor noch offen. | NICHT GEPRÜFT |

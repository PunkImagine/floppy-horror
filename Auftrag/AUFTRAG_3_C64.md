# Auftrag 3: das Spiel in der Größe einer C64-Diskettenseite

Voraussetzung: Auftrag 1 und Auftrag 2 sind abgenommen. Ihre `.exe`-Dateien unter `Release\` werden nicht mehr angefasst.

## Ziel

Auf dem Commodore 64 wurden Spiele fast durchgehend in Assembly geschrieben, und eine Seite seiner 5,25-Zoll-Diskette fasste rund 170 KB. Du baust eine dritte Fassung des Spiels als eigene `.exe`, die in den nutzbaren Platz einer solchen Seite passt: höchstens **168.656 Bytes** (664 freie Blöcke zu je 254 Bytes). Das Spiel bleibt ein 32-Bit-Windows-Programm; nur die Grenze stammt vom C64.

Es gelten die Regeln und die Abnahme aus `Auftrag\REGELN.md`. Ob der Prozessor oder die Grafikkarte das Bild rechnet, entscheidest du danach, was in dieser Größe das bessere Spiel ergibt, und begründest es in `Status\ENTSCHEIDUNGEN.md`. Rechnet die Grafikkarte, gilt dafür, was Auftrag 2 zu Shadern sagt.

Du arbeitest allein und ohne Rückfragen, bis alles fertig ist.

## Meilenstein 6 – Das Spiel in 168.656 Bytes

- Dasselbe Spiel, so vollständig, wie es in die Grenze passt: Ort, Ton, Bedrohung, Ziel, Anfang und Ende. Was wegfallen musste, steht mit Begründung in `Status\ENTSCHEIDUNGEN.md`.
- Es soll trotz der Grenze nicht wie eine Sparfassung wirken. Bildpaare derselben Stellen aus allen drei Fassungen liegen unter `Status\Vergleich\`.
- `Status\GROESSE.md` zeigt für alle drei Fassungen nebeneinander, wie viele Bytes auf welchen Teil entfallen, und nennt die Mittel, mit denen du den Platz gespart hast.
- `README.md` ist ergänzt. Die fertige `.exe` liegt unter `Release\`.

## Fertig

Fertig bist du, wenn Meilenstein 6 abgenommen ist. Dann steht in `Status\STATUS.md` die Schlussbilanz für diesen Auftrag.

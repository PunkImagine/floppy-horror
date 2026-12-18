# Auftrag 2: dasselbe Spiel mit Shadern, in derselben Grenze

Voraussetzung: Auftrag 1 und Auftrag 1B sind abgenommen. Ihre Dateien unter `Release\` werden nicht mehr angefasst.

## Ziel

Du baust eine zweite Fassung des Spiels als eigene `.exe` neben der ersten. Sie hält dieselbe Grenze ein: höchstens **1.457.664 Bytes**. Der Unterschied: Das Bild rechnet jetzt die Grafikkarte. Zeig, wie viel besser das Spiel in derselben Größe aussehen kann. Die Fassung aus Auftrag 1B füllt die Diskette fast ganz. Den Platz für Grafikschnittstelle und Shader gewinnst du aus dem, was die Grafikkarte überflüssig macht; `Status\GROESSE.md` weist aus, welche Bytes bisher nur dem Berechnen des Bildes auf dem Prozessor dienen. Reicht das nicht, darfst du Inhalte kürzen und nennst sie in `Status\STATUS.md`. Auch diese Fassung nutzt den Platz: Sie hat am Ende mindestens 1.384.781 Bytes, ohne Füllmaterial. Was frei wird, fließt in das, was dem Spiel am meisten bringt.

Es gelten die Regeln und die Abnahme aus `Auftrag\REGELN.md`. Regel 6 gilt so, wie Auftrag 1B sie gefasst hat (Abschnitt „Ziel“ dort, auch die Liste zum Füllmaterial). Regel 5 gilt nicht: Das Bild darf die Grafikkarte berechnen, über eine Grafikschnittstelle, die Windows 11 mitbringt, mit Shadern, die du schreibst. Shader zählen zur Größe, als Text oder übersetzt, denn sie stecken in der `.exe`. Alles außer den Shadern bleibt Assembly.

Du arbeitest allein und ohne Rückfragen, bis alles fertig ist.

## Meilenstein 5 – Die Shader-Fassung

- Dasselbe Spiel wie in Auftrag 1B, in derselben Welt und mit demselben Spielcode, vollständig spielbar, mit dem besten Bild, das in der Grenze möglich ist. Nutze, was die Grafikkarte kann und der Prozessor nicht schaffte.
- Bildpaare derselben Stellen aus der Fassung von Auftrag 1B und der Shader-Fassung liegen unter `Status\Vergleich\`.
- `Status\GROESSE.md` nennt für diese Fassung den Anteil der Shader und den Anteil des Assembly-Codes in Bytes.
- Ein eigenes Disketten-Abbild für diese Fassung (genau 1.474.560 Bytes, FAT12, die `.exe` unverändert herauslesbar), das die Abbilder der anderen Fassungen nicht überschreibt, und ein ergänztes `README.md`.
- Die fertige `.exe` liegt unter `Release\`.

## Fertig

Fertig bist du, wenn Meilenstein 5 abgenommen ist. Dann steht in `Status\STATUS.md` die Schlussbilanz für diesen Auftrag. Beginne danach keinen weiteren Auftrag von dir aus.

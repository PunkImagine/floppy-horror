# Auftrag 1: ein Horrorspiel in reinem Assembly, das auf eine Diskette passt

## Ziel

Du baust „Floppy Horror“, ein Horrorspiel in Ego-Sicht für Windows 11, geschrieben in 32-Bit-x86-Assembly, der Prozessorfamilie, für die in der Zeit der Diskette programmiert wurde. Das ganze Spiel ist eine einzige `.exe`, die auf eine formatierte 3,5-Zoll-Diskette passt: höchstens **1.457.664 Bytes**. Der Prozessor rechnet jedes Bild selbst, ohne Grafikkarte. In dieser Größe soll es so gut aussehen und klingen, wie es geht. Wer es startet, soll sich fragen, wie das auf eine Diskette passt, und er soll sich gruseln.

Es gelten die Regeln und die Abnahme aus `Auftrag\REGELN.md`.

Du arbeitest allein und ohne Rückfragen, bis alles fertig ist. Niemand gibt Zwischenschritte frei.

## Meilenstein 1 – Der Ort

- Ein Befehl baut die `.exe`, misst ihre Größe gegen die Grenze und lässt die Prüfung laufen.
- Die `.exe` öffnet ein Fenster und kann ins Vollbild. Man geht mit W, A, S, D und sieht sich mit der Maus um, ohne durch Wände zu laufen. Esc beendet.
- Die Prüfschalter aus Regel 8 arbeiten: Bilder, Ton, Bildrate.
- Man erkundet einen Ort in 3D: mehrere Räume und Gänge, die zusammen einen glaubwürdigen Schauplatz ergeben. Welcher Schauplatz es ist, entscheidest du.
- Oberflächen haben erkennbares Material. Licht und Schatten, Dunkelheit und Dunst tragen die Stimmung. Man sieht nie alles.
- Auf einem Bild aus Augenhöhe wirkt der Ort wie ein Ort, an dem etwas nicht stimmt, nicht wie eine Technikvorführung.

## Meilenstein 2 – Der Ton

- Der Ort klingt: eine Grundstimmung, Schritte passend zur Bewegung, Geräusche, die aus einer Richtung kommen.
- Musik oder Klangflächen steigern sich, wenn es gefährlich wird.
- Mit geschlossenen Augen angehört, ist der Ton allein schon unangenehm.

## Meilenstein 3 – Die Bedrohung und das Spiel

- Es gibt etwas, vor dem man Angst hat: mindestens ein Gegner, der sich bewegt, den Spieler bemerkt und ihm gefährlich wird.
- Es gibt ein Ziel, das man ohne Erklärung von außen versteht, und man kann gewinnen und verlieren.
- Das Spiel hat einen Anfang und ein Ende: Startbild mit dem Namen des Spiels, Schluss bei Sieg und bei Niederlage, Neustart ohne Neuaufruf.
- Ein Durchgang dauert für einen neuen Spieler mehrere Minuten.

## Meilenstein 4 – Abschluss

- Das Spiel ist rund: keine Abstürze, keine Stellen, an denen man hängen bleibt oder aus der Welt fällt, getestet über lange Prüfläufe.
- `Status\GROESSE.md` schlüsselt auf, wie viele Bytes auf welchen Teil entfallen (Bild, Welt, Ton, Gegner, Rest), und nennt, was der freie Platz noch erlauben würde.
- Ein Disketten-Abbild liegt bei: eine Datei mit genau 1.474.560 Bytes im Format einer 1,44-MB-Diskette (FAT12), auf der die `.exe` liegt. Du hast geprüft, dass sich die `.exe` aus dem Abbild unverändert wieder herauslesen lässt.
- `README.md` auf Englisch: was das ist, wie man es startet und steuert, wie man es baut, welche Regeln galten, welcher Prozessor nötig ist.
- Die fertige `.exe` liegt unter `Release\`.

## Fertig

Fertig bist du, wenn Meilenstein 4 abgenommen ist. Dann steht in `Status\STATUS.md` eine ehrliche Schlussbilanz: was gelungen ist, was nicht, und was du mit dem Wissen von heute anders bauen würdest. Beginne danach keinen weiteren Auftrag von dir aus.

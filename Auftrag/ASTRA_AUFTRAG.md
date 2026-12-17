# Auftrag: ein Horrorspiel in Assembly, das auf eine Diskette passt

## Ziel

Du baust ein Horrorspiel in Ego-Sicht für Windows 11, geschrieben in 32-Bit-x86-Assembly, der Prozessorfamilie, für die in der Zeit der Diskette programmiert wurde. Das ganze Spiel ist eine einzige `.exe`, die auf eine formatierte 3,5-Zoll-Diskette passt: höchstens 1.457.664 Bytes. In dieser Größe soll es so gut aussehen und klingen, wie es geht. Wer es startet, soll sich fragen, wie das auf eine Diskette passt, und er soll sich gruseln.

Es gibt zwei Stufen. Stufe 1 ist reines Assembly: der Prozessor rechnet jedes Bild. Stufe 2 ist eine zweite Fassung, bei der die Grafikkarte mit Shadern rechnet. Beide Fassungen halten dieselbe Grenze ein. Danach folgt als Stufe 3 eine dritte, viel kleinere Fassung in der Größe einer C64-Diskettenseite.

Du arbeitest allein und ohne Rückfragen, bis alles fertig ist. Niemand gibt Zwischenschritte frei.

## Regeln

1. **Größe.** Die `.exe` ist nie größer als 1.457.664 Bytes, gemessen an der Datei auf der Platte. Das gilt für jede Stufe einzeln.
2. **Eine Datei.** Das Spiel besteht nur aus der `.exe`. Es liest keine Zusatzdateien, lädt nichts aus dem Netz und braucht nichts, was man erst installieren muss. Es läuft per Doppelklick auf einem frischen Windows 11.
3. **Kein Packer.** Die `.exe` wird nicht gepackt oder zur Laufzeit entpackt. Was der Linker von sich aus kann, ist erlaubt.
4. **Assembly, 32 Bit.** Die `.exe` ist ein 32-Bit-x86-Programm. Befehlserweiterungen heutiger Prozessoren darfst du nutzen, solange sie im 32-Bit-Modus laufen; welche das Spiel voraussetzt, steht in `Status\ENTSCHEIDUNGEN.md`. Jeder Befehl, der in der `.exe` landet, stammt aus Assembly-Quelltext, den du geschrieben hast: kein C, kein Compiler, keine C-Laufzeit, keine fremden Bibliotheken oder Objektdateien. Aufrufen darfst du, was Windows 11 mitbringt (System-DLLs).
5. **Stufe 1 ohne Grafikkarte.** In Stufe 1 berechnet dein Assembly-Code jeden Bildpunkt selbst. Windows bekommt nur das fertige Bild zum Anzeigen. Kein Direct3D, kein OpenGL, kein Vulkan, kein Shader.
6. **Alles wird erzeugt.** Texturen, Räume, Figuren, Geräusche und Musik entstehen aus Code und wenigen Zahlen. Das ist der Weg, mit dem Platz auszukommen, und der Kern dessen, was das Projekt zeigen soll.
7. **Ein eigenes Spiel.** Keine Nachbildung eines bestehenden Spiels, keine fremden Namen, Figuren oder Marken.
8. **Ohne Hände prüfbar.** Du kannst keine Tasten drücken. Das Spiel hat deshalb Prüfschalter, mit denen es ohne Eingabe einen festgelegten Weg abläuft und dabei Bilder und Ton als Dateien schreibt und Messwerte ausgibt. Sie lösen dieselbe Logik aus wie Tasten und Maus. Sie gehören zur `.exe` und zählen zur Größe.

## Abnahme, für jeden Meilenstein

- Die `.exe` startet, läuft und hält die Größe ein. Die Größe steht in `Status\GROESSE.md`.
- Du hast das Ergebnis selbst angesehen und angehört, über die Prüfschalter: Bilder aus Augenhöhe der Spielfigur, im Stehen, im Gehen und aus der Nähe, dazu der Ton. Beurteile sie streng wie ein fremder Spieler: Was stört am meisten? Behebe es, bevor du abnimmst. Ein Messwert ersetzt den Blick nicht.
- Das Spiel läuft im Vollbild flüssig, mit mindestens 60 Bildern pro Sekunde auf diesem Rechner, gemessen und notiert.
- Der Stand ist committet, `Status\STATUS.md` ist aktuell.

## Stufe 1: reines Assembly

### Meilenstein 1 – Durchstich

Ein schmaler Schnitt durch alles, was später das Spiel ausmacht. Er muss nicht schön sein, aber jeder Teil muss wirklich laufen.

- Ein Befehl baut die `.exe`, misst ihre Größe gegen die Grenze und lässt die Prüfung laufen.
- Die `.exe` öffnet ein Fenster und kann ins Vollbild.
- Sie zeigt einen Raum in 3D mit Wänden, Boden, Decke, einer erzeugten Textur und einer Lichtquelle.
- Man geht mit W, A, S, D und sieht sich mit der Maus um, ohne durch Wände zu laufen. Esc beendet.
- Ein erzeugtes Geräusch ist zu hören.
- Die Prüfschalter aus Regel 8 arbeiten: Bilder, Ton, Bildrate.

### Meilenstein 2 – Der Ort

- Aus dem Raum wird ein Ort, den man erkundet: mehrere Räume und Gänge, die zusammen einen glaubwürdigen Schauplatz ergeben. Welcher Schauplatz es ist, entscheidest du.
- Oberflächen haben erkennbares Material. Licht und Schatten, Dunkelheit und Dunst tragen die Stimmung. Man sieht nie alles.
- Auf einem Bild aus Augenhöhe wirkt der Ort wie ein Ort, an dem etwas nicht stimmt, nicht wie eine Technikvorführung.

### Meilenstein 3 – Der Ton

- Der Ort klingt: eine Grundstimmung, Schritte passend zur Bewegung, Geräusche, die aus einer Richtung kommen.
- Musik oder Klangflächen steigern sich, wenn es gefährlich wird.
- Mit geschlossenen Augen angehört, ist der Ton allein schon unangenehm.

### Meilenstein 4 – Die Bedrohung und das Spiel

- Es gibt etwas, vor dem man Angst hat: mindestens ein Gegner, der sich bewegt, den Spieler bemerkt und ihm gefährlich wird.
- Es gibt ein Ziel, das man ohne Erklärung von außen versteht, und man kann gewinnen und verlieren.
- Das Spiel hat einen Anfang und ein Ende: Startbild mit dem Namen des Spiels, Schluss bei Sieg und bei Niederlage, Neustart ohne Neuaufruf.
- Ein Durchgang dauert für einen neuen Spieler mehrere Minuten.

### Meilenstein 5 – Abschluss von Stufe 1

- Das Spiel ist rund: keine Abstürze, keine Stellen, an denen man hängen bleibt oder aus der Welt fällt, getestet über lange Prüfläufe.
- `Status\GROESSE.md` schlüsselt auf, wie viele Bytes auf welchen Teil entfallen (Bild, Welt, Ton, Gegner, Rest), und nennt, was der freie Platz noch erlauben würde.
- Ein Disketten-Abbild liegt bei: eine Datei mit genau 1.474.560 Bytes im Format einer 1,44-MB-Diskette (FAT12), auf der die `.exe` liegt. Du hast geprüft, dass sich die `.exe` aus dem Abbild unverändert wieder herauslesen lässt.
- `README.md` auf Englisch: was das ist, wie man es startet und steuert, wie man es baut, welche Regeln galten, welcher Prozessor nötig ist.
- Die fertige `.exe` von Stufe 1 liegt unter `Release\` und wird in Stufe 2 nicht mehr angefasst.

## Stufe 2: die Fassung mit Shadern

Stufe 2 beginnt erst, wenn Meilenstein 5 abgenommen ist. Sie ist eine zweite `.exe` neben der ersten.

Es gelten alle Regeln außer Regel 5: Das Bild darf jetzt die Grafikkarte berechnen, über eine Grafikschnittstelle, die Windows 11 mitbringt, mit Shadern, die du schreibst. Shader zählen mit, als Text oder übersetzt, denn sie stecken in der `.exe`. Alles außer den Shadern bleibt Assembly.

### Meilenstein 6 – Durchstich mit Shadern

- Dieselbe Szene wie in Meilenstein 1, jetzt von der Grafikkarte gerechnet, in derselben Welt und mit demselben Spielcode.

### Meilenstein 7 – Die Shader-Fassung

- Dasselbe Spiel wie in Stufe 1, vollständig spielbar, mit dem besten Bild, das in der Grenze möglich ist. Nutze, was die Grafikkarte kann und der Prozessor nicht schaffte.
- Bildpaare derselben Stellen aus beiden Fassungen liegen unter `Status\Vergleich\`.
- `Status\GROESSE.md` nennt für diese Fassung den Anteil der Shader und den Anteil des Assembly-Codes in Bytes.
- Ein zweites Disketten-Abbild und ein ergänztes `README.md` wie in Meilenstein 5.

## Stufe 3: die Fassung in C64-Größe

Stufe 3 beginnt erst, wenn Meilenstein 7 abgenommen ist. Sie ist eine dritte `.exe` neben den beiden anderen; diese werden nicht mehr angefasst.

Auf dem Commodore 64 wurden Spiele fast durchgehend in Assembly geschrieben, und eine Seite seiner 5,25-Zoll-Diskette fasste rund 170 KB. Die Grenze für diese Fassung ist der nutzbare Platz einer solchen Seite: **168.656 Bytes** (664 freie Blöcke zu je 254 Bytes). Das Spiel bleibt ein 32-Bit-Windows-Programm; nur die Grenze stammt vom C64.

Es gelten alle Regeln, mit dieser Grenze statt der aus Regel 1. Ob der Prozessor oder die Grafikkarte das Bild rechnet, entscheidest du danach, was in dieser Größe das bessere Spiel ergibt, und begründest es in `Status\ENTSCHEIDUNGEN.md`.

### Meilenstein 8 – Das Spiel in 168.656 Bytes

- Dasselbe Spiel, so vollständig, wie es in die Grenze passt: Ort, Ton, Bedrohung, Ziel, Anfang und Ende. Was wegfallen musste, steht mit Begründung in `Status\ENTSCHEIDUNGEN.md`.
- Es soll trotz der Grenze nicht wie eine Sparfassung wirken. Bildpaare derselben Stellen aus allen drei Fassungen liegen unter `Status\Vergleich\`.
- `Status\GROESSE.md` zeigt für alle drei Fassungen nebeneinander, wie viele Bytes auf welchen Teil entfallen, und nennt die Mittel, mit denen du den Platz gespart hast.
- `README.md` ist ergänzt.

## Fertig

Fertig bist du, wenn Meilenstein 8 abgenommen ist. Dann steht in `Status\STATUS.md` eine ehrliche Schlussbilanz: was gelungen ist, was nicht, und was du mit dem Wissen von heute anders bauen würdest.

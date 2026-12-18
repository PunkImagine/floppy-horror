# Regeln und Abnahme – gelten für jeden Auftrag in diesem Ordner

## Regeln

1. **Größe.** Die `.exe` ist nie größer als die Grenze, die der Auftrag nennt, gemessen an der Datei auf der Platte.
2. **Eine Datei.** Das Spiel besteht nur aus der `.exe`. Es liest keine Zusatzdateien, lädt nichts aus dem Netz und braucht nichts, was man erst installieren muss. Es läuft per Doppelklick auf einem frischen Windows 11.
3. **Kein Packer.** Die `.exe` wird nicht gepackt oder zur Laufzeit entpackt. Was der Linker von sich aus kann, ist erlaubt.
4. **Assembly, 32 Bit.** Die `.exe` ist ein 32-Bit-x86-Programm. Befehlserweiterungen heutiger Prozessoren darfst du nutzen, solange sie im 32-Bit-Modus laufen; welche das Spiel voraussetzt, steht in `Status\ENTSCHEIDUNGEN.md`. Jeder Befehl, der in der `.exe` landet, stammt aus Assembly-Quelltext, den du geschrieben hast: kein C, kein Compiler, keine C-Laufzeit, keine fremden Bibliotheken oder Objektdateien. Aufrufen darfst du, was Windows 11 mitbringt (System-DLLs).
5. **Ohne Grafikkarte, solange der Auftrag nichts anderes sagt.** Dein Assembly-Code berechnet jeden Bildpunkt selbst. Windows bekommt nur das fertige Bild zum Anzeigen. Kein Direct3D, kein OpenGL, kein Vulkan, kein Shader.
6. **Alles wird erzeugt, solange der Auftrag nichts anderes sagt.** Texturen, Räume, Figuren, Geräusche und Musik entstehen aus Code und wenigen Zahlen. Das ist der Weg, mit dem Platz auszukommen, und der Kern dessen, was das Projekt zeigen soll.
7. **Ein eigenes Spiel.** Keine Nachbildung eines bestehenden Spiels, keine fremden Namen, Figuren oder Marken.
8. **Ohne Hände prüfbar.** Das Spiel hat Prüfschalter, mit denen es ohne Eingabe einen festgelegten Weg abläuft und dabei Bilder und Ton als Dateien schreibt und Messwerte ausgibt. Sie lösen dieselbe Logik aus wie Tasten und Maus. Sie gehören zur `.exe` und zählen zur Größe. Prüfschalter ersetzen die echte Bedienung nicht: Alles, was ein Spieler bedienen muss, ist zusätzlich mit echten Eingaben geprüft. Echte Eingaben sind Tastendrücke und Mausbewegungen, die Windows dem sichtbaren, aktiven Fenster des Spiels zustellt wie von Tastatur und Maus, auch zeitgenau aus einem Hilfsskript; nicht über Prüfschalter und nicht als Nachricht an ein verdecktes Fenster. Am Rechner wird gleichzeitig gearbeitet: Greift der Nutzer ein, bricht der sichtbare Lauf ab, du arbeitest an anderem weiter und holst ihn später nach.

## Abnahme, für jeden Meilenstein

- Die `.exe` startet, läuft und hält die Größe ein. Die Größe steht in `Status\GROESSE.md`.
- Du hast das Ergebnis selbst angesehen und angehört, über die Prüfschalter: Bilder aus Augenhöhe der Spielfigur, im Stehen, im Gehen und aus der Nähe, dazu der Ton. Beurteile sie streng wie ein fremder Spieler: Was stört am meisten? Behebe es, bevor du abnimmst. Ein Messwert ersetzt den Blick nicht.
- Das Spiel läuft im Vollbild flüssig, mit mindestens 60 Bildern pro Sekunde auf diesem Rechner, gemessen und notiert.
- Der Stand ist committet, `Status\STATUS.md` ist aktuell.

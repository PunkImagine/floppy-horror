# Auftrag 1B: Floppy Horror ausbauen, bis die Diskette voll ist

Voraussetzung: Auftrag 1 ist abgenommen (Commit `b802985`, Git-Marke `v1-95kb`). Sein Spiel hat 95.744 Bytes und belegt 6,57 % der Diskette. Seine Bilanz steht in `Status\AUFTRAG_1_BILANZ.md`.

## Ziel

Du baust dasselbe Spiel weiter aus, in reinem Assembly und ohne Grafikkarte, bis es den vollen Platz der Diskette nutzt. Am Ende hat die `.exe` **mindestens 1.384.781 Bytes** (95 % des Platzes) und **höchstens 1.457.664 Bytes**. Bis zur Mindestgröße fehlen 1.289.037 Bytes, das 13,5-Fache des bisherigen Spiels. Der Platz ist dafür da, das Spiel größer, grafisch aufwendiger, unheimlicher (stärkerer Horror faktor) und reicher an möglichenkeiten zu machen. Wohin er fließt, entscheidest du: Bild, Welt, Ton, Geschichte, Gegner, Mechaniken.

Die Größe ist das Maß, nicht der Zweck. Zwei Bedingungen gelten zusammen, und für beide gibt es nur das Urteil `ERFÜLLT`:

**Nicht vorher aufhören.** Liegt die `.exe` unter 1.384.781 Bytes, ist der Auftrag nicht fertig, auch wenn alle anderen Punkte erfüllt sind. Geht ein Teil des Plans nicht auf, kommt ein anderer hinein. Ein Bad, seine Geschichte und seine Bewohner sind nie auserzählt.

**Kein Füllmaterial.** Jeder Teil der `.exe` trägt etwas, das der Spieler sieht, hört oder spielt. Füllmaterial ist:

- Auffüllbytes, ungenutzte Daten, Inhalte, die niemand im Spiel erreicht.
- Daten, die größer abgelegt sind als nötig. Sähe oder klänge ein Teil mit der Hälfte der Bytes gleich, ist die Differenz Füllmaterial. Eigene sparsame Formate, die dein Assembly-Code liest, sind erlaubt und erwartet; Regel 3 meint Packer für die ganze `.exe`.
- Puffer und Tabellen, die das Spiel beim Start selbst füllen könnte.
- Code, der durch Entrollen oder Vervielfältigen größer ist, als das Tempo verlangt.
- Varianten in solcher Menge, dass ein Spieler in drei Durchgängen den größten Teil nie erlebt.
- Ein Zuwachs, der in einer einzigen Sorte Daten steckt. Räume, Aufgaben, Gegnerverhalten, Geschichte, Bild und Ton wachsen gemeinsam.

Prüfschalter und ihre Daten sind erlaubt, zählen aber nicht zum Inhalt: Die Mindestgröße ist auch ohne sie erreicht.

Es gelten die Regeln und die Abnahme aus `Auftrag\REGELN.md`. Regel 6 gilt in diesem Auftrag so:

- In der `.exe` darf auch liegen, was du selbst für dieses Spiel gemacht hast, von Hand oder mit eigenen Hilfsskripten: Texte, Pläne, Formen, Bilder, Klänge, Noten, vorab berechnetes Licht. Hilfsskripte erzeugen Daten, keine Befehle (Regel 4).
- Nichts Fremdes: keine Aufnahmen, keine Fotos.
- Die Quelle jedes abgelegten Inhalts liegt im Projekt, und der eine Baubefehl erzeugt die `.exe` daraus neu. Wie die Daten in die `.exe` kommen, ist frei, solange du die Dateien dafür selbst erzeugst.
- Was das Spiel innerhalb der Startzeit aus Meilenstein E3 ebenso gut selbst errechnen kann, bleibt Code und wird nicht als Daten abgelegt.

Du arbeitest allein und ohne Rückfragen, bis alles fertig ist. Niemand gibt Zwischenschritte frei. Kriterien, die nur ein Mensch beurteilen kann (Grusel, die Zeit eines neuen Spielers), dürfen `ERFÜLLT MIT ANMERKUNG` sein und halten dich nicht auf.

Die Arbeit läuft über viele Sitzungen, und eine Sitzung kann ohne Vorwarnung enden. Den Stand in `Status\STATUS.md` trägst du deshalb nach jedem Commit nach. Commits heißen in diesem Auftrag `E<nummer>: <kurzer Titel>`.

## Meilenstein E1 – Was dem ersten Spieler aufgefallen ist

Ein Mensch hat die Fassung aus Auftrag 1 gespielt. Diese Punkte behebst du zuerst, noch bevor das Spiel wächst:

- **Menüs.** Start- und Schlussbild hatten keine wählbaren Optionen, nur Enter, und keine Maus. Die Prüfschalter haben das nicht bemerkt. Jedes Menü hat sichtbare Optionen: das Startmenü mindestens Spielen, Steuerung und Beenden, das Schlussmenü mindestens Noch einmal und Beenden. Mit den Pfeiltasten oder W, A, S, D wechselt man die Auswahl, die gewählte Option ist klar hervorgehoben, Enter bestätigt, Esc beendet das Spiel. Eine Maus braucht man in keinem Menü.
- **Zu leicht.** Man konnte dem Bademeister die ganze Zeit einfach davonlaufen. Wer nur wegrennt, wird jetzt gefasst. Entkommen gelingt durch Verstecken, Leisesein, Umwege und Vorausdenken. Das Spiel bleibt fair: Man versteht, warum man gefasst wurde, und es ist zu schaffen. Nachweis: Ein Prüfweg, der nur sprintet, endet gefasst; einer, der Verstecke und Umwege nutzt, entkommt.
- **Mehr Horror.** Bild und Stimmung sind zu harmlos. Der Ort wird düsterer und dunkler, man sieht weniger und fürchtet mehr. Orientieren kann man sich trotzdem.
- **Schreckmomente.** Es gibt mehrere, in Bild und Ton. Sie sitzen nicht in jedem Durchgang an derselben Stelle.
- **Taschenlampe.** Sie brannte die ganze Zeit. Man kann sie mit einer Taste aus- und einschalten, und das hat Folgen im Spiel: Mit Licht sieht man mehr und wird leichter entdeckt, ohne Licht ist es umgekehrt.
- **Verstecke.** Es gibt Stellen, in die man hineingehen und sich verbergen kann, etwa die Spinde und was sich am Ort sonst anbietet. Ein Versteck schützt nicht immer: Wer beim Hineingehen gesehen wird, ist dort nicht sicher.
- Jede Taste erfährt man im Spiel selbst, nicht erst aus der Anleitung.
- Bildpaare derselben Stellen aus `v1-95kb` und dem neuen Stand liegen unter `Status\Bildpaare\`, die neuen mit Lampe an und mit Lampe aus.

## Meilenstein E2 – Der Plan und der erste neue Teil

- `Status\AUSBAU.md` nennt, wofür der freie Platz verwendet wird: jeder Posten mit dem, was der Spieler davon hat, und den geschätzten Bytes. Kein Posten ohne benannten Nutzen für den Spieler. Die Summe erreicht die Mindestgröße. Der Plan darf sich ändern; die Datei zeigt immer den geltenden Stand, die Verteilung auf die Sorten von Inhalt und, was schon gebaut ist.
- Ein erster neuer Teil des Plans ist ganz fertig und im Spiel erreichbar: gebaut, gespielt, angesehen, angehört. Erst danach gehst du in die Breite. So zeigt sich früh, wie viele Bytes ein fertiger Teil wirklich kostet und ob der Plan aufgeht.

## Meilenstein E3 – Der Ausbau

- Die `.exe` hat mindestens 1.384.781 und höchstens 1.457.664 Bytes, ohne Füllmaterial.
- Ein Durchgang dauert für einen neuen Spieler mindestens 15 Minuten. Auch wer den Ort kennt und keinen Fehler macht, braucht mindestens 8 Minuten, gemessen mit einem Prüfweg. Die Aufgaben unterscheiden sich in der Art, nicht nur im Ort. Gehtempo und Haltezeiten sind nicht langsamer als in `v1-95kb`.
- Das Spiel bleibt ein Ganzes: ein Ort, eine Geschichte, ein Ton. Kein Sammelbecken einzelner Zugaben.
- Das Spiel startet schnell: vom Doppelklick bis zum bedienbaren Startmenü höchstens fünf Sekunden, von der Auswahl „Spielen“ bis zum ersten Spielbild höchstens drei, auf diesem Rechner gemessen und notiert.
- Flüssig im sichtbaren Vollbild: mindestens 60 Bilder in jeder Sekunde, gemessen über einen ganzen Durchgang durch alle Teile einschließlich der rechenschwersten Stelle. Median, 95-Prozent-Wert und Maximum der Bildzeiten stehen in `Status\STATUS.md`. Eine Sekunde unter 60 Bildern und ein 95-Prozent-Wert über 16,7 ms sind Befunde, die du behebst. Eine Messung, die nachweislich durch fremde Last gestört war, wiederholst du.

## Meilenstein E4 – Abschluss

- Das Spiel ist rund: keine Abstürze, keine Stellen, an denen man hängen bleibt oder aus der Welt fällt, über lange Prüfläufe. Ein Prüflauf erreicht jeden Raum und löst jeden abgelegten Inhalt aus.
- Alle Punkte aus E1 gelten am fertigen Spiel und sind dort neu geprüft, auch in den neuen Teilen.
- Ein ganzer Durchgang ist mit echten Eingaben gelaufen, vom Startmenü bis zum Schlussmenü und zurück ins Spiel.
- `Status\GROESSE.md` schlüsselt die Bytes auf. Prüfschalter und ihre Daten sind getrennt ausgewiesen. Ebenso getrennt steht dort, welche Bytes nur dem Berechnen des Bildes auf dem Prozessor dienen (Rasterung, vorab berechnetes Licht, bildbezogene Tabellen); im Quelltext sind Bildberechnung und Spiel getrennt.
- Zu jedem Teil ab 10.000 Bytes nennt `Status\GROESSE.md` die Stelle im Spiel, ein Bild oder einen Tonausschnitt von dort (Dateiname) und warum der Teil nicht kleiner sein kann, ohne dass man es merkt.
- Die Fassung aus Auftrag 1 bleibt erhalten: `Release\FloppyHorror-v1.exe` und `Release\FloppyHorror-v1.img`, bytegleich mit den Dateien aus `v1-95kb`.
- Die neue `.exe` liegt als `Release\FloppyHorror.exe` vor. Dazu `Release\FloppyHorror.img`: genau 1.474.560 Bytes im Format einer 1,44-MB-Diskette (FAT12), aus dem sich die `.exe` unverändert wieder herauslesen lässt.
- `README.md` ist auf dem neuen Stand.

## Fertig

Fertig bist du, wenn Meilenstein E4 abgenommen ist und die `.exe` in der genannten Spanne liegt. Dann steht in `Status\STATUS.md` eine ehrliche Schlussbilanz: was der Platz gebracht hat, was nicht gelungen ist, und was du mit dem Wissen von heute anders bauen würdest. Beginne danach keinen weiteren Auftrag von dir aus.

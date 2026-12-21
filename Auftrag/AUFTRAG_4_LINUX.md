# Auftrag 4 – Floppy Horror auf Linux

Voraussetzung: Auftrag 1B ist abgeschlossen (Commit `59d49c3`). `Release\FloppyHorror.exe` hat 1.444.864 Bytes, ihre SHA-256-Prüfsumme beginnt mit `b6f6aeb615934ca8`, die des Abbilds `Release\FloppyHorror.img` mit `9733c41c9d15a9fd`. Bilanz und Belege stehen in `Status\STATUS.md` und `Status\GROESSE.md`.

## Ziel

Floppy Horror läuft zusätzlich als eigenes, natives Linux-Programm. Du **portierst** das Spiel, du baust es nicht neu: Spielablauf, Welt, Gegner, Bildberechnung, Tonberechnung und alle Daten kommen aus denselben Assembly-Quelldateien und denselben erzeugten Daten wie die Windows-Fassung. Neu entsteht nur, was mit dem Betriebssystem spricht: Fenster und Bildausgabe, Tastatur und Maus, Tonausgabe, Threads, Zeitmessung, Beenden. Wer beide Fassungen spielt, spielt dasselbe Spiel.

## Ausgangslage

Fakten, damit du nicht suchen musst:

- Die Windows-Aufrufe sitzen fast nur in `Source\display.inc` (Fenster, GDI, Eingabe, Vollbild), `Source\device.inc` (Ton über `waveOut`), `Source\render.inc` (Threads und Ereignisse), `Source\window.inc`, `Source\math.inc` und `Source\game.asm` (Zeit, Warten, Start) sowie `Source\system.inc` (Dateien, Beenden). Das sind rund 800 von 15.767 Zeilen. Dazu kommen die Prüfdateien (`probes.inc`, `telemetry.inc`, `endurance.inc`, `routes.inc`), die in der Messfassung mit `GAME_ONLY` wegfallen. `Status\MODULE.md` beschreibt jede Datei.
- Die Quellen sind MASM mit dessen Hochsprachenteilen (`invoke`, `proc`, `local`, Makros, `.if`). Aus den Ubuntu-Quellen lässt sich kein MASM-kompatibler Assembler installieren, nur nasm und yasm. `ml.exe` aus Visual Studio (Pfad in `AGENTS.md`) darfst du auch für die Linux-Fassung benutzen: Es schreibt COFF-Objekte (pe-i386), und die GNU binutils im WSL lesen pe-i386 und schreiben elf32-i386. Der Linux-Bau darf deshalb Windows mit Visual Studio voraussetzen.
- WSL2 mit Ubuntu 22.04 und WSLg: X-Server auf `:0` ohne Zugangsschlüssel, Wayland, echtes PulseAudio unter `/mnt/wslg/PulseServer`, keine i386-Pakete installiert, 32-Bit-Emulation im Kernel eingeschaltet, binutils und gcc vorhanden. `paplay`, `pw-play` und `/dev/snd` gibt es dort nicht. Das WSLg-Fenster gehört unter Windows zum Prozess `msrdc.exe`.
- Windows startet Prozesse und Threads mit dem x87-Steuerwort `027Fh` (53 Bit Genauigkeit), Linux mit `037Fh` (64 Bit). Die Quellen setzen nur MXCSR (`game.asm`). x87-Rechnungen stecken unter anderem in `motion.inc`, `camera.inc` und `voices.inc`, betreffen also Spielzustand, Bild und Ton.
- Die Prüfschalter liefern simulierte Zeit, die acht Bildstreifen haben feste Grenzen, der Ton läuft im Takt der Simulation. `Tests\check.py` fährt 19 Prüfwege. Manche Dateien der Prüfordner enthalten Laufzeitmessungen (etwa `timing.bin`) und sind nie zwischen zwei Läufen gleich.
- `Tests\report.py` liest `Status\GROESSE.md` ab „### Linkerkarten“ aus.

## Was fertig heißt

Für jeden Punkt gibt es die Urteile aus `AGENTS.md`. Fertig ist der Auftrag, wenn jeder Punkt ein Urteil hat. `NICHT GEPRÜFT` und `BLOCKIERT` zählen dabei als fertig, wenn `Status\LINUX.md` sagt, was du versucht hast, woran es scheitert und dass dir kein weiterer Weg einfällt. Liegt eine Grenze an WSLg und nicht am Spiel, belegst du das mit einem kleinen Gegenversuch ohne das Spiel.

1. **Eine Datei, Assembly, Diskettengröße.** `Release\FloppyHorror-linux` ist ein statisches ELF32-Programm für i386, ungepackt, mit höchstens **1.457.664 Bytes**.
   - Der Spielcode liegt als eigene, gelinkte Abschnitte darin, nicht als eingebettete PE-Datei, und das Programm lädt zur Laufzeit keinen Code nach.
   - Jeder Befehl stammt aus Assembly-Quelltext dieses Projekts. Neue Assembly-Dateien schreibst du selbst; sie sind keine Ausgabe eines Compilers oder Disassemblers, und im Baulauf wird kein Compiler aufgerufen. Eine Systemschicht, deren Routinen die Windows-Namen tragen und auf Linux-Systemaufrufen sitzen, ist erlaubt.
   - Das Programm startet keine anderen Programme und lädt keine Bibliotheken: kein `execve`, kein `dlopen`, kein `PT_INTERP`, kein `DT_NEEDED`.
   - Es liest außer Umgebungsvariablen nur die Sockets von X-Server und Tonserver und die Zugangsdateien, auf die die Umgebung zeigt (X-Zugangsschlüssel, Pulse-Cookie). Es lädt nichts aus dem Netz.
   - Nachweis: `readelf -lhd`, das Baulog und eine `strace`-Liste aller Systemaufrufe und geöffneten Pfade eines ganzen Durchgangs.
   - Passt die Datei mit Prüfschaltern nicht unter die Grenze, darf die ausgelieferte Datei ohne Prüfschalter gebaut werden, wie `content.exe` unter Windows. Der Vergleich in Punkt 3 läuft dann mit einer Prüffassung, die sich nachweislich nur im Prüfcode unterscheidet.
2. **Läuft ohne Zusatzpakete.** Die Datei startet auf einem verbreiteten 64-Bit-Linux-Desktop, ohne dass der Spieler etwas installieren muss, auch keine 32-Bit-Bibliotheken. Ziele sind ein frisch installiertes Ubuntu 24.04 oder neuer (Wayland mit XWayland und X-Zugangsschlüssel, Ton über PipeWire-Pulse) und der Desktop-Modus des Steam Deck. Weil WSLg keinen Zugangsschlüssel verlangt und echtes PulseAudio betreibt, stellst du die Zugangswege der Zielsysteme im WSL nach und prüfst das Spiel auch dort: einen X-Server, der einen Zugangsschlüssel verlangt, und PipeWire-Pulse statt PulseAudio, beides aus den Ubuntu-Quellen. Was an den echten Zielsystemen trotzdem anders sein kann, steht in der Bilanz.
3. **Dasselbe Spiel.** Linux- und Windows-Fassung desselben Commits fahren die Wege `-journey -replay` und alle 19 Wege aus `Tests\check.py`. Verglichen werden alle Bilder, `sound.wav` und die Zustandsspuren, vollständig und bytegleich, durch ein Skript im Repo, das die Zahl der Dateien und ihre Prüfsummen ausgibt. Ausgenommen sind nur Dateien mit Lauf- oder Geschwindigkeitsmessungen, und sie sind namentlich aufgezählt. Die Windows-Vorlage erzeugst du frisch aus demselben Commit. Abweichungen in Spielzustand oder Positionen sind nie zulässig. Eine begründete Abweichung in Bild oder Ton ergibt höchstens `ERFÜLLT MIT ANMERKUNG` und braucht Zahlen: betroffene Dateien, Bildpunkte, Tonwerte.
4. **Bedienung wie unter Windows.** Jede Taste und Aktion aus der Tabelle in `README.md`, Mausblick, Menüs mit Pfeiltasten oder WASD und Enter, Fenster und randloses Vollbild mit F11, Esc beendet sofort. Mindestens ein ganzer Durchgang bis zu einem Ende mit echten Eingaben im sichtbaren WSLg-Fenster.
   - Echte Eingaben sind Tastendrücke und Mausbewegungen, die Windows dem sichtbaren, aktiven Fenster zustellt, in dem WSLg das Spiel zeigt (erkannt am Titel). Regel 8 aus `Auftrag\REGELN.md` gilt sinngemäß.
   - Vor jedem sichtbaren Lauf gilt die Anwesenheitsabfrage, die dir beim Start genannt wird. Du setzt ihr Ergebnis nie selbst. Fehlt es oder heißt es `fragen`, arbeitest du an anderem weiter und versuchst es später.
   - Statt selbst hinzusehen und hinzuhören, belegst du mit Messungen: Bilder aus dem sichtbaren Fenster (vom X-Server oder vom Windows-Bildschirm gelesen) sind dieselben wie die Bilder der Prüfschalter am selben Takt. Der Ton wird am Ausgang des Tonservers mitgeschnitten; er stimmt in Kanalreihenfolge und Pegel mit den Tonwerten überein, die das Spiel berechnet hat, hat keine Aussetzer, und die Zahl der Pufferunterläufe ist notiert. Ob es gut aussieht und klingt, beurteilt der Auftraggeber beim eigenen Playtest.
5. **Flüssig.** Im sichtbaren Lauf aus Punkt 4 mindestens 60 Bilder in jeder Sekunde über einen ganzen Durchgang, auf diesem Rechner gemessen; Median, P95 und Maximum der Bildzeiten notiert. Ein Bild zählt, wenn der X-Server seine Übernahme bestätigt hat. Das fertige 960 × 540-Bild darf das Anzeigesystem hochskalieren, wie `StretchDIBits` unter Windows. Liegt es unter 60, zeigst du mit derselben Bildfolge ohne Anzeige, ob das Spiel oder WSLg bremst.
6. **Windows-Fassung unberührt.** In einem frischen Klon ohne `Build\` und mit `FH_REMAKE=1` erzeugt `build.bat` weiterhin `Release\FloppyHorror.exe` und `Release\FloppyHorror.img` mit genau den Prüfsummen oben. `build.bat` und `Tests\` prüfen danach mindestens so viel wie vorher. Die v1-Dateien und `Status\GROESSE.md` bleiben unverändert; Größen der Linux-Fassung stehen in `Status\LINUX.md`.
7. **Ein Baubefehl.** Ein Befehl baut die Linux-Fassung aus den Quellen im Projekt. Zweimal gebaut in frischen Klonen ohne `Build\` und ohne die Linux-Datei ergibt beide Male eine Datei, die bytegleich mit der committeten ist. Die Werkzeuge wählst du. Im WSL-Ubuntu darfst du freie Pakete aus den offiziellen Ubuntu-Quellen installieren (`wsl -u root apt-get install …`); auf der Windows-Seite installierst du nichts. Was du installiert hast, steht in `Status\ENTSCHEIDUNGEN.md`.
8. **Anleitung und Bilanz.** `README.md` erklärt, wie man das Spiel unter Linux und auf dem Steam Deck startet und dass der Kernel 32-Bit-Programme ausführen können muss. Für Mac gibt es keine eigene Fassung, weil Apple-Silicon-Macs keinen x86-Prozessor haben; die README sagt das, nennt Wine als möglichen Weg für die Windows-Datei und sagt, dass das Projekt das nicht getestet hat. `Status\LINUX.md` enthält die Bilanz mit allen Punkten oben.

## Regeln

Es gelten die Regeln aus `Auftrag\REGELN.md` mit diesen Änderungen:

- Regel 2 und 4 für die Linux-Datei: wie in Punkt 1 und 2 oben statt der Windows-System-DLLs.
- Regel 5 gilt weiter: Dein Code berechnet jeden Bildpunkt, das System zeigt das fertige Bild nur an und darf es skalieren.
- Regel 6 gilt wie in Auftrag 1B: Die erzeugten Daten der Windows-Fassung werden mitbenutzt, nicht neu erfunden.
- Die Abnahme „für jeden Meilenstein“ in `REGELN.md` gilt nur, soweit sie in den Punkten oben steht. Die Meilensteine dieses Auftrags legst du zu Beginn selbst in `Status\LINUX.md` fest; `L<nummer>` zählt sie.
- **Dieselben Dateien.** Die Quelldateien mit Spiellogik, Welt, Bild und Ton sind für beide Fassungen dieselben Dateien im Repo. Eine übersetzte oder umgeschriebene Kopie der Spielquellen ist nicht erlaubt, auch keine, die ein Skript erzeugt. Neue Dateien gibt es nur für die Linux-Systemschicht und die Prüfwerkzeuge.
- **Am Spiel änderst du nichts:** keine neuen Inhalte, keine geänderten Regeln, Texte oder Bilder. Fehler im gemeinsamen Spielcode notierst du in `Status\FEHLLISTE.md` und behebst sie nicht.
- Im WSL darfst du ein eigenes Arbeitsverzeichnis unter `/tmp` anlegen, weil Läufe über `/mnt` langsam sind. Belege kopierst du nach `Build\`.
- **Öffentliches Repo:** Vor jedem Commit zeigen `strings` und `readelf`, dass die Linux-Datei keine Pfade außerhalb des Projekts und keine Benutzernamen enthält. Dasselbe gilt für alle Dateien, die du committest.

## Stand und Versionsstand

- Stand-Datei ist `Status\LINUX.md`. Sie beginnt mit der Kurzbilanz (was steht, was fehlt, die nächsten drei Schritte) und wird nach jedem abgeschlossenen Schritt nachgetragen, so dass eine neue Sitzung ohne Vorwissen weitermachen kann. `Status\STATUS.md` führst du nicht weiter. `Status\MODULE.md` nennt auch die neuen Dateien.
- Lokale Commits mit der Nachricht `L<nummer>: <kurzer Titel>`, die gebaute `Release\FloppyHorror-linux` wird mit committet. Kein Push.
- Ist jeder Punkt beurteilt und die Bilanz geschrieben, beginnst du keinen weiteren Auftrag.

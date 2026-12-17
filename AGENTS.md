# AGENTS.md – FloppyHorror

Diese Datei gilt für jeden Agenten, der in diesem Ordner arbeitet. Der Auftrag steht in `Auftrag\ASTRA_AUFTRAG.md`.

## Projekt

- Ein Horrorspiel in Ego-Sicht für Windows 11 (x64), geschrieben in Assembly.
- Das ganze Spiel ist eine einzige `.exe` mit höchstens **1.457.664 Bytes**. Das ist der nutzbare Platz einer formatierten 3,5-Zoll-Diskette mit 1,44 MB (FAT12: 2.880 Sektoren zu 512 Bytes, davon 33 für Bootsektor, zwei Dateitabellen und Hauptverzeichnis; es bleiben 2.847 Sektoren).
- „FloppyHorror“ ist nur der Name des Ordners. Den Namen des Spiels wählst du.

## Zu Beginn jeder Sitzung

Die Arbeit läuft in mehreren Sitzungen, weil das Nutzungslimit sie unterbricht. Jede Sitzung beginnt ohne Vorwissen, und jeder mitgeschleppte Text kostet Kontingent.

1. Lies `Status\STATUS.md` und mach dort weiter. Gibt es sie nicht, beginnst du mit Meilenstein 1.
2. Lies aus dem Auftrag den Abschnitt „Regeln“ und den Meilenstein, an dem du arbeitest.
3. Lies `Status\FEHLLISTE.md`.
4. Öffne Quelltext nur, soweit du ihn für den nächsten Schritt brauchst. `Status\MODULE.md` sagt dir, was wo steht.

Damit das trägt, hältst du diese Dateien so, dass ein Fremder mit ihnen allein weiterarbeiten kann, und so kurz, dass man sie jedes Mal ganz liest.

## Harte Grenzen

- **Nur in diesem Projektordner schreiben.** Die Programme von Visual Studio und des Windows SDK darfst du starten und ihre Dateien lesen.
- **Nichts installieren, nichts aus dem Netz laden.** Du arbeitest mit dem, was auf dem Rechner ist. Im Netz lesen (Dokumentation) ist erlaubt.
- **Keine Käufe, keine Dienste mit Kosten.**
- **Nichts nach außen:** kein Upload, kein Push, keine Nachricht, kein Konto.
- **Nichts löschen**, was du nicht selbst in diesem Projekt angelegt hast.
- **Keine Schlüssel oder Tokens** lesen oder schreiben.
- **Der Ordner wird später öffentlich.** Schreib in keine Datei Benutzernamen, Rechnernamen oder Pfade außerhalb des Projekts, außer den Werkzeugpfaden unten.
- **Maus und Tastatur des Rechners nicht steuern.** Am Rechner wird gleichzeitig gearbeitet. Du prüfst das Spiel über seine eigenen Prüfschalter (siehe Auftrag).

## Werkzeuge

- Assembler und Linker: MASM (`ml64.exe`) und `link.exe` aus Visual Studio 18 Community, dazu die Bibliotheken des Windows SDK. Sie stehen nicht im PATH.
- GETESTET am 17.12.2026 auf diesem Rechner, aus einer Batch-Datei im Projektordner:

  ```bat
  call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" >nul
  ml64 /nologo /c t.asm
  link /nologo /subsystem:windows /entry:main /nodefaultlib t.obj kernel32.lib
  ```

  Die Meldung, dass `vswhere.exe` nicht gefunden wurde, ist dabei normal. Ein Programm, das nur `ExitProcess` aufruft, wird so 2.048 Bytes groß.
- Hilfsskripte für Bauen, Messen und Prüfen dürfen in jeder Sprache geschrieben sein, die auf dem Rechner vorhanden ist (Batch, PowerShell, Python). Sie gehören nicht zum Spiel.

## Arbeitsweise

- **Ein Befehl baut, misst und prüft.** Viele kleine Aufrufe mit vollem Kontext sind das Teuerste an diesem Lauf.
- **Quelltext in kleinen Dateien nach Thema**, damit eine neue Sitzung nur lesen muss, was sie ändert.
- **Warnungen sind Befunde.** Warnungen von Assembler und Linker und Abweichungen in deinen eigenen Messungen kommen in die Fehlliste und werden geklärt, bevor es weitergeht.
- **Nie auf den Nutzer warten.** Stell keine Fragen und beende deinen Zug nicht, solange Arbeit offen ist. Hängt ein Teil fest: notieren, was du versucht hast, am nächsten Teil weiterarbeiten, später mit einem anderen Ansatz zurückkommen.
- Löscht oder sperrt der Virenschutz die `.exe`, ist das ein Befund für die Fehlliste, kein Grund, ihn zu umgehen.

## Statusdateien

Im Ordner `Status\`:

- `STATUS.md` – beginnt mit der Kurzbilanz: was steht, was fehlt, die nächsten drei Schritte. Darunter je Meilenstein eine kurze Tabelle: Abnahmekriterium, Nachweis, Urteil. Du schreibst sie am Ende eines Meilensteins und dann, wenn eine Sitzung absehbar endet. Kein Budget-Tagebuch.
- `MODULE.md` – je Quelldatei eine Zeile: was sie enthält.
- `FEHLLISTE.md` – was nicht ging und was offen ist. Erledigtes fliegt raus.
- `ENTSCHEIDUNGEN.md` – jede eigene Entscheidung mit einem Satz Begründung.
- `GROESSE.md` – Größe der `.exe` in Bytes nach jedem Meilenstein und wie viel davon auf welchen Teil entfällt.

Urteile sind nur: `ERFÜLLT`, `ERFÜLLT MIT ANMERKUNG`, `NICHT GEPRÜFT`, `BLOCKIERT`. Ohne Nachweis heißt es `NICHT GEPRÜFT`.

## Versionsstand

- Nach jedem Meilenstein ein lokaler Git-Commit mit der Nachricht `M<nummer>: <kurzer Titel>`, bei langen Meilensteinen Zwischen-Commits. Die gebaute `.exe` jedes Meilensteins wird mit committet (`Release\`). Kein Push.

## Sprache

- Statusdateien und Meldungen auf Deutsch. Quelltext, Kommentare, Dateinamen und `README.md` auf Englisch.

# AGENTS.md – FloppyHorror

Diese Datei gilt für jeden Agenten, der in diesem Ordner arbeitet. Im Ordner `Auftrag\` liegen die Aufträge, die einzeln vergeben werden (`AUFTRAG_1_ASSEMBLY.md`, `AUFTRAG_1B_AUSBAU.md`, `AUFTRAG_2_SHADER.md`, `AUFTRAG_3_C64.md`, `AUFTRAG_4_LINUX.md`), und die gemeinsamen Regeln (`REGELN.md`). Du arbeitest nur an dem Auftrag, der dir beim Start genannt wurde; `Status\STATUS.md` hält fest, welcher das ist.

## Projekt

- Ein Horrorspiel in Ego-Sicht, geschrieben in 32-Bit-x86-Assembly, der Prozessorfamilie der Disketten-Zeit. Es ist ein 32-Bit-Windows-Programm und läuft unter Windows 11.
- Das ganze Spiel ist eine einzige `.exe`. In Auftrag 1, 1B und 2 hat sie höchstens **1.457.664 Bytes**. Das ist der nutzbare Platz einer formatierten 3,5-Zoll-Diskette mit 1,44 MB (FAT12: 2.880 Sektoren zu 512 Bytes, davon 33 für Bootsektor, zwei Dateitabellen und Hauptverzeichnis; es bleiben 2.847 Sektoren).
- Das Spiel heißt **Floppy Horror**. Der Name steht fest.

## Zu Beginn jeder Sitzung

Die Arbeit läuft in mehreren Sitzungen, weil das Nutzungslimit sie unterbricht. Jede Sitzung beginnt ohne Vorwissen, und jeder mitgeschleppte Text kostet Kontingent.

1. Lies `Status\STATUS.md` und mach dort weiter. In Auftrag 4 ist die Stand-Datei `Status\LINUX.md`. Gibt es sie nicht, beginnst du mit Meilenstein 1 des genannten Auftrags.
2. Lies `Auftrag\REGELN.md` und aus dem laufenden Auftrag das Ziel und den Meilenstein, an dem du arbeitest. Die anderen Aufträge liest du nicht.
3. Lies `Status\FEHLLISTE.md` und, wenn vorhanden, `Status\AUSBAU.md`.
4. Öffne Quelltext nur, soweit du ihn für den nächsten Schritt brauchst. `Status\MODULE.md` sagt dir, was wo steht.

Damit das trägt, hältst du diese Dateien so, dass ein Fremder mit ihnen allein weiterarbeiten kann, und so kurz, dass man sie jedes Mal ganz liest.

## Harte Grenzen

- **Nur in diesem Projektordner schreiben.** Die Programme von Visual Studio und des Windows SDK darfst du starten und ihre Dateien lesen.
- **Nichts installieren, nichts aus dem Netz laden.** Du arbeitest mit dem, was auf dem Rechner ist. Einzige Ausnahme: In Auftrag 4 darfst du im WSL-Ubuntu freie Pakete aus den offiziellen Ubuntu-Quellen installieren. Im Netz lesen (Dokumentation) ist erlaubt.
- **Keine Käufe, keine Dienste mit Kosten.**
- **Nichts nach außen:** kein Upload, kein Push, keine Nachricht, kein Konto.
- **Nichts löschen**, was du nicht selbst in diesem Projekt angelegt hast.
- **Keine Schlüssel oder Tokens** lesen oder schreiben.
- **Der Ordner wird später öffentlich.** Schreib in keine Datei Benutzernamen, Rechnernamen oder Pfade außerhalb des Projekts, außer den Werkzeugpfaden unten.
- **Computersteuerung nur im Fenster des Spiels.** Am Rechner wird gleichzeitig gearbeitet. Andere Fenster und Programme bedienst du nicht, und das Spielfenster schließt du nach dem Probespielen wieder.

## Werkzeuge

- Assembler und Linker: der 32-Bit-MASM (`ml.exe`) und `link.exe` aus Visual Studio 18 Community, dazu die 32-Bit-Bibliotheken des Windows SDK. Sie stehen nicht im PATH.
- GETESTET am 17.12.2026 auf diesem Rechner, aus einer Batch-Datei im Projektordner:

  ```bat
  call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars32.bat" >nul
  ml /nologo /c /coff t.asm
  link /nologo /subsystem:windows /nodefaultlib t.obj kernel32.lib
  ```

  mit einer Quelle, die mit `.686`, `.xmm`, `.model flat, stdcall` beginnt, `ExitProcess proto :dword` erklärt und mit `end main` den Einstieg setzt. Die Meldung, dass `vswhere.exe` nicht gefunden wurde, ist dabei normal. Das Ergebnis ist ein 32-Bit-Programm (Maschinentyp 14C) mit 2.560 Bytes; SSE-Befehle wurden übersetzt.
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

- Nach jedem Meilenstein ein lokaler Git-Commit mit der Nachricht `M<nummer>: <kurzer Titel>` (in Auftrag 1B `E<nummer>: <kurzer Titel>`, in Auftrag 4 `L<nummer>: <kurzer Titel>`), bei langen Meilensteinen Zwischen-Commits. Die gebaute `.exe` jedes Meilensteins wird mit committet (`Release\`). Kein Push.

## Sprache

- Statusdateien und Meldungen auf Deutsch. Quelltext, Kommentare, Dateinamen und `README.md` auf Englisch.

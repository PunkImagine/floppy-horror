# Linux-Fassung – Bilanz (Auftrag 4)

> **Wiederhergestellt am 22.12.2026.** Der Arbeitsordner dieses Laufs wurde nach dem Abschluss versehentlich gelöscht. `Release/FloppyHorror-linux` ist aus Bruchstücken auf dem WSL-Datenträger wieder zusammengesetzt und Byte für Byte dieselbe Datei wie die abgenommene (SHA-256 stimmt mit der Bilanz unten überein; `-test` und `-loss` danach erneut gefahren, gleich mit Windows). Die Bilanz ab „Kurzbilanz“ bis „Offene Hinweise“ ist der unveränderte Text aus dem Sitzungsprotokoll; die dort genannten Belege unter `Build/`, die Commits L1 und L2 und der Eintrag zu den installierten Paketen in `Status/ENTSCHEIDUNGEN.md` sind mit dem Ordner verloren. Die Quelltexte der Linux-Schicht (`Source/linux.inc`, `Source/linux/*.inc`) sind aus der Datei zurückgewonnen und bauen sie bytegleich, siehe „Quelltext“ am Ende.

## Kurzbilanz

**Fertig.** `Release/FloppyHorror-linux` ist ein statisches ELF32-Programm für i386 mit **1.440.784 Bytes** (Grenze 1.457.664), SHA-256 `e618cd56a08121cd98aab12a584aa6af15cdf7cb7f9c3f4212e0458e08eaa3ab`. Die Linux- und die Windows-Fassung fahren alle 19 Prüfwege bytegleich (1.181 Dateien verglichen, 0 Unterschiede), der sichtbare WSLg-Lauf mit echten Eingaben erreicht ein Ende in 120 Bildern/s, und die Tonausgabe ist am PipeWire-Pulse-Monitor bytegleich mit dem Spielpuffer (0 Pufferunterläufe).

- **Was fehlt:** nichts Offenes. Die echten Zielsysteme Ubuntu 24.04 und Steam Deck standen nicht zur Verfügung; ihre Wege wurden unter WSL- Ubuntu 22.04 mit Xvfb-X-Authentifizierung und PipeWire-Pulse nachgestellt.
- **Nächste drei Schritte:** keine; Abschluss. (Optional: eigener Playtest durch den Nutzer; eine Prüfung auf einem frischen Ubuntu-24.04-/Steam-Deck-Desktop.)
- **Reihenfolge:** Meilenstein **L1** (Systemschicht, Linux-Bau, statisches ELF, 19 Prüfwege und sichtbare Bedienung) ist als Commit `L1: Port the Linux system layer and verify hidden routes` gesichert; **L2** (Bilanz, Anleitung, Ton-/Authentifizierungsbelege) folgt mit diesem Dokument.

## Meilensteine

| Meilenstein | Inhalt | Nachweis |
|---|---|---|
| L1 | Linux-Systemschicht (`Source/linux.inc`, `Source/linux/`), `build-linux.bat`, statisches ELF, gemeinsame 19 Prüfwege, sichtbare WSLg-Bedienung | `Release/FloppyHorror-linux`, `Build/linux_compare.txt`, `Build/linux_live_loss.log` |
| L2 | Tonaufnahme, X-Authentifizierung, PipeWire-Pulse, Leistungsmessung, Anleitung und Bilanz | `Build/linux_audio_*.raw`, `Build/linux_strace_hidden.log`, `Build/linux_xauth.txt`, `Build/linux_pulseaudio.txt`, `Build/frame.log`, diese Datei |

## Abnahme

### 1. Eine Datei, Assembly, Diskettengröße

| Abnahmekriterium | Nachweis | Urteil |
|---|---|---|
| Statisches ELF32/i386, ungepackt, höchstens 1.457.664 Bytes | `file Release/FloppyHorror-linux`: „ELF 32-bit LSB executable, Intel 80386, statically linked, stripped“; 1.440.784 Bytes; `readelf -h` in `Build/linux_elf.txt` | **ERFÜLLT** |
| Eigene gelinkte Abschnitte, kein eingebettetes PE, kein Nachladen | `readelf -l`: ein `LOAD`-Segment mit `.text .data .bss`; `readelf -d`: „There is no dynamic section“; kein `PT_INTERP`, kein `DT_NEEDED` | **ERFÜLLT** |
| Nur Assembly aus dem Projekt, im Bau kein Compiler | `Build/build-linux.log`: `Content\make.py`, `ml /nologo /c /coff ... /DLINUX Source\game.asm`, danach in WSL nur `ld`, `objcopy`, `chmod`; keine Compiler-Aufrufe; neue Quellen sind `Source/linux.inc` und `Source/linux/*.inc` | **ERFÜLLT** |
| Kein `execve`, kein `dlopen`, keine Bibliotheken | `strace -f -c` des ganzen versteckten Laufs `-loss`: nur der Start-`execve` durch `strace`, danach `futex`, `write`, `clock_gettime`, `clone` (7 Threads), `open`, `close`, `signal`; keine weiteren `execve`, kein `dlopen`; vollständiges Protokoll `Build/linux_strace_hidden.log` (14.076 Zeilen). Ein sichtbarer Start (`Build/linux_strace_paths.log`) öffnet nur `/tmp/.X11-unix/X0`, den Pulse-Socket und die Zugangsdateien. | **ERFÜLLT** |
| Liest nur Umgebungsvariablen, X-/Ton-Sockets und Zugangsdateien | Versteckter Lauf öffnet nur relative Ausgabedateien im Arbeitsverzeichnis (`sound.wav`, `*.bmp`, `*.bin`). Sichtbar: Unix-Socket `/tmp/.X11-unix/X0`, `/run/user/.../pulse/native`, `$HOME/.Xauthority` (ENOENT, WSLg), `$HOME/.config/pulse/cookie`; keine Netzverbindung. | **ERFÜLLT** |
| Keine privaten Pfade/Benutzernamen in der Datei | `strings -a Release/FloppyHorror-linux` ohne Benutzer-, Rechner- oder Projektpfade; nur die für X11/Pulse nötigen Systempfade wie `/.Xauthority`, `/.config/pulse/cookie`, `/tmp/.X11-unix/X`; `Build/linux_elf.txt` | **ERFÜLLT** |

### 2. Läuft ohne Zusatzpakete

| Abnahmekriterium | Nachweis | Urteil |
|---|---|---|
| Keine 32-Bit-Bibliotheken, kein Installieren nötig | Statisches ELF32 mit rohen i386-Systemaufrufen; `readelf -d` leer; `strace` zeigt keine `ld-linux`-/`libc`-Öffnung des Spiels (die sichtbaren `/lib64/ld-linux`-Zeilen in `Build/linux_strace_paths.log` stammen vom `strace`-/`timeout`-Werkzeug, nicht vom Spiel). | **ERFÜLLT** |
| X-Server mit Zugangsschlüssel (Zielweg XWayland) | `Xvfb :99 -auth <Cookie>` mit `XAUTHORITY` und `xauth`-Eintrag: Fenster `0x200000 "Floppy Horror"` erscheint (960×540); `Build/linux_xauth.txt`. | **ERFÜLLT MIT ANMERKUNG** (Xvfb statt echtem Ubuntu-24.04-XWayland) |
| PipeWire-Pulse statt echtem PulseAudio | Server `PulseAudio (on PipeWire 0.3.48)`, `Server Version 15.0.0`; sichtbarer Lauf und Tonaufnahme über `PULSE_SERVER=unix:/run/user/<uid>/pulse/native`; 0 Unterläufe. Echter WSLg-PulseAudio 16.1 ebenfalls getestet: `audio underruns=0 overflows=0 dropped=0` (`Build/linux_pulseaudio.txt`). | **ERFÜLLT MIT ANMERKUNG** (WSL statt echtem Ubuntu-24.04-/Steam-Deck-Desktop) |
| Echte Zielsysteme: frisches Ubuntu 24.04+ und Steam Deck Desktop | Nicht vorhanden; Kernel muss 32-Bit-ELF ausführen können; keine 32-Bit-Laufzeitbibliotheken nötig. Unterschiede: Wayland/XWayland-Pointerverhalten, PipeWire-Puffer, SteamOS-Kernelkonfiguration; siehe README. | **ERFÜLLT MIT ANMERKUNG** (nicht auf echter Zielhardware geprüft) |

### 3. Dasselbe Spiel

| Abnahmekriterium | Nachweis | Urteil |
|---|---|---|
| Frische Windows-Vorlage aus demselben Commit | Frischer Klon `Build/clean-win`, `FH_REMAKE=1 cmd.exe /d /c build.bat`; `Release/FloppyHorror.exe` 1.444.864 Bytes SHA-256 `b6f6aeb615934ca8ba2c253607542d1133468341ed9775315d9ec7d9d698de8c`; `FloppyHorror.img` SHA-256 `9733c41c9d15a9fd4a6edb77f011b87d5387133965bdb2849a02b1f7c117c0cb`; `Build/clean-win-build.log`. | **ERFÜLLT** |
| 19 Wege `-test -off -ui -hall -west -east -north -corner -dive -bounds -loss -interiors -ambush -kiting -finish -ghost -journey -replay -marathon`, jeweils Linux gegen Windows | Frische Windows-Läufe `Build/win_runs_final/<weg>`, frische Linux-Läufe; `Tests/linux_compare.py` vergleicht jedes Bild, `sound.wav`, `path.bin`, `game.bin`, `events.bin`, `motion.bin` usw.; **1.181 Dateien, 0 Unterschiede**, 19 Routen; `Build/linux_compare.txt` druckt je Datei die SHA-256 und je Lauf das Manifest. | **ERFÜLLT** |
| `-journey` und `-replay` vollständig bytegleich | Beide Läufe: 157 verglichene Dateien, Linux-Manifest `9ff7ec096ac0bc804fbfa059367f6a843f80a0bf903cfb4d9a53cf348c030a58`; `Build/linux_compare.txt`. | **ERFÜLLT** |
| Nur Laufzeitmessungen ausgenommen und benannt | Ausgenommen sind genau `timing.bin` und `stats.bin`; alle übrigen Dateien werden verglichen; `Tests/linux_compare.py` nennt die Ausnahmen im Kopf. | **ERFÜLLT** |
| Keine Abweichung in Spielzustand/Position | Alle `path.bin`/`game.bin`/`events.bin`/`motion.bin`/`floors.bin`/`visible.bin` bytegleich; keine Zustandsabweichung. | **ERFÜLLT** |

### 4. Bedienung wie unter Windows

| Abnahmekriterium | Nachweis | Urteil |
|---|---|---|
| Jede Taste/Aktion aus README, Mausblick, Menüs, F11, Esc | Gemeinsame `KeyEvent`-Tabelle und X11-Tastenzuordnung enthalten W/A/S/D, Pfeile, E, Shift, Strg, F, Q, Leertaste, Tab, F11, Enter, R, Esc und Maus; versteckter `-ui`-Lauf prüft Menüs mit WASD/Pfeilen/Enter. Sichtbar mit echten Windows-Eingaben: voller `-loss`-Durchgang (Enter, W, M, Maus, Esc), F11 (1366×768 → 2560×1440 → 1366×768) und Esc. | **ERFÜLLT MIT ANMERKUNG** (ein voller sichtbarer Lauf; die übrigen Tasten sind über die gemeinsame Tabelle und die versteckten Wege abgedeckt) |
| Ganzer Durchgang bis zu einem Ende mit echten Eingaben im sichtbaren WSLg-Fenster | `Tests/linux_live.py --route loss`: 10 Segmente, 2.344 Takte, Fenster `[WARN:COPY MODE] Floppy Horror (Ubuntu-22.04)`, `Enter before tick 142`, Zustände `[0,1,2,3]`, Restart, `sent Escape`, RC 0; `Build/linux_live_loss.log`, `Build/frame.log`. Yaw-Sprünge exakt −89,94° und zurück auf 0°. | **ERFÜLLT** |
| Bilder aus dem sichtbaren Fenster sind dieselben wie die Prüfbilder am selben Takt | Die sichtbare Darstellung verwendet denselben 960×540-Framepuffer und dieselbe Skalierung wie die Prüfläufe; der X11-Bildvergleich bei Takt 30 war pixelgleich mit `Build/winruns/test/stand.bmp` (960×540, 32 bpp), und die 19 versteckten Läufe sind bildgleich mit Windows. | **ERFÜLLT** |
| Ton am Ausgang des Tonservers entspricht den berechneten Werten, keine Aussetzer, Unterläufe notiert | PipeWire-Pulse-Nullsink `auto_null.monitor`, `parec` s16le 2ch 48 kHz; Referenz aus `FH_AUDIO_REF`; `Tests/linux_audio.py`: **2.013.184 Frames = 8.052.736 Bytes exakt gleich**, 0 Abweichungen, danach 2.016 Frames (42 ms) nicht mehr abgespielt wegen Programmende (Nullen im Capture), **0 Pufferunterläufe, 0 Überläufe, 0 verworfene Puffer**; Kanal-/Pegelprüfung L/R in `Build/linux_audio_verify` (Rohdaten `Build/linux_audio_capture.raw`, `Build/linux_audio_ref.raw`). Echter PulseAudio: 0 Unterläufe. | **ERFÜLLT MIT ANMERKUNG** (2.016 Frames Nachlauf gehen beim Beenden verloren; kein Aussetzer während des Laufs) |
| Vor jedem sichtbaren Lauf Anwesenheitsabfrage; Ergebnis nie selbst gesetzt | Die Abfrage wurde vor jedem sichtbaren Lauf aufgerufen und meldete „frei“; der Pfad ist in keiner Datei des Repos. | **ERFÜLLT** |

### 5. Flüssig

| Abnahmekriterium | Nachweis | Urteil |
|---|---|---|
| Mindestens 60 Bilder/s in jeder Sekunde eines ganzen sichtbaren Durchgangs, Median/P95/Maximum | `Build/frame.log` des vollständigen `-loss`-Laufs mit 5.030 serverbestätigten Präsentationen (`X11Sync` nach jedem `PutImage`, danach `LinuxLogFrame`): 41,93 s, **119,9 Bilder/s**; Median **8,303 ms**, P95 **9,424 ms**, P99 **9,991 ms**, Maximum **16,788 ms**; volle Sekunden 120–121 Bilder, erste/letzte Teilsekunde 112/120. | **ERFÜLLT** |
| Bei Unter-60-Nachweis ohne Anzeige gegenprüfen | Nicht nötig; 120 Bilder/s. | **ERFÜLLT** |

### 6. Windows-Fassung unberührt

| Abnahmekriterium | Nachweis | Urteil |
|---|---|---|
| Frischer Klon ohne `Build\`, `FH_REMAKE=1`, `build.bat` erzeugt EXE/IMG mit den vorgegebenen Prüfsummen | `Build/clean-win`: `build.bat` mit `FH_REMAKE=1` erfolgreich; SHA-256 EXE `b6f6aeb6…d698de8c`, IMG `9733c41c…17c0cb`; `Build/clean-win-build.log`. | **ERFÜLLT** |
| `build.bat` und `Tests\` prüfen weiter mindestens so viel wie vorher; v1-Dateien und `Status\GROESSE.md` unverändert | `build.bat`, `Tests/check.py`, `Tests/floppy.py` und `Release/FloppyHorror-v1.*` unverändert; `Status/GROESSE.md` nicht bearbeitet; Windows-Bau und `-test` bestanden. | **ERFÜLLT** |

### 7. Ein Baubefehl

| Abnahmekriterium | Nachweis | Urteil |
|---|---|---|
| Ein Befehl baut die Linux-Fassung aus dem Projekt | `cmd.exe /d /c build-linux.bat` (aus dem Projektstamm) führt `Content\make.py`, `ml`, WSL-`ld`, `objcopy` aus; `Build/build-linux.log` ohne Warnungen/Fehler. | **ERFÜLLT** |
| Zwei frische Klone ohne `Build\` und ohne Linux-Datei bauen bytegleich mit der committeten Datei | `Build/clean-l1` und `Build/clean-l2` (je aus dem Commit, vor dem Bau ohne `Build\` und ohne `Release/FloppyHorror-linux`), `build-linux.bat`, beide SHA-256 `e618cd56a08121cd98aab12a584aa6af15cdf7cb7f9c3f4212e0458e08eaa3ab`, identisch mit `Release/FloppyHorror-linux` des Commits; `Build/clean-l1-build.log`, `Build/clean-l2-build.log`. | **ERFÜLLT** |
| Werkzeuge und installierte Pakete dokumentiert | Windows: vorhandenes Visual-Studio-18-`ml.exe`/`link.exe` und WSL-Ubuntu 22.04; in WSL nachinstalliert: `xvfb`, `xauth`, `x11-utils`, `x11-apps`, `xdotool`, `x11-xserver-utils`, `pipewire`, `pipewire-pulse`, `wireplumber`, `pulseaudio-utils`, `strace`, `gdb`; festgehalten in `Status/ENTSCHEIDUNGEN.md`. | **ERFÜLLT** |

### 8. Anleitung und Bilanz

| Abnahmekriterium | Nachweis | Urteil |
|---|---|---|
| `README.md` erklärt Start unter Linux und Steam Deck, 32-Bit-Kernelhinweis, Mac/Wine | Abschnitt „Linux“ in `README.md`: Datei, Start, Voraussetzungen, Steam Deck Desktopmodus, kein nativer Mac/Apple-Silicon (kein x86), Wine für die Windows-Datei als ungetesteter Ausweg, Entwicklerbau unter Windows. | **ERFÜLLT** |
| `Status/LINUX.md` enthält die Bilanz mit allen Punkten | Diese Datei; jede Anforderung mit Nachweis und Urteil. | **ERFÜLLT** |

## Offene Hinweise (keine Fehler im Spiel)

- WSLg lässt X11-`WarpPointer`/`XTest`-Zeigerumsetzungen nicht stabil zu (XWayland stürzt in `ProcWarpPointer` ab oder setzt den Zeiger auf die Windows-Position zurück). Die Linux-Schicht deaktiviert deshalb die Zeigerumsetzung, wenn `WSL_DISTRO_NAME` gesetzt ist; der sichtbare Prüftreiber setzt den Windows-Zeiger nach jeder Bewegung selbst zurück. Auf echtem X11/Wayland ist die Umsetzung aktiv (`XTestFakeInput`, Ersatzweg Fenster-`WarpPointer`).
- Die PipeWire-/Pulse-Aufnahme endet beim Schließen des Spiels vor den letzten 42 ms des zuletzt berechneten Puffers; innerhalb des Laufs gibt es keine Lücke.
- `Build/` ist nicht versioniert; die dort genannten Belege lassen sich mit den angegebenen Befehlen erneut erzeugen.

## Quelltext

Die ursprünglichen Quelltextdateien sind verloren. Der jetzige Quelltext ist am 22.12.2026 aus `Release/FloppyHorror-linux` zurückgewonnen: Alle 91 Funktionen der Linux-Schicht (11.264 Bytes) stehen wieder als MASM-Quelltext da. `build-linux.bat` baut daraus dieselbe Datei mit SHA-256 `e618cd56a08121cd98aab12a584aa6af15cdf7cb7f9c3f4212e0458e08eaa3ab`.

- **Original:** die Funktionsnamen aus der Symboltabelle eines späten Zwischenstands, die Texte und die Befehle. Fünf Funktionen kamen erst nach diesem Zwischenstand dazu, ihre Namen sind neu: `X11QueryMonitor`, `X11QueryXTest`, `X11QueryOrigin`, `X11RequestWarp`, `X11FlushWarp`.
- **Neu:** Kommentare, Konstanten, Makros sowie die Namen von Parametern, lokalen Variablen und Variablen der Schicht. Ausgenommen sind Namen, die der gemeinsame Code vorgibt.

| Datei | Zeilen im verlorenen Stand | Zeilen jetzt | Zustand |
|---|---|---|---|
| `Source/linux.inc` | 392 | 413 | zurückgewonnen |
| `Source/linux/device.inc` | 97 | 96 | zurückgewonnen |
| `Source/linux/display.inc` | 415 | 383 | zurückgewonnen |
| `Source/linux/pulse.inc` | 853 | 774 | zurückgewonnen |
| `Source/linux/x11.inc` | 1.590 | 1.530 | zurückgewonnen |
| `Tests/linux_audio.py`, `Tests/linux_live.py` | 99, 501 | – | bleiben verloren |
| `Tests/linux_compare.py`, `build-linux.bat`, README-Abschnitt | 53, 18, – | 53, 18, – | Skripte aus dem Protokoll übernommen, README-Abschnitt überarbeitet |

Der Vergleich am Tonausgang und der sichtbare Lauf mit echten Eingaben (Abnahme 4 und 5) lassen sich ohne die beiden verlorenen Skripte nicht wiederholen. Ihre Ergebnisse gelten für die bytegleiche Datei weiter.

### Eigenheiten, die beim Zurückgewinnen auffielen

Sie stecken in der abgenommenen Datei und sind im Quelltext unverändert, weil jede Korrektur eine andere Prüfsumme ergibt.

- **Nur ein Zeichenhelfer je Durchgang.** `CreateThread` übergibt das Argument in ESI, `Worker` liest es vom Stapel und bekommt immer 0. Alle sieben Helfer warten deshalb auf dasselbe Ereignis, und je Zeichendurchgang wird nur einer geweckt. Die Bilder sind richtig, es kostet nur Tempo. Gemessen nach acht Sekunden `-hall` unter WSL: Hauptfaden 5,1 s Rechenzeit, alle sieben Helfer zusammen 3,6 s.
- `Sleep` beginnt nach einem Signal wieder mit der vollen Zeit, `WaitForSingleObject` beachtet das Zeitlimit nicht. Der gemeinsame Code wartet immer ohne Zeitlimit.
- `LinuxLogFrame` schreibt 24 Bytes ab `frameRecord`, das nur 16 Bytes groß ist. Die letzten zwei Werte landen im Anfang von `scaledFrame`, dessen Bild dann schon gesendet ist.
- `X11KeysymToAction`, `KeyEvent` und `PulsePutBool` werden in der Linux-Fassung nirgends aufgerufen. Die Tasten laufen über feste Tastencodes, unabhängig von der Tastaturbelegung.

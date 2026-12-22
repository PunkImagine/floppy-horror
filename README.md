# Floppy Horror

![The title screen: the attendant waits at the edge of the diving pool](Docs/Title.png)

**[Download FloppyHorror.exe](https://github.com/PunkImagine/floppy-horror/raw/main/Release/FloppyHorror.exe)** for Windows 11 · 1,444,864 bytes · one file, nothing to install

A first-person horror game that fits on a 1.44 MB floppy disk. The program is 32-bit x86 assembly and the processor draws every pixel itself, without the graphics card. An AI model wrote it for a video on the PunkImagine YouTube channel.

**Video (German):** the link follows when the video is online.

> **Auf Deutsch:** Das ist das Horrorspiel aus unserem Video. Zum Spielen reicht die eine Datei `FloppyHorror.exe` oben: herunterladen, doppelklicken, „Spielen“. Das Spiel ist auf Deutsch. Windows warnt beim ersten Start, weil die Datei nicht signiert ist; was dann zu tun ist, steht im nächsten Abschnitt. Hier liegen auch der Quelltext, die Aufträge an die KI (Ordner `Auftrag`) und ihre Statusberichte (Ordner `Status`).

**Before you start:** the game has sudden loud sounds, flashes and flickering light.

## Windows will warn you

The file is not signed, so Windows does not know who made it. On first start you will probably see "Windows protected your PC". Click **More info**, then **Run anyway**. In German: *Weitere Informationen*, then *Trotzdem ausführen*.

If Smart App Control is on, Windows may block the file without offering a button, and a virus scanner may object as well. Please don't turn off your protection for a game. You can compare the checksum first, or build the file yourself from the source below.

```powershell
Get-FileHash .\FloppyHorror.exe
```

SHA-256: `b6f6aeb615934ca8ba2c253607542d1133468341ed9775315d9ec7d9d698de8c`

## Controls

Open the three valves **A**, **B** and **C**, then go back to the red **AUSGANG** sign. That is the first of nine areas. The signs and hints are in German.

| Input | Action |
|---|---|
| W A S D or arrow keys | Walk |
| Mouse | Look around |
| E or left mouse button | Use, read, go through a marked exit. Hold it on a valve until the wheel turns blue. |
| Shift / Ctrl | Sprint / walk quietly |
| F | Flashlight. He sees it from far away. |
| Q | Hide, or leave the hiding place |
| Space | Whistle. Stops him briefly at close range and gives you away. |
| Tab | Floor plan. The game does not pause. |
| F11 | Fullscreen |
| Esc | Quit at once |

After a loss, **Enter** retries the current area and **R** restarts the whole game.

<details>
<summary>Stuck in the therapy pool (Bewegungsbad)? Spoiler</summary>

When the screen says "BELICHTET. WEITER!", the puzzle is solved. Go to the hatch in the middle room and press **E**. The floor plan calls it *Maschinenhaus*.

</details>

## Linux

[Download FloppyHorror-linux](https://github.com/PunkImagine/floppy-horror/raw/main/Release/FloppyHorror-linux) (1,440,784 bytes), then:

```sh
chmod +x FloppyHorror-linux
./FloppyHorror-linux
```

SHA-256: `e618cd56a08121cd98aab12a584aa6af15cdf7cb7f9c3f4212e0458e08eaa3ab`

It is a static 32-bit x86 program. It needs no extra libraries, but the kernel must be able to run 32-bit programs, and it needs X11 or XWayland for the window and PulseAudio or PipeWire for sound.

It has only been tested in WSL, the Linux that runs inside Windows, and the only game played there in a visible window was a short one that ends in a loss. **Nobody has tried it on a real Linux PC or a Steam Deck yet.** If you do, please open an issue and tell us what happened.

There is no Mac version. Macs with Apple silicon have no x86 processor. The Windows file might run there with Wine; we have not tested that.

## The floppy

[FloppyHorror.img](Release/FloppyHorror.img) is an image of a 1.44 MB disk (FAT12) with the game on it. A formatted disk has room for 1,457,664 bytes, and the game uses 99.12 % of them. You don't need the image to play. We checked it as a file; it has not been written to a real floppy.

The first version was much smaller: [FloppyHorror-v1.exe](Release/FloppyHorror-v1.exe) has 95,744 bytes, 6.57 % of the disk. It is tagged `v1-95kb`.

## Build it yourself

You need Visual Studio 18 Community with the x86 C++ build tools (they include the assembler `ml.exe`), the Windows SDK, and Python 3 with [NumPy](https://numpy.org/). In the repository folder:

```powershell
cmd.exe /d /c "build.bat"
```

This computes the pictures and sounds, assembles and links the game, runs a hidden test walk and writes the EXE and the disk image to `Release`. With Python 3.13 and NumPy 2.3.2 a fresh clone gives exactly the checksums of the files in this repository.

`build-linux.bat` builds the Linux file. It also needs WSL with Ubuntu and `binutils`.

Every test switch and the full test suite are in the [manual](Docs/MANUAL.md).

## How it was made

The commit history is the real one, order by order. Only the author line and a few private words were cleaned before publishing, which gave every commit a new number. The status files still quote the old numbers, so each number they mention exists here as a tag.

| Who | What |
|---|---|
| PunkImagine | Idea, rules, decisions and a first playtest |
| Claude Fable 5.2 and Claude Opus 5.5 (Anthropic) | Helped to write the orders in [`Auftrag`](Auftrag/) |
| GPT-6.3 Astra (OpenAI), in Codex | The whole Windows game: assembly, pictures, sounds, story, tests |
| DeepSeek V4.1 Flash 1214 | The Linux layer: window, input, sound output and threads. The game code stays the same. |
| Claude Opus 5.6 (Anthropic) | Checked the results, restored the Linux file and its source (see below), prepared this repository |

* **Order 1** asked for a game of *at most* 1,457,664 bytes. Astra stopped at 95,744.
* **Order 1B** asked for at least 95 % of the disk and banned filler. The result is the current game.
* Astra worked for a little under nine hours, spread over 3 days and 19 hours, because a ChatGPT Plus plan has usage limits.
* **Order 4** was the Linux version: 3 hours and 18 minutes without further input, 4.41 US dollars.
* Orders 2 (shaders) and 3 (Commodore 64 size) were written but never started.

**Is it all assembly?** The program is: no C, no engine, no runtime library, only what Windows brings along. The machine code is about 100 KB. Roughly nine tenths of the file are pictures, surfaces, water light and sounds, computed by Python scripts the AI wrote ([`Content`](Content/)). There are no recordings, photos, fonts or assets from anyone else.

**The Linux source.** A working folder was deleted by mistake before the source files of the Linux layer had been saved. The finished program was put back together from fragments on the disk and has the same checksum as the tested one.
The source in `Source/linux.inc` and `Source/linux/` was then recovered from that program and builds exactly the same file.

## What has not been tested

* A person playing the game from start to finish. Our playtest got as far as the fourth of nine areas. The complete runs to both endings were made on Windows by a script that sends real key presses and mouse movements.
* A complete game on Linux in a visible window. There, real key presses and mouse movements only played a run of about 42 seconds that ends in a loss. The complete runs on Linux were hidden test runs without window or sound output; their pictures and sound data are identical to the Windows version.
* Other PCs. The frame rate (at least 119 images in every second at 2560 × 1440, drawn internally at 960 × 540) was measured on one machine, by the AI itself.
* Real Linux PCs, the Steam Deck, and Wine.
* A real floppy disk.

The [status reports](Status/) are in German and contain spoilers.

## License

[MIT](LICENSE), for the code and for all pictures, sounds and texts in the game.

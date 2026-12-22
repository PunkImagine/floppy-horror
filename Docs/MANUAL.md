# Floppy Horror: manual and test reference

> This is the README the AI models wrote while they built the game. The [front page](../README.md) is
> the short version for players. This one has every test switch and every check.

The clock at Stadtbad Ost has stopped at 03:15. You hear a whistle from the far end of the pool. You still have the whistle in your hand.

![The title screen, with the attendant at the edge of the diving pool](Title.png)

Floppy Horror is a first-person horror game for Windows 11 written in 32-bit x86 assembly. The current [executable](../Release/FloppyHorror.exe) occupies **1,444,864 bytes**. It fits on a single formatted 1.44 MB floppy with 25 data sectors left. There is also a [Linux build](#linux) from the same sources.

Nine connected areas take you from the public pool to the machinery below the diving tower and back to the ticket windows. Someone in lane 17 called for help after the attendant logged an empty pool. Recover the record and decide who takes the next shift. There are two endings.

## Play

Double-click [FloppyHorror.exe](../Release/FloppyHorror.exe) and press **Enter** on **Spielen**. Select **Steuerung** for the controls or **Beenden** to quit. You can copy that one file anywhere. The target is a Windows 11 PC with 32-bit x86 application support, an i686-compatible CPU with x87 and SSE2, a keyboard and a mouse. Stereo headphones help you locate footsteps.

Open the three valves in any order, then retrace your steps to the red **AUSGANG** sign behind your starting position. Face each wheel and hold **E** until the bar fills and the wheel turns blue. A half-finished turn unwinds when you let go.

The signs and prompts are in German. **A** is in the changing rooms (*Umkleide*) to the west, **B** in the showers (*Duschen*) to the east and **C** in the filter plant (*Filter*) beyond the diving tower.

The turnstile opens onto the lost property office. Look for red light and hold **E** to read the first clue. Keep watching the short instruction at the bottom of the screen. The map legend changes in each area. Sound carries through some walls, and the next person you encounter may react to light differently. The game has sudden loud sounds, flashes and close encounters.

| Input | Action |
|---|---|
| W A S D or arrow keys | Walk forward, left, back or right. In a menu, change the highlighted option. |
| Mouse | Look around |
| E or left mouse button | Hold to turn a valve or inspect a document. Press to operate equipment or go through a marked exit. |
| Shift | Sprint while you have breath left |
| Ctrl | Walk quietly |
| F | Toggle the flashlight. The attendant can spot the beam from much farther away. |
| Q | Hide or leave cover. Watch the blue squares on the floor plan. The lamp goes out when you hide. |
| Space | Blow the whistle. It stops the attendant briefly at close range and gives away your position. It takes 20 seconds to recharge. Wired horns can also carry a call. |
| Tab | Hold to see the floor plan. The hunt continues. |
| F11 | Switch between windowed and borderless fullscreen |
| Enter | Confirm a menu choice or leave the controls page. After a loss, retry the current area. After a win, start over. |
| R | Restart the whole game from a win or loss screen |
| Esc | Quit |

To pull a lifebuoy in, face it and step backwards. Aim the centre of your view at the minute marks on the clock. At the strip viewer hold **E**, select a strip with **A/D**, and move it with **W/S**. Release **E** to step away. You keep the alignment until the area resets.

The attendant gains speed in a chase. Break the line of sight, cut your light and listen before turning a wheel. A locker, curtain or bank of pipes can hide you. If the warning turns red, he saw you get in. Get out and use the whistle while he is close.

## What fits on the disk

[FloppyHorror.img](../Release/FloppyHorror.img) is a 1,474,560-byte FAT12 **data disk**. Open it with a FAT-capable archive reader to extract the same executable. Its short name is `FLOPPY~1.EXE`. You can play directly from the standalone EXE without a disk drive, emulator or installer.

Of the 2,880 sectors, 33 hold the boot sector, two allocation tables and the root directory. The limit is **2,847 × 512 = 1,457,664 bytes**. The release uses 2,822 data sectors. The second build without diagnostics measures **1,422,336 bytes**, or 97.58% of the usable space. Runtime memory holds the generated textures, lighting, geometry and audio buffers.

The original 95,744-byte release remains available as [FloppyHorror-v1.exe](../Release/FloppyHorror-v1.exe) and [FloppyHorror-v1.img](../Release/FloppyHorror-v1.img), identical to the files at tag `v1-95kb`. [Matching views](../Status/Bildpaare/) show the original scene and the new game with the flashlight on and off.

The project rules require one unpacked PE32 executable, original assembly code and Windows system libraries only. There is no C runtime, network access or external game data. The diagnostic routes count toward the same size limit.

* Assembly builds the rooms, lettering, character meshes, common materials and room lighting at startup. Eight workers, including the main thread, take turns claiming bands of a 960 × 540 image and its half-resolution reflection. Windows GDI displays the finished pixels.
* The game advances at 60 simulation steps per second. Each step synthesizes 800 stereo sample pairs at 48 kHz. The live game sends them to `waveOut`.
* The attendant pursues by sight and sound. Its routes and the floor plan come from the same collision geometry.
* The [content tools](../Content/) draw the nine documents, model eight surface finishes, trace four animated light fields through water and synthesize nine sound cues. Everything is original. The assembler reads the results as data. The game decodes the palette indices with edge prediction and Huffman coding and streams four-bit audio differences into the stereo mix.

[The size report](../Status/GROESSE.md) includes in-game comparisons at half the storage budget. The pictures and sound clips contain **spoilers**.

## Linux

[FloppyHorror-linux](../Release/FloppyHorror-linux) is a static 32-bit x86 executable (ELF32, i386) of **1,440,784 bytes**, built from the same assembly sources and game data as the Windows version. It talks to the kernel, the X server and the sound server directly and needs no 32-bit libraries and no installer.

```sh
chmod +x FloppyHorror-linux
./FloppyHorror-linux
```

It needs a kernel that runs 32-bit x86 programs, an X11 or XWayland server with 32 bits per pixel and, for sound, PulseAudio or PipeWire with its PulseAudio service. Keyboard, mouse, menus, F11 and Esc work as described above. The keys keep their position on the keyboard whatever the layout is.

The intended systems are a current Ubuntu desktop (24.04 or newer) and the Steam Deck in Desktop Mode. The game has been verified under WSL with Ubuntu 22.04, **not on those systems themselves**. Under WSL the game leaves the mouse pointer where it is instead of recentring it, because WSLg does not support that reliably. Steam Deck Game Mode is not supported. There is no native Mac build, since Apple Silicon has no x86 processor. Running the Windows EXE with Wine is untested.

To build the Linux version, run this from the repository root on Windows

```powershell
cmd.exe /d /c "build-linux.bat"
```

The script builds the original media, assembles the game with the same x86 MASM as the Windows version and calls `ld` and `objcopy` in WSL. On top of the Windows requirements it needs WSL with a Linux distribution that has `binutils`. The system layer is in [Source/linux.inc](../Source/linux.inc) and [Source/linux](../Source/linux/). `build.bat` does not use it.

The 19 hidden routes in the table below also run on Linux, that is every switch except `-vsync`, `-screen` and `-pace`. To compare a hidden run byte for byte, start both executables with the same switch, each from its own empty directory, and pass the two directories to `python -B Tests\linux_compare.py WINDOWS_DIR LINUX_DIR`. It leaves out `timing.bin` and `stats.bin`, which hold run-time measurements. [Status/LINUX.md](../Status/LINUX.md) contains the verification record and the known differences.

## Build and verify

Use the Visual Studio 18 Community x86 MASM and linker tools, a Windows SDK with x86 import libraries and Python 3 on `PATH` with [NumPy](https://numpy.org/) (BSD-3-Clause). Tested with Python 3.13 and NumPy 2.3.2. From the repository root in PowerShell, run

```powershell
cmd.exe /d /c "build.bat"
```

The script builds the original media from source, loads `vcvars32.bat`, assembles [Source/game.asm](../Source/game.asm), links the EXE, measures the PE sections and checks the imports. It runs a hidden walk, checks the images, sound and positions, creates the disk and compares the extracted file byte for byte. It leaves both deliverables in `Release`. `Build/press` caches generated records by source content and verifies their checksums. Set `FH_REMAKE=1` to regenerate everything. A clean checkout needs no cached files. If you already have the x86 developer environment loaded, set `FH_DEV_ENV=1` to skip setup.

For the full unattended suite, run

```powershell
cmd.exe /d /c "build.bat --all"
```

The suite uses a hidden window and a full-size memory surface. It leaves raw evidence in separate timestamped directories under `Build`. Allow 6 GB of free space per suite. The suite also runs the assembly simulation with paired successful and unsuccessful attempts, checks all static surface bounds and replays a fast route one tick at a time. The build also measures `Build/content.exe`, a second link of the same assembly sources with the test code and data excluded.

To repeat selected routes without rebuilding, run, for example,

```powershell
python -B Tests\check.py -journey -replay
```

| Switch | What it exercises |
|---|---|
| `-test` | Standing, walking and approaching the ticket booth |
| `-off`, `-ui` | Same three views in the dark, or menu navigation and controls |
| `-interiors` | Visit all 20 hiding places in one continuous escape through all nine areas |
| `-ambush`, `-kiting` | Get caught after a witnessed entry, or by trying to outrun the attendant |
| `-ghost` | Repeat the escape with a different time on the title screen to check the timing of apparitions |
| `-hall` | Pool, diving tower and bench contact, with every frame rendered |
| `-west`, `-east`, `-north` | Changing rooms, showers and filter plant |
| `-corner`, `-bounds` | Hiding behind a pillar, sliding along walls, sprinting into a grab |
| `-dive` | Reaching the diving tower early and watching the attendant approach from the other side |
| `-loss` | Chase, grab, drowning and restart |
| `-finish`, `-journey` | Two valve orders, both final decisions and a restart |
| `-replay` | Every frame of the longer escape. Pair it with `-journey` to compare images, sound and game state. |
| `-marathon` | Twenty consecutive rounds with all six valve orders, ten wins alternating between the two endings, ten losses and twenty restarts |
| `-vsync` | Hidden hall run with a desktop compositor wait after each frame |
| `-screen`, `-pace` | **Visible fullscreen.** Unpaced GDI output or a `DwmFlush` wait after each frame. Any user input interrupts the run. |

The last two rows are optional and excluded from `--all`. Probes run without speaker playback and feed scripted key states and mouse deltas into the normal simulation. Longer routes normally sample frames while retaining every simulation step and audio sample. Only continuous rendering runs report frame rates. The timings cover rendering and presentation up to the Windows API. Physical monitor scanout is unmeasured.

You can also pass a single switch directly to the EXE from an empty writable directory. It creates BMP captures, `sound.wav` and binary traces there. It refuses to overwrite an existing capture. Normal play writes no files.

### Separate checks

* `python -B Tests\captures.py ON OFF` refreshes the comparison images. Substitute the directory names printed for `-test` and `-off`. The original EXE is checked against the Git tag first.
* `python -B Tests\budget.py --render FINISH` takes the name of a `-finish` run and builds four comparison games under `Build`. Pass their four directory names to `python -B Tests\evidence.py` to recreate the image and audio excerpts.
* `python -B Tests\report.py` checks both disk images, the original tag, the two link maps and the published size tables. Supply the same four comparison directories as for `evidence.py` to also verify every reported measurement and reproduce all 38 image and sound excerpts byte for byte. This check needs the repository with its `v1-95kb` tag and the results of a local build.
* `python -B Tests\rehearse.py` runs the navigation driver against the simulation with delayed controls. It compares short glances with two seconds per map and four seconds per document. These are voluntary reading times in a simulation. The script opens no game window.
* `Tests/live.py` is a separate foreground test for an idle, released workstation. It requires a positive presence check on standard input and launches the normal game with no arguments. It sends real keyboard and mouse input only while the game owns focus and stops on outside input. It records input times and reads a one-way journal of completed GDI presentations. `full` exercises the controls and returns to play after winning. `alternate` checks both ways to restart after a loss in the therapy pool, runs through the 1,000-second clock change and takes the other exit. `quit` and `smoke` check the quit options. These tests are excluded from the build.
* `python -B Tests\cputime.py -hall` or `-replay` records the game’s CPU time, the total system CPU time and the frame count about once a second during a hidden run. Foreground tests also log these counters in `cpu.csv` without inspecting other processes. Frame pacing uses the separate per-frame journal.
* `python -B Tests\presentation.py RUN full` reads a saved foreground run and writes a CSV for every complete second. It also checks sliding one-second intervals. Use `alternate` instead of `full` for the other ending.

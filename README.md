# Floppy Horror

The clock at Stadtbad Ost has stopped at 03:15. You hear a whistle from the far end of the pool. You still have the whistle in your hand.

![The original title screen, with the attendant at the edge of the diving pool](Docs/Title.png)

Floppy Horror is a short first-person horror game for Windows 11, written in 32-bit x86 assembly. The entire game fits in **95,744 bytes**. Even the title image above is larger than the executable that draws it.

## Play

Double-click [FloppyHorror.exe](Release/FloppyHorror.exe) and press **Enter**. You can copy that one file anywhere. The target is a Windows 11 PC with 32-bit x86 application support, an i686-compatible CPU with x87 and SSE2, a keyboard and a mouse. Stereo headphones help you locate footsteps.

Open the three valves in any order, then retrace your steps to the red **AUSGANG** sign behind your starting position. Face each wheel and hold **E** until the bar fills and the wheel turns blue. A half-finished turn unwinds when you let go.

The signs and prompts are in German. **A** is in the changing rooms (*Umkleide*) to the west, **B** in the showers (*Duschen*) to the east and **C** in the filter plant (*Filter*) beyond the diving tower.

| Input | Action |
|---|---|
| W A S D or arrow keys | Walk forward, left, back or right |
| Mouse | Look around |
| E or left mouse button | Hold to turn a valve. Use at the exit to leave. |
| Shift | Sprint while you have breath left |
| Ctrl | Walk quietly |
| Space | Blow the whistle. It stops the attendant briefly at close range and gives away your position. It takes 20 seconds to recharge. |
| Tab | Hold to see the floor plan. The hunt continues. |
| F11 | Switch between windowed and borderless fullscreen |
| Enter | Start from the title or play again after either ending |
| R | Restart after either ending |
| Esc | Quit |

The attendant can hear running from farther away than walking. Use a second doorway to break sight and listen before turning a wheel.

## What fits on the disk

[FloppyHorror.img](Release/FloppyHorror.img) is a 1,474,560-byte FAT12 **data disk**. Open it with a FAT-capable archive reader to extract the same executable. Its short name is `FLOPPY~1.EXE`. You can play directly from the standalone EXE without a disk drive, emulator or installer.

Of the 2,880 sectors, 33 hold the boot sector, two allocation tables and the root directory. The limit is **2,847 × 512 = 1,457,664 bytes**. The game occupies 187 sectors, leaving 2,660 free. It uses more memory at runtime for generated textures, lighting, geometry and audio buffers.

The project rules require one unpacked PE32 executable, original assembly code and Windows system libraries only. There is no C runtime, network access or external game data. The diagnostic routes count toward the same size limit.

* The CPU generates the rooms, materials, lettering, character meshes and light maps. Eight workers, including the main thread, rasterize a 960 × 540 image and a half-resolution reflection. Windows GDI displays the finished pixels.
* The game advances at 60 simulation steps per second. Each step synthesizes 800 stereo sample pairs at 48 kHz. The live game sends them to `waveOut`.
* The attendant pursues by sight and sound. Its routes and the floor plan come from the same collision geometry.

## Build and verify

Use the Visual Studio 18 Community x86 MASM and linker tools, a Windows SDK with x86 import libraries and Python 3 on `PATH` (tested with Python 3.13, standard library only). From the repository root in PowerShell, run

```powershell
.\build.bat
```

The script loads `vcvars32.bat`, assembles [Source/game.asm](Source/game.asm), links the EXE, measures the PE sections and checks the imports. It runs a hidden walk, checks the images, sound and positions, creates the disk and compares the extracted file byte for byte. It leaves both deliverables in `Release`. If you already have the x86 developer environment loaded, set `FH_DEV_ENV=1` to skip setup.

For the full unattended suite, run

```powershell
.\build.bat --all
```

The suite uses a hidden window and a full-size memory surface. It leaves raw evidence in separate timestamped directories under `Build`. Allow about 1 GB of free space per suite. The long run alone writes about 486 MB of audio.

To repeat selected routes without rebuilding, run, for example,

```powershell
python -B Tests\check.py -journey -replay
```

| Switch | What it exercises |
|---|---|
| `-test` | Standing, walking and approaching the ticket booth |
| `-hall` | Pool, diving tower and bench contact, with every frame rendered |
| `-west`, `-east`, `-north` | Changing rooms, showers and filter plant |
| `-corner`, `-bounds` | Hiding behind a pillar, sliding along walls, sprinting into a grab |
| `-dive` | Reaching the diving tower early and watching the attendant approach from the other side |
| `-loss` | Chase, grab, drowning and restart |
| `-finish`, `-journey` | Two escapes with different valve orders and a restart |
| `-replay` | Every frame of the longer escape. Pair it with `-journey` to compare images, sound and game state. |
| `-marathon` | Twenty consecutive rounds with all six valve orders, ten wins, ten losses and twenty restarts |
| `-vsync` | Hidden hall run with a desktop compositor wait after each frame |
| `-screen`, `-pace` | **Visible fullscreen.** Unpaced GDI output or a `DwmFlush` wait after each frame. Any user input interrupts the run. |

The last two rows are optional and excluded from `--all`. Probes run without speaker playback and feed scripted key states and mouse deltas into the normal simulation. Longer routes normally sample frames while retaining every simulation step and audio sample. Only continuous rendering runs report frame rates. The timings cover rendering and presentation up to the Windows API. Physical monitor scanout is unmeasured.

You can also pass a single switch directly to the EXE from an empty writable directory. It creates BMP captures, `sound.wav` and binary traces there. It refuses to overwrite an existing capture. Normal play writes no files.

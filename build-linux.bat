@echo off
setlocal
cd /d "%~dp0"
if not exist Build mkdir Build
if not exist Release mkdir Release
set "TEMP=%CD%\Build"
set "TMP=%TEMP%"
set "VSCMD_SKIP_SENDTELEMETRY=1"
set "PYTHONUTF8=1"
python -B Content\make.py
if errorlevel 1 exit /b 1
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars32.bat" >nul
if errorlevel 1 exit /b 1
ml /nologo /c /coff /WX /DLINUX /I Source /I Build /FoBuild\linux.obj Source\game.asm
if errorlevel 1 exit /b 1
wsl.exe -e bash -c "ld -m elf_i386 --build-id=none -N -s -e '_LinuxStart@0' -o Build/linux.elf Build/linux.obj && objcopy --rename-section '.text$mn=.text' Build/linux.elf Release/FloppyHorror-linux && chmod 755 Release/FloppyHorror-linux"
if errorlevel 1 exit /b 1
exit /b 0

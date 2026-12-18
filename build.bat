@echo off
setlocal
cd /d "%~dp0"
if not exist Build mkdir Build
if not exist Release mkdir Release
set "TEMP=%CD%\Build"
set "TMP=%TEMP%"
set "VSCMD_SKIP_SENDTELEMETRY=1"
if not defined FH_DEV_ENV call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars32.bat" >nul
if errorlevel 1 exit /b 1
ml /nologo /c /coff /safeseh /WX /I Source /FoBuild\game.obj Source\game.asm
if errorlevel 1 exit /b 1
link /nologo /machine:x86 /subsystem:windows,6.01 /nodefaultlib /safeseh /nxcompat /dynamicbase /incremental:no /opt:ref /wx /brepro /map:Build\game.map /out:Release\FloppyHorror.exe Build\game.obj kernel32.lib user32.lib gdi32.lib winmm.lib dwmapi.lib
if errorlevel 1 exit /b 1
set "PYTHONUTF8=1"
python -B Tests\check.py %*
if errorlevel 1 exit /b 1
python -B Tests\floppy.py
exit /b %errorlevel%

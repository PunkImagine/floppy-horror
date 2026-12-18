@echo off
setlocal
cd /d "%~dp0.."
if not exist Build mkdir Build
set "TEMP=%CD%\Build"
set "TMP=%TEMP%"
set "VSCMD_SKIP_SENDTELEMETRY=1"
python -B Content\make.py
if errorlevel 1 exit /b 1
if not defined FH_DEV_ENV call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars32.bat" >nul
if errorlevel 1 exit /b 1
ml /nologo /c /coff /safeseh /WX /DROUTE_LAB=1 /I Source /I Build /I Tests /FoBuild\lab.obj Source\game.asm
if errorlevel 1 exit /b 1
link /nologo /machine:x86 /subsystem:console /nodefaultlib /safeseh /nxcompat /dynamicbase /incremental:no /opt:ref /wx /brepro /out:Build\lab.exe Build\lab.obj kernel32.lib user32.lib gdi32.lib winmm.lib dwmapi.lib
exit /b %errorlevel%

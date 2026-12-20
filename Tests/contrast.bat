@echo off
setlocal
rem Run only from a new comparison directory created by Tests/budget.py.
if not exist prints.inc exit /b 1
if exist contrast.exe exit /b 1
set "TEMP=%CD%"
set "TMP=%TEMP%"
set "VSCMD_SKIP_SENDTELEMETRY=1"
if not defined FH_DEV_ENV call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars32.bat" >nul
if errorlevel 1 exit /b 1
ml /nologo /c /coff /safeseh /WX /DHALF_RATE=1 /I . /I ..\..\Source /Focontrast.obj ..\..\Source\game.asm
if errorlevel 1 exit /b 1
link /nologo /machine:x86 /subsystem:windows,6.01 /nodefaultlib /safeseh /nxcompat /dynamicbase /incremental:no /opt:ref /wx /brepro /out:contrast.exe contrast.obj kernel32.lib user32.lib gdi32.lib winmm.lib dwmapi.lib
exit /b %errorlevel%

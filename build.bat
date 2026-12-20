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
if not defined FH_DEV_ENV call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars32.bat" >nul
if errorlevel 1 exit /b 1
call :assemble game Release\FloppyHorror.exe
if errorlevel 1 exit /b 1
call :assemble content Build\content.exe /DGAME_ONLY=1
if errorlevel 1 exit /b 1
python -B Tests\check.py %*
if errorlevel 1 exit /b 1
python -B Tests\floppy.py
if errorlevel 1 exit /b 1
if /I "%~1"=="--all" (
    set "FH_DEV_ENV=1"
    call Tests\lab.bat
    if errorlevel 1 exit /b 1
    python -B Tests\attempts.py
    if errorlevel 1 exit /b 1
    python -B Tests\pacer.py
    if errorlevel 1 exit /b 1
)
exit /b 0

:assemble
ml /nologo /c /coff /safeseh /WX %3 /I Source /I Build /FoBuild\%1.obj Source\game.asm
if errorlevel 1 exit /b 1
link /nologo /machine:x86 /subsystem:windows,6.01 /nodefaultlib /safeseh /nxcompat /dynamicbase /incremental:no /opt:ref /wx /brepro /map:Build\%1.map /out:%2 Build\%1.obj kernel32.lib user32.lib gdi32.lib winmm.lib dwmapi.lib
exit /b %errorlevel%

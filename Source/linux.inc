; Linux system layer: process, clock, files, events and threads.
; Raw i386 system calls behind the Win32 names that the shared code uses.
SYS_EXIT equ 1
SYS_READ equ 3
SYS_WRITE equ 4
SYS_OPEN equ 5
SYS_CLOSE equ 6
SYS_GETUID equ 24
SYS_SIGNAL equ 48
SYS_SOCKETCALL equ 102
SYS_CLONE equ 120
SYS_NANOSLEEP equ 162
SYS_POLL equ 168
SYS_FUTEX equ 240
SYS_EXIT_GROUP equ 252
SYS_CLOCK_GETTIME equ 265
EINTR equ 4
O_CREATE_NEW equ 0c1h           ; O_WRONLY, O_CREAT and O_EXCL
SIGPIPE equ 13
SIG_IGN equ 1
CLOCK_MONOTONIC equ 1
FUTEX_WAIT_PRIVATE equ 80h
FUTEX_WAKE_PRIVATE equ 81h
CLONE_THREAD_FLAGS equ 50f00h   ; VM, FS, FILES, SIGHAND, THREAD and SYSVSEM
SOCKET_CREATE equ 1             ; socketcall numbers
SOCKET_CONNECT equ 3
AF_UNIX equ 1
SOCK_STREAM equ 1
POLLIN equ 1
EVENTS equ 64
THREADS equ 16
STACKBYTES equ 80000h
main proto

.data
titleText db "Floppy Horror",0
fpuControl dw 027fh
nanosPerSecond dd 1000000000
.data?
frequency dq ?
startup dq ?
ifndef GAME_ONLY
mode dd ?
else
mode equ 0
endif
retcode dd ?
environment dd ?
commandLine db 4096 dup(?)
eventCount dd ?
eventPool dq EVENTS dup(?)
threadCount dd ?
threadStacks db THREADS*STACKBYTES dup(?)
inputTime dd ?
.code

; Process entry. Save the environment, rebuild a command line, ignore SIGPIPE and run main.
LinuxStart proc
    db 8bh,04h,24h,8dh,54h,24h,04h,8dh,4ch,82h,04h,89h,0dh,48h,7bh,1ah
    db 08h,55h,53h,56h,57h,8bh,0f2h,0bfh,4ch,7bh,1ah,08h,0b9h,0ffh,0fh,00h
    db 00h,8bh,0d8h,33h,0edh,85h,0dbh,74h,31h,8bh,06h,85h,0c0h,74h,2bh,85h
    db 0edh,74h,0ah,83h,0f9h,01h,76h,22h,0c6h,07h,20h,47h,49h,0bdh,01h,00h
    db 00h,00h,8ah,10h,84h,0d2h,74h,0ch,83h,0f9h,01h,76h,0dh,88h,17h,47h
    db 40h,49h,0ebh,0eeh,83h,0c6h,04h,4bh,0ebh,0cbh,0c6h,07h,00h,5fh,5eh,5bh
    db 5dh,0d9h,2dh,6eh,47h,06h,08h,0b8h,30h,00h,00h,00h,0bbh,0dh,00h,00h
    db 00h,0b9h,01h,00h,00h,00h,0cdh,80h,0e8h,0fh,0c6h,01h,00h,8bh,0d8h,0b8h
    db 0fch,00h,00h,00h,0cdh,80h
LinuxStart endp

; Leave with the same exit code as the Windows build.
Fatal proc
    db 0bbh,0dh,00h,00h,00h,0b8h,0fch,00h,00h,00h,0cdh,80h
Fatal endp

; End every thread of the process.
option prologue:none
ExitProcess proc code:dword
    db 55h,8bh,0ech,8bh,5dh,08h,0b8h,0fch,00h,00h,00h,0cdh,80h
ExitProcess endp
option prologue:prologuedef

; Startup hook of the shared code. Only sets the x87 control word.
SetProcessDPIAware proc
    db 0d9h,2dh,6eh,47h,06h,08h,0c3h
SetProcessDPIAware endp

; Return the command line rebuilt by LinuxStart.
GetCommandLineA proc
    db 0b8h,4ch,7bh,1ah,08h,0c3h
GetCommandLineA endp

; The performance counter runs in nanoseconds.
option prologue:none
QueryPerformanceFrequency proc target:dword
    db 55h,8bh,0ech,8bh,45h,08h,0c7h,00h,00h,0cah,9ah,3bh,0c7h,40h,04h,00h
    db 00h,00h,00h,0c9h,0c2h,04h,00h
QueryPerformanceFrequency endp
option prologue:prologuedef

; Store the monotonic clock as a 64-bit nanosecond count.
option prologue:none
QueryPerformanceCounter proc uses ebx,target:dword
    db 55h,8bh,0ech,83h,0c4h,0f8h,53h,0b8h,09h,01h,00h,00h,0bbh,01h,00h,00h
    db 00h,8dh,4dh,0f8h,0cdh,80h,8bh,5dh,0f8h,8bh,0c3h,0bah,00h,0cah,9ah,3bh
    db 0f7h,0e2h,03h,45h,0fch,83h,0d2h,00h,8bh,4dh,08h,89h,01h,89h,51h,04h
    db 5bh,0c9h,0c2h,04h,00h
QueryPerformanceCounter endp
option prologue:prologuedef

; Sleep and restart after a signal.
option prologue:none
Sleep proc uses ebx,milliseconds:dword
    db 55h,8bh,0ech,83h,0c4h,0f8h,53h,8bh,45h,08h,33h,0d2h,0b9h,0e8h,03h,00h
    db 00h,0f7h,0f1h,89h,45h,0f8h,69h,0c2h,40h,42h,0fh,00h,89h,45h,0fch,0b8h
    db 0a2h,00h,00h,00h,8dh,5dh,0f8h,33h,0c9h,0cdh,80h,83h,0f8h,0fch,74h,0efh
    db 5bh,0c9h,0c2h,04h,00h
Sleep endp
option prologue:prologuedef

; No timer period on Linux.
option prologue:none
timeBeginPeriod proc period:dword
    db 55h,8bh,0ech,33h,0c0h,0c9h,0c2h,04h,00h
timeBeginPeriod endp
option prologue:prologuedef

; No timer period on Linux.
option prologue:none
timeEndPeriod proc period:dword
    db 55h,8bh,0ech,33h,0c0h,0c9h,0c2h,04h,00h
timeEndPeriod endp
option prologue:prologuedef

; Constant; only names the unused observer journal.
GetCurrentProcessId proc
    db 0b8h,01h,00h,00h,00h,0c3h
GetCurrentProcessId endp

; No error code.
GetLastError proc
    db 33h,0c0h,0c3h
GetLastError endp

; No observer journal on Linux.
option prologue:none
CreateFileMappingA proc file:dword,security:dword,protection:dword,sizeHigh:dword,sizeLow:dword,mapName:dword
    db 55h,8bh,0ech,33h,0c0h,0c9h,0c2h,18h,00h
CreateFileMappingA endp
option prologue:prologuedef

; No observer journal on Linux.
option prologue:none
MapViewOfFile proc mapping:dword,access:dword,offsetHigh:dword,offsetLow:dword,amount:dword
    db 55h,8bh,0ech,33h,0c0h,0c9h,0c2h,14h,00h
MapViewOfFile endp
option prologue:prologuedef

; No observer journal on Linux.
option prologue:none
UnmapViewOfFile proc address:dword
    db 55h,8bh,0ech,33h,0c0h,0c9h,0c2h,04h,00h
UnmapViewOfFile endp
option prologue:prologuedef

; Report 60 Hz to the hidden probes.
option prologue:none
GetDeviceCaps proc dc:dword,index:dword
    db 55h,8bh,0ech,0b8h,3ch,00h,00h,00h,0c9h,0c2h,08h,00h
GetDeviceCaps endp
option prologue:prologuedef

; Return the time of the last X11 input event.
option prologue:none
GetLastInputInfo proc info:dword
    db 55h,8bh,0ech,8bh,45h,08h,8bh,15h,54h,8dh,9ah,08h,89h,50h,04h,0c9h
    db 0c2h,04h,00h
GetLastInputInfo endp
option prologue:prologuedef

; Only create new probe files. Never truncate an existing recording.
option prologue:none
OpenOutput proc uses ebx,filename:dword
    db 55h,8bh,0ech,53h,8bh,5dh,08h,0b8h,05h,00h,00h,00h,0b9h,0c1h,00h,00h
    db 00h,0bah,0a4h,01h,00h,00h,0cdh,80h,85h,0c0h,0fh,88h,0e4h,0feh,0ffh,0ffh
    db 5bh,0c9h,0c2h,04h,00h
OpenOutput endp
option prologue:prologuedef

; Write everything or fail.
option prologue:none
OutputBytes proc uses ebx esi edi,handle:dword,buffer:dword,amount:dword
    db 55h,8bh,0ech,53h,56h,57h,8bh,5dh,08h,8bh,75h,0ch,8bh,7dh,10h,85h
    db 0ffh,74h,1eh,0b8h,04h,00h,00h,00h,8bh,0ceh,8bh,0d7h,0cdh,80h,83h,0f8h
    db 0fch,74h,0ech,85h,0c0h,0fh,8eh,0b4h,0feh,0ffh,0ffh,03h,0f0h,2bh,0f8h,0ebh
    db 0deh,8bh,45h,10h,5fh,5eh,5bh,0c9h,0c2h,0ch,00h
OutputBytes endp
option prologue:prologuedef

; Close file descriptors only. Event and thread handles lie outside 3..3FFFh.
option prologue:none
CloseHandle proc uses ebx,handle:dword
    db 55h,8bh,0ech,53h,8bh,5dh,08h,83h,0fbh,03h,72h,0fh,81h,0fbh,00h,40h
    db 00h,00h,73h,07h,0b8h,06h,00h,00h,00h,0cdh,80h,33h,0c0h,5bh,0c9h,0c2h
    db 04h,00h
CloseHandle endp
option prologue:prologuedef

; Hand out one futex word from a fixed pool.
option prologue:none
CreateEventA proc security:dword,manualReset:dword,initialState:dword,eventName:dword
    db 55h,8bh,0ech,0a1h,4ch,8bh,1ah,08h,83h,0f8h,40h,73h,1dh,8bh,0d0h,40h
    db 0a3h,4ch,8bh,1ah,08h,0c1h,0e2h,03h,81h,0c2h,50h,8bh,1ah,08h,0c7h,02h
    db 00h,00h,00h,00h,8bh,0c2h,0c9h,0c2h,10h,00h,33h,0c0h,0c9h,0c2h,10h,00h
CreateEventA endp
option prologue:prologuedef

; Set the futex word and wake one waiter.
option prologue:none
SetEvent proc event:dword
    db 55h,8bh,0ech,53h,56h,57h,55h,8bh,5dh,08h,85h,0dbh,74h,1dh,0c7h,03h
    db 01h,00h,00h,00h,0b8h,0f0h,00h,00h,00h,0b9h,81h,00h,00h,00h,0bah,01h
    db 00h,00h,00h,33h,0f6h,33h,0ffh,33h,0edh,0cdh,80h,5dh,5fh,5eh,5bh,0b8h
    db 01h,00h,00h,00h,0c9h,0c2h,04h,00h
SetEvent endp
option prologue:prologuedef

; Take the event or sleep on its futex word.
option prologue:none
WaitForSingleObject proc event:dword,timeout:dword
    db 55h,8bh,0ech,53h,56h,57h,55h,8bh,5dh,08h,33h,0c0h,87h,03h,85h,0c0h
    db 75h,16h,0b8h,0f0h,00h,00h,00h,0b9h,80h,00h,00h,00h,33h,0d2h,33h,0f6h
    db 33h,0ffh,33h,0edh,0cdh,80h,0ebh,0e2h,5dh,5fh,5eh,5bh,33h,0c0h,0c9h,0c2h
    db 08h,00h
WaitForSingleObject endp
option prologue:prologuedef

; Start a thread with clone on one of the static stacks.
option prologue:none
CreateThread proc uses ebx esi edi ebp,security:dword,stackSize:dword,entry:dword,argument:dword,flags:dword,threadId:dword
    db 55h,8bh,0ech,53h,56h,57h,55h,0a1h,50h,8dh,1ah,08h,83h,0f8h,10h,73h
    db 49h,0ffh,05h,50h,8dh,1ah,08h,8bh,0c8h,0c1h,0e1h,13h,81h,0c1h,54h,8dh
    db 1ah,08h,81h,0c1h,00h,00h,08h,00h,83h,0e1h,0f0h,83h,0e9h,10h,8bh,45h
    db 14h,89h,01h,8bh,45h,10h,89h,41h,04h,0bbh,00h,0fh,05h,00h,33h,0d2h
    db 33h,0f6h,33h,0ffh,33h,0edh,0b8h,78h,00h,00h,00h,0cdh,80h,85h,0c0h,74h
    db 0dh,78h,07h,0dh,00h,00h,00h,40h,0ebh,1ah,33h,0c0h,0ebh,16h,5eh,58h
    db 0d9h,2dh,6eh,47h,06h,08h,0ffh,0d0h,0bbh,00h,00h,00h,00h,0b8h,01h,00h
    db 00h,00h,0cdh,80h,5dh,5fh,5eh,5bh,0c9h,0c2h,18h,00h
CreateThread endp
option prologue:prologuedef

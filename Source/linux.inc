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
FILE_MODE equ 644o              ; owner writes, everyone reads
FIRST_FILE equ 3                ; descriptors behind stdin, stdout and stderr
FILE_LIMIT equ 4000h
SIGPIPE equ 13
SIG_IGN equ 1
CLOCK_MONOTONIC equ 1
NANOS_PER_SECOND equ 1000000000
NANOS_PER_MILLI equ 1000000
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
STACKSHIFT equ 19
STACKBYTES equ 1 shl STACKSHIFT
THREAD_HANDLE equ 40000000h     ; marks a thread ID as a handle
FATAL_CODE equ 13
main proto

.data
titleText db "Floppy Horror",0     ; not read here, the window takes xTitle
fpuControl dw 027fh             ; 53-bit precision as on Windows, no exceptions
nanosPerSecond dd NANOS_PER_SECOND ; not read by any code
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
eventPool dq EVENTS dup(?)      ; the first dword is the futex word
threadCount dd ?
threadStacks db THREADS*STACKBYTES dup(?)
inputTime dd ?
.code

; Process entry. Save the environment, rebuild a command line, ignore SIGPIPE and run main.
LinuxStart proc
    mov eax,[esp]                   ; argc, then argv, a null and the environment
    lea edx,[esp+4]
    lea ecx,[edx+eax*4+4]
    mov environment,ecx
    push ebp
    push ebx
    push esi
    push edi
    mov esi,edx
    mov edi,offset commandLine
    mov ecx,sizeof commandLine-1
    mov ebx,eax
    xor ebp,ebp                     ; nonzero after the first argument
    .repeat
        test ebx,ebx
        .break .if zero?
        mov eax,[esi]
        test eax,eax
        .break .if zero?
        test ebp,ebp
        .if !zero?
            cmp ecx,1
            jbe lineFull
            mov byte ptr [edi],' '
            inc edi
            dec ecx
        .endif
        mov ebp,1
        .repeat
            mov dl,[eax]
            test dl,dl
            .break .if zero?
            cmp ecx,1
            jbe lineFull
            mov [edi],dl
            inc edi
            inc eax
            dec ecx
        .until 0
        add esi,4
        dec ebx
    .until 0
lineFull:
    mov byte ptr [edi],0
    pop edi
    pop esi
    pop ebx
    pop ebp
    fldcw fpuControl
    mov eax,SYS_SIGNAL              ; a closed socket must not end the game
    mov ebx,SIGPIPE
    mov ecx,SIG_IGN
    int 80h
    call main
    mov ebx,eax
    mov eax,SYS_EXIT_GROUP
    int 80h
LinuxStart endp

; Leave with the same exit code as the Windows build.
Fatal proc
    mov ebx,FATAL_CODE
    mov eax,SYS_EXIT_GROUP
    int 80h
Fatal endp

; End every thread of the process.
ExitProcess proc code:dword
    mov ebx,code
    mov eax,SYS_EXIT_GROUP
    int 80h
ExitProcess endp

; Startup hook of the shared code. Only sets the x87 control word.
SetProcessDPIAware proc
    fldcw fpuControl
    ret
SetProcessDPIAware endp

; Return the command line rebuilt by LinuxStart.
GetCommandLineA proc
    mov eax,offset commandLine
    ret
GetCommandLineA endp

; The performance counter runs in nanoseconds.
QueryPerformanceFrequency proc target:dword
    mov eax,target
    mov dword ptr [eax],NANOS_PER_SECOND
    mov dword ptr [eax+4],0
    ret
QueryPerformanceFrequency endp

; Store the monotonic clock as a 64-bit nanosecond count.
QueryPerformanceCounter proc uses ebx,target:dword
    local now[2]:dword              ; seconds, nanoseconds
    mov eax,SYS_CLOCK_GETTIME
    mov ebx,CLOCK_MONOTONIC
    lea ecx,now
    int 80h
    mov ebx,now
    mov eax,ebx
    mov edx,NANOS_PER_SECOND
    mul edx
    add eax,now[4]
    adc edx,0
    mov ecx,target
    mov [ecx],eax
    mov [ecx+4],edx
    ret
QueryPerformanceCounter endp

; Sleep. A signal starts the whole interval again.
Sleep proc uses ebx,milliseconds:dword
    local interval[2]:dword         ; seconds, nanoseconds
    mov eax,milliseconds
    xor edx,edx
    mov ecx,1000
    div ecx
    mov interval,eax
    imul eax,edx,NANOS_PER_MILLI
    mov interval[4],eax
    .repeat
        mov eax,SYS_NANOSLEEP
        lea ebx,interval
        xor ecx,ecx
        int 80h
    .until eax != -EINTR
    ret
Sleep endp

; No timer period on Linux.
timeBeginPeriod proc period:dword
    xor eax,eax
    ret
timeBeginPeriod endp

; No timer period on Linux.
timeEndPeriod proc period:dword
    xor eax,eax
    ret
timeEndPeriod endp

; Constant; only names the unused observer journal.
GetCurrentProcessId proc
    mov eax,1
    ret
GetCurrentProcessId endp

; No error code.
GetLastError proc
    xor eax,eax
    ret
GetLastError endp

; No observer journal on Linux.
CreateFileMappingA proc file:dword,security:dword,protection:dword,sizeHigh:dword,sizeLow:dword,mapName:dword
    xor eax,eax
    ret
CreateFileMappingA endp

; No observer journal on Linux.
MapViewOfFile proc mapping:dword,access:dword,offsetHigh:dword,offsetLow:dword,amount:dword
    xor eax,eax
    ret
MapViewOfFile endp

; No observer journal on Linux.
UnmapViewOfFile proc address:dword
    xor eax,eax
    ret
UnmapViewOfFile endp

; Report 60 Hz to the probes.
GetDeviceCaps proc dc:dword,index:dword
    mov eax,60
    ret
GetDeviceCaps endp

; Return the time of the last X11 input event in the second field.
GetLastInputInfo proc info:dword
    mov eax,info
    mov edx,inputTime
    mov [eax+4],edx
    ret
GetLastInputInfo endp

; Only create new probe files. Never truncate an existing recording.
OpenOutput proc uses ebx,filename:dword
    mov ebx,filename
    mov eax,SYS_OPEN
    mov ecx,O_CREATE_NEW
    mov edx,FILE_MODE
    int 80h
    test eax,eax
    js Fatal
    ret
OpenOutput endp

; Write everything or fail.
OutputBytes proc uses ebx esi edi,handle:dword,buffer:dword,amount:dword
    mov ebx,handle
    mov esi,buffer
    mov edi,amount
    .while 1
        test edi,edi
        .break .if zero?
        mov eax,SYS_WRITE
        mov ecx,esi
        mov edx,edi
        int 80h
        .continue .if eax == -EINTR
        test eax,eax
        jle Fatal
        add esi,eax
        sub edi,eax
    .endw
    mov eax,amount
    ret
OutputBytes endp

; Close file descriptors only. Event and thread handles lie outside this range.
CloseHandle proc uses ebx,handle:dword
    mov ebx,handle
    .if ebx >= FIRST_FILE && ebx < FILE_LIMIT
        mov eax,SYS_CLOSE
        int 80h
    .endif
    xor eax,eax
    ret
CloseHandle endp

; Hand out one futex word from a fixed pool, zero when the pool is empty.
CreateEventA proc security:dword,manualReset:dword,initialState:dword,eventName:dword
    mov eax,eventCount
    .if eax < EVENTS
        mov edx,eax
        inc eax
        mov eventCount,eax
        shl edx,3
        add edx,offset eventPool
        mov dword ptr [edx],0
        mov eax,edx
        ret
    .endif
    xor eax,eax
    ret
CreateEventA endp

; Set the futex word and wake one waiter.
SetEvent proc event:dword
    push ebx
    push esi
    push edi
    push ebp
    mov ebx,event
    test ebx,ebx
    .if !zero?
        mov dword ptr [ebx],1
        mov eax,SYS_FUTEX
        mov ecx,FUTEX_WAKE_PRIVATE
        mov edx,1
        xor esi,esi
        xor edi,edi
        xor ebp,ebp
        int 80h
    .endif
    pop ebp
    pop edi
    pop esi
    pop ebx
    mov eax,1
    ret
SetEvent endp

; Take the event or sleep on its futex word. Always waits without a time limit.
WaitForSingleObject proc event:dword,timeout:dword
    push ebx
    push esi
    push edi
    push ebp
    mov ebx,event
    .repeat
        xor eax,eax
        xchg eax,[ebx]              ; taking the event also resets it
        test eax,eax
        .break .if !zero?
        mov eax,SYS_FUTEX
        mov ecx,FUTEX_WAIT_PRIVATE
        xor edx,edx                 ; sleep only while the word is still zero
        xor esi,esi
        xor edi,edi
        xor ebp,ebp
        int 80h
    .until 0
    pop ebp
    pop edi
    pop esi
    pop ebx
    xor eax,eax
    ret
WaitForSingleObject endp

; Start a thread with clone on one of the static stacks. Zero means failure.
CreateThread proc uses ebx esi edi ebp,security:dword,stackSize:dword,entry:dword,argument:dword,flags:dword,threadId:dword
    mov eax,threadCount
    cmp eax,THREADS
    jae noThread
    inc threadCount
    mov ecx,eax
    shl ecx,STACKSHIFT
    add ecx,offset threadStacks
    add ecx,STACKBYTES
    and ecx,-16
    sub ecx,16
    mov eax,argument
    mov [ecx],eax
    mov eax,entry
    mov [ecx+4],eax
    mov ebx,CLONE_THREAD_FLAGS
    xor edx,edx
    xor esi,esi
    xor edi,edi
    xor ebp,ebp
    mov eax,SYS_CLONE
    int 80h
    test eax,eax
    jz newThread
    js noThread
    or eax,THREAD_HANDLE
    jmp done
noThread:
    xor eax,eax
    jmp done
newThread:
    ; The new thread starts here on its own stack. The argument arrives in ESI
    ; only; the stack parameter of the entry procedure reads as zero.
    pop esi
    pop eax
    fldcw fpuControl
    call eax
    mov ebx,0
    mov eax,SYS_EXIT                ; ends only this thread
    int 80h
done:
    ret
CreateThread endp

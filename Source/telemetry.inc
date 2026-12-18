; A one-way journal of completed GDI presentations in normal play.
; No input, frame control, window commands or alternate simulation.
; The observer opens this session-local, page-file-backed view read-only.
GetCurrentProcessId proto
GetLastError proto
CreateFileMappingA proto :dword,:dword,:dword,:dword,:dword,:dword
MapViewOfFile proto :dword,:dword,:dword,:dword,:dword
UnmapViewOfFile proto :dword
JOURNAL_SIZE equ 64+256*192
.data
journalName db "Local\FloppyHorror."
journalID db "00000000",0
.data?
journal dd ?
journalFile dd ?
journalSequence dd ?
.code

StartJournal proc uses edi
    invoke GetCurrentProcessId
    mov edi,offset journalID+7
    .repeat
        mov edx,eax
        and edx,15
        add dl,'0'
        .if dl > '9'
            add dl,7
        .endif
        mov [edi],dl
        shr eax,4
        dec edi
    .until edi < offset journalID
    invoke CreateFileMappingA,-1,0,4,0,JOURNAL_SIZE,addr journalName
    .if eax
        mov journalFile,eax
        invoke GetLastError
        .if eax != 183
            invoke MapViewOfFile,journalFile,2,0,0,JOURNAL_SIZE
            .if eax
                mov journal,eax
                mov edi,eax
                mov eax,hWnd
                mov [edi+4],eax
                movq xmm0,frequency
                movq qword ptr [edi+8],xmm0
                movq xmm0,startup
                movq qword ptr [edi+16],xmm0
            .endif
        .endif
    .endif
    ret
StartJournal endp

finishItem macro i,v
    mov eax,dword ptr v
    mov [edi+i*4],eax
endm
LogPresentation proc uses edi
    local stamp:qword
    cmp journal,0
    je noObserver
    invoke QueryPerformanceCounter,addr stamp
    mov eax,journalSequence
    and eax,255
    imul edi,eax,192
    add edi,journal
    add edi,64
    movq xmm0,stamp
    movq qword ptr [edi],xmm0
    finishItem 2,tick
    finishItem 3,playTicks
    finishItem 4,gameState
    finishItem 5,choice
    finishItem 6,helpPage
    finishItem 7,active
    finishItem 8,fullscreen
    finishItem 9,targetW
    finishItem 10,targetH
    finishItem 11,actions
    finishItem 12,player
    finishItem 13,player[4]
    finishItem 14,yaw
    finishItem 15,pitch
    finishItem 16,hunter
    finishItem 17,hunter[4]
    finishItem 18,hunterDistance
    finishItem 19,hunterState
    finishItem 20,stamina
    finishItem 21,nearValve
    finishItem 22,crank
    finishItem 23,valveMask
    finishItem 24,torch
    finishItem 25,coverDoor
    finishItem 26,hiddenIn
    finishItem 27,coverSeen
    finishItem 28,stunned
    finishItem 29,whistleDelay
    finishItem 30,bumps
    finishItem 31,dropped
    finishItem 32,mixOverflow
    finishItem 33,scareType
    finishItem 34,scareTicks
    finishItem 35,hunterSeen
    finishItem 36,hunterHeard
    finishItem 37,sprinting
    finishItem 38,quiet
    finishItem 39,area
    finishItem 40,jobFlags
    finishItem 41,station
    finishItem 42,inspection
    finishItem 43,artSeen
    finishItem 44,trackHeard
    finishItem 45,mistakes
    finishItem 46,areaTime
    inc journalSequence
    mov eax,journalSequence
    mov [edi+188],eax
    mov edi,journal
    mov [edi],eax
noObserver:
    ret
LogPresentation endp

StopJournal proc
    .if journal
        invoke UnmapViewOfFile,journal
    .endif
    .if journalFile
        invoke CloseHandle,journalFile
    .endif
    ret
StopJournal endp

; Development only. Read ordinary input intervals from the parent and
; return world state. No position, target, clock or game state setters.
GetStdHandle proto :dword
ReadFile proto :dword,:dword,:dword,:dword,:dword
.data?
trialIn dd ?
trialOut dd ?
trialSize dd ?
command dd 4 dup(?)
sampleRow dd 40 dup(?)
.code
reportField macro idx,field
    mov eax,dword ptr field
    mov sampleRow[idx*4],eax
endm
TrialLoop proc uses ebx
    invoke GetStdHandle,-10
    mov trialIn,eax
    invoke GetStdHandle,-11
    mov trialOut,eax
    .repeat
        invoke ReadFile,trialIn,offset command,16,offset trialSize,0
        .break .if !eax || trialSize != 16
        mov ebx,command
        .if ebx == -2
            ; Exercise the window clock at the rollover with a real QPC call.
            ; This is a separate time base from the 60 Hz simulation.
            mov lastTime,999980000
            mov eax,999988333
            consumeElapsed
            mov command,edx
            mov eax,lastTime
            mov command[4],eax
            mov eax,1000005000
            consumeElapsed
            mov command[8],edx
            mov eax,lastTime
            mov command[12],eax
            invoke OutputBytes,trialOut,offset command,16
            .continue
        .endif
        .if ebx == -1
            ; Read-only export of the exact static faces before lighting.
            xor ebx,ebx
            .repeat
                mov edx,snapshots[ebx*4]
                imul eax,dword ptr [edx],F_SIZE
                add eax,20
                invoke OutputBytes,trialOut,edx,eax
                inc ebx
            .until ebx == LEVELS
            mov command,0
            invoke OutputBytes,trialOut,offset command,4
            .continue
        .endif
        mov eax,command[4]
        mov actions,eax
        mov eax,command[8]
        mov lookDX,eax
        mov eax,command[12]
        mov lookDY,eax
        .while ebx
            call UpdateWorld
            inc tick
            dec ebx
        .endw
        reportField 0,player
        reportField 1,player[4]
        reportField 2,hunter
        reportField 3,hunter[4]
        reportField 4,yaw
        reportField 5,pitch
        reportField 6,playTicks
        reportField 7,gameState
        reportField 8,stamina
        reportField 9,runLock
        reportField 10,hunterState
        reportField 11,hunterSeen
        reportField 12,hunterHeard
        reportField 13,hunterDistance
        reportField 14,hunterAlert
        reportField 15,stunned
        reportField 16,whistleDelay
        reportField 17,nearValve
        reportField 18,valveMask
        reportField 19,crank
        reportField 20,hiddenIn
        reportField 21,coverSeen
        reportField 22,coverDoor
        reportField 23,torch
        reportField 24,bumps
        reportField 25,huntFailures
        reportField 26,scareType
        reportField 27,scareTicks
        reportField 28,chaseTime
        reportField 29,hunterTouch
        reportField 30,choice
        reportField 31,helpPage
        reportField 32,area
        reportField 33,jobFlags
        reportField 34,station
        reportField 35,inspection
        reportField 36,minute
        reportField 37,onClock
        reportField 38,mistakes
        reportField 39,nightShift
        invoke OutputBytes,trialOut,offset sampleRow,sizeof sampleRow
    .until 0
    ret
TrialLoop endp

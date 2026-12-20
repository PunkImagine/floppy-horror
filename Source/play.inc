; Game state and interaction. Only the input source differs between a capture
; and a live run. Timers, detection, valve turns and exits always advance here.
.data
align 16
titleEye real4 -237.0,1007.0,0.0,0.0
titleTilt real4 0.044
titleAngle real4 -0.216
valveReach real4 165.0
faceLimit real4 0.28
fallRate real4 0.39
.data?
startChime dd ?
exitChime dd ?
.code

include jobs.inc
segmentMark Play

BeginPlay proc
    .if area
        invoke LoadLevel,0
    .endif
    call ResetFloor
    mov nightShift,0
    call NewNight
    mov tapePos,0
    mov tapeEnd,0
ifndef GAME_ONLY
    mov visited,1
    mov artSeen,0
    mov mistakes,0
    mov tapeMask,0
    mov trackHeard,0
    mov trackHash,0
endif
    mov choice,0
    mov helpPage,0
    mov torch,1
    mov doorSound,0
    mov lossReason,0
    mov gameState,IN_BATHS
    mov playTicks,0
    mov hintTicks,400
    mov valveCount,0
    mov valveMask,0
    mov cue,1
    mov exitChime,0
    mov startChime,1
    mov whistleDelay,0
    mov whistleSound,0
    ret
BeginPlay endp

StartGame proc
    call ResetPlayer
    call ResetHunter
    mov gameState,TITLE_SCREEN
    mov torch,1
    movaps xmm0,titleEye
    movaps player,xmm0
    mov eax,titleTilt
    mov pitch,eax
    mov eax,titleAngle
    mov yaw,eax
    mov operating,-1
    mov nearValve,-1
    call UpdateYaw
    ret
StartGame endp

; Both axes move through the same list. Navigate on key edges so a
; held movement key cannot make a selection for a dead swimmer.
MenuInput proc
    mov ecx,1
    .if gameState == TITLE_SCREEN
        inc ecx
    .elseif pressed & RESTART_KEY
        tally inc restartCount
        call BeginPlay
        ret
    .endif
    .if helpPage
        .if pressed & ENTER_KEY
            mov helpPage,0
            mov choice,0
            mov menuSound,1
        .endif
        ret
    .endif
    .if pressed & 5
        dec choice
        .if choice == -1
            mov choice,ecx
        .endif
        mov menuSound,1
    .elseif pressed & 10
        inc choice
        .if choice > ecx
            mov choice,0
        .endif
        mov menuSound,1
    .endif
    .if pressed & ENTER_KEY
        .if choice == ecx
            mov running,0
        .elseif choice
            mov helpPage,1
            mov menuSound,1
        .else
            .if gameState != TITLE_SCREEN
                tally inc restartCount
            .endif
            .if gameState == DROWNED && area
                ; Preserve elapsed time and the cleared wings. A replay of
                ; the same wing begins with fresh hazards and lamp power.
                mov torch,1
                mov lossReason,0
                mov gameState,IN_BATHS
                mov tapeEnd,0
                mov valveNoise,0
                invoke EnterFloor,area
            .else
                call BeginPlay
            .endif
        .endif
    .endif
    ret
MenuInput endp

CheckReach proc uses ebx
    mov nearValve,-1
    xor ebx,ebx
    .repeat
        cvtsi2ss xmm0,valveX[ebx*4]
        cvtsi2ss xmm1,valveY[ebx*4]
        subss xmm0,player
        subss xmm1,player[4]
        movaps xmm2,xmm0
        movaps xmm3,xmm1
        mulss xmm2,xmm0
        mulss xmm3,xmm1
        addss xmm2,xmm3
        sqrtss xmm2,xmm2
        comiss xmm2,valveReach
        ja notHere
        mulss xmm0,sinYaw
        mulss xmm1,cosYaw
        addss xmm0,xmm1
        mulss xmm2,faceLimit
        comiss xmm0,xmm2
        jb notHere
        mov nearValve,ebx
        ret
    notHere:
        inc ebx
    .until ebx >= 4
    ret
CheckReach endp

Operate proc
    call CheckReach
    mov ecx,nearValve
    .if ecx == 3 && valveCount == 3 && (actions & USE_KEY)
        invoke EnterFloor,1
        ret
    .endif
    .if ecx >= 3 || !(actions & USE_KEY)
        jmp releaseWheel
    .endif
    bt valveMask,ecx
    jc releaseWheel
    .if operating != ecx
        mov operating,ecx
        mov crank,0
    .endif
    inc crank
    mov valveNoise,65
    .if crank >= VALVE_TIME
        bts valveMask,ecx
        inc valveCount
        tally inc turnEvents
        mov gateFlash,50
        mov crank,0
        mov operating,-1
        mov hintTicks,230
        mov cue,3
        .if valveCount == 3
            mov cue,4
        .endif
    .endif
    ret
releaseWheel:
    .if crank
        dec crank
    .else
        mov operating,-1
    .endif
    ret
Operate endp

UpdateWorld proc
    mov eax,previousKeys
    not eax
    and eax,actions
    mov pressed,eax
    mov eax,actions
    mov previousKeys,eax
    inc sceneTicks
    .if blackout
        dec blackout
    .endif
    .if hintTicks
        dec hintTicks
    .endif
    .if gameState == TITLE_SCREEN
        call MenuInput
    .elseif gameState == IN_BATHS
        inc playTicks
        .if (pressed & TORCH_KEY) && !hiddenIn
            xor torch,1
            mov menuSound,1
        .endif
        .if hiddenIn || (inspection == 9 && (actions & USE_KEY))
            push actions
            mov actions,0
            mov lookDX,0
            mov lookDY,0
            call MovePlayer
            pop actions
        .else
            call MovePlayer
        .endif
        call Shelter
        .if whistleDelay
            dec whistleDelay
        .endif
        .if stunned
            dec stunned
        .endif
        .if gateFlash
            dec gateFlash
        .endif
        .if (pressed & WHISTLE_KEY) && !whistleDelay && !hiddenIn
            mov whistleSound,1
            mov whistleDelay,WHISTLE_WAIT
            tally inc whistles
            mov valveNoise,96
            .if hunterState && hunterDistance < 1410
                mov stunned,224
                mov hunterTouch,0
                mov cue,5
                mov hintTicks,138
            .endif
        .endif
        .if area
            call Jobs
        .elseif !hiddenIn
            call Operate
        .endif
        .if gameState == IN_BATHS
            .if !area
                call Hunt
                call Disturb
            .elseif hunterState
                call Hunt
            .endif
        .endif
    .elseif gameState == CAUGHT
        mov isWalking,0
        .if sceneTicks < 45
            movss xmm0,eyeShift
            subss xmm0,fallRate
            movss eyeShift,xmm0
            .if lossReason == 6
                subss xmm0,seaFloor
                movss eyeShift,xmm0
            .else
                call WatchCaptor
            .endif
        .endif
        .if sceneTicks >= 55
            mov gameState,DROWNED
            mov sceneTicks,0
        .endif
    .else
        call MenuInput
    .endif
    ret
UpdateWorld endp

ComposeWorld proc uses esi
    mov eax,numStatic
    mov numFaces,eax
    .if area
        call WorkMesh
    .else
        xor esi,esi
        .repeat
            invoke Handwheel,esi
            inc esi
        .until esi >= 3
    .endif
    .if gameState == ESCAPED && nightShift
        call NextWatch
    .endif
    call DrawAttendant
    call VisionMesh
    call CoverMesh
    ret
ComposeWorld endp

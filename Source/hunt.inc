; The attendant remembers the last noise, searches the pool, and pursues only
; when it can hear the swimmer or see past the walls.
.data
align 16
guardStart real4 -219.0,2738.0,0.0,0.0
watching real4 0.0,-1.0,0.0,0.0
patrolX dd -677,-672,0,649,655,80,687,0,-684
patrolY dd 2718,1068,1068,1068,2777,2910,3650,4449,3222
listenerRate real4 3.27
patrolRate real4 2.15
huntRate real4 3.79
rageStep real4 0.18
closingRate real4 0.0044
strideRad real4 0.036
guardRadius real4 18.0
faceHeight real4 190.0
faceOffset real4 29.0
armLength real4 62.01
.data?
stallFrames dd ?
hunterNoise dd ?
hearing dd ?
vision dd ?
lastDetect dd ?
maxPursuit dd ?
.code

ResetHunter proc
    movaps xmm0,guardStart
    movaps hunter,xmm0
    movaps hunterGoal,xmm0
    movaps xmm0,watching
    movaps hunterDir,xmm0
    xor eax,eax
    mov hunterState,eax
    mov hunterAge,eax
    mov hunterSeen,eax
    mov hunterHeard,eax
    mov hunterAlert,eax
    mov hunterTouch,eax
    mov hunterPhase,eax
    mov hunterSpeed,eax
    mov patrolID,eax
    mov agitation,eax
    mov attackHeat,eax
    mov stallFrames,eax
    mov valveNoise,eax
    mov hunterNoise,eax
    mov hunterNext,eax
    mov hunterDistance,4000
    ret
ResetHunter endp

DistanceToPlayer proc
    movaps xmm0,player
    subps xmm0,hunter
    dot3 xmm0,xmm0,xmm1
    sqrtss xmm0,xmm0
    cvtss2si eax,xmm0
    mov hunterDistance,eax
    ret
DistanceToPlayer endp

PatrolGoal proc
    mov ecx,patrolID
    .if area == 2
        movq xmm0,qword ptr receiverPatrol[ecx*8]
        jmp plantPatrol
    .elseif area == 7
        movq xmm0,qword ptr filePatrol[ecx*8]
        jmp plantPatrol
    .elseif area == 4
        movq xmm0,qword ptr electricPatrol[ecx*8]
    plantPatrol:
        cvtdq2ps xmm0,xmm0
        movq qword ptr hunterGoal,xmm0
        jmp picked
    .endif
    cvtsi2ss xmm0,patrolX[ecx*4]
    cvtsi2ss xmm1,patrolY[ecx*4]
    unpcklps xmm0,xmm1
    movq qword ptr hunterGoal,xmm0
picked:
    inc patrolID
    .if patrolID >= 9
        mov patrolID,0
    .endif
    ret
PatrolGoal endp

WakeHunter proc
    ; A quick swimmer can already be at the foot of the tower. Its two
    ; sides are 438 cm apart, so at least one is clear by 219 cm.
    call DistanceToPlayer
    .if eax < 219
        xor dword ptr hunter,80000000h
    .endif
    mov hunterState,1
    mov hunterAlert,294
    mov hintTicks,253
    mov cue,2
    movaps xmm0,player
    movaps hunterGoal,xmm0
    mov blackout,34
    inc huntEvents
    ret
WakeHunter endp

SensePlayer proc
    call DistanceToPlayer
    mov hunterSeen,0
    mov hunterHeard,0
    .if area == 3
        movaps xmm0,player
        movaps hunterGoal,xmm0
        mov hunterState,2
        mov hunterAlert,164
        .if hunterDistance <= 127
            movaps xmm1,hunter
            invoke Occluded,2
            jc behindWard
            mov hunterSeen,1
        .endif
    behindWard:
        ret
    .endif
    mov hearing,109
    mov vision,510
    mov lampExposure,0
    .if hiddenIn && !coverSeen
        .if valveNoise
            dec valveNoise
        .endif
        ; Search the last sound, then leave without walking into the door.
        .if hunterAlert && (hunterDistance < 132 || coverTime == 105)
            mov hunterAlert,0
            mov hunterState,1
            call PatrolGoal
        .endif
        jmp notSeen
    .endif
    .if isWalking
        mov hearing,495
        .if sprinting
            mov hearing,2350
        .elseif quiet
            mov hearing,118
            mov vision,275
        .endif
    .endif
    .if torch
        mov vision,1940
    .endif
    .if area == 2
        ; The listener has metal diaphragms for eyes. It can only grab
        ; at arm's length. The lamp switch clicks, and the ballast hums.
        mov vision,103
        .if sprinting
            mov hearing,2980
        .elseif isWalking && !quiet
            mov hearing,927
        .elseif quiet
            mov hearing,96
        .endif
        .if torch && hearing < 1155
            mov hearing,1155
        .endif
        .if pressed & TORCH_KEY
            mov hearing,1702
        .endif
    .endif
    .if hiddenIn && coverSeen
        mov hearing,8000
        mov vision,1940
    .endif
    .if valveNoise
        mov hearing,8000
        dec valveNoise
    .endif
    mov eax,hunterDistance
    .if eax <= hearing
        mov hunterHeard,1
    .endif
    .if eax <= vision
        movaps xmm0,hunter
        movaps xmm1,player
        .if hunterDistance <= 115
            ; A line of sight grazing a pillar is too narrow for a grab.
            invoke Occluded,2
        .else
            invoke Occluded,0
        .endif
        jc notSeen
        .if hunterDistance > 265 && !hunterAlert && !torch
            movaps xmm0,player
            subps xmm0,hunter
            dot3 xmm0,hunterDir,xmm1
            comiss xmm0,zero
            jb notSeen
        .endif
        mov hunterSeen,1
        .if torch && hunterDistance > 510
            mov lampExposure,1
        .endif
    .endif
notSeen:
    .if hunterSeen || hunterHeard
        movaps xmm0,player
        movaps hunterGoal,xmm0
        .if hunterState != 2
            inc huntEvents
        .endif
        mov hunterState,2
        mov hunterAlert,164
        mov eax,playTicks
        mov lastDetect,eax
    .elseif hunterAlert
        dec hunterAlert
        .if !hunterAlert
            mov hunterState,1
            call PatrolGoal
        .endif
    .endif
    ret
SensePlayer endp

MoveHunter proc
    movss xmm0,patrolRate
    .if hunterState == 2 || hunterAlert
        cvtsi2ss xmm0,valveCount
        mulss xmm0,rageStep
        addss xmm0,huntRate
        cvtsi2ss xmm1,chaseTime
        mulss xmm1,closingRate
        addss xmm0,xmm1
    .endif
    .if area == 2 && hunterState == 2
        movss xmm0,listenerRate
        .if sprinting && hunterHeard
            movss xmm0,sprintRate
            subss xmm0,rageStep
        .endif
    .endif
    .if area == 3
        movss xmm0,patientWalk
        .if hunterDistance > 1150
            movss xmm0,patientCatch
        .elseif hunterDistance > 548
            movss xmm0,patientReach
        .elseif hunterDistance < 213
            movss xmm0,patientNear
        .endif
    .endif
    movss hunterSpeed,xmm0
    movaps xmm0,hunter
    movaps xmm1,hunterGoal
    invoke Occluded,1
    jnc straight
    call NextNode
    jc lostPath
    jmp foundTarget
straight:
    movaps xmm0,hunterGoal
foundTarget:
    subps xmm0,hunter
    movaps xmm1,xmm0
    dot3 xmm1,xmm0,xmm2
    comiss xmm1,one
    jb reached
    sqrtss xmm1,xmm1
    movss xmm2,hunterSpeed
    minss xmm2,xmm1
    splat xmm1
    divps xmm0,xmm1
    movaps hunterDir,xmm0
    splat xmm2
    mulps xmm0,xmm2
    addps xmm0,hunter
    ; While rounding a blind corner, slide along the contact circle
    ; rather than entering the swimmer's space before the grab.
    movaps xmm1,xmm0
    subps xmm1,player
    movaps xmm2,xmm1
    dot3 xmm2,xmm1,xmm3
    comiss xmm2,contactSquared
    jae checkWall
    sqrtss xmm2,xmm2
    movss xmm3,armLength
    divss xmm3,xmm2
    splat xmm3
    mulps xmm1,xmm3
    addps xmm1,player
    movaps xmm0,xmm1
checkWall:
    ; Check every step against the real world, including smoothed corners.
    push bodyR
    mov eax,guardRadius
    mov bodyR,eax
    call Blocked
    pop bodyR
    jc blockedStep
    movaps hunter,xmm0
    movss xmm1,hunterSpeed
    mulss xmm1,strideRad
    addss xmm1,hunterPhase
    movss hunterPhase,xmm1
    inc huntSteps
    mov stallFrames,0
    ret
reached:
    .if !hunterSeen && !hunterHeard
        call PatrolGoal
        mov hunterState,1
        mov hunterAlert,0
    .endif
    ret
blockedStep:
    inc huntFailures
lostPath:
    inc stallFrames
    .if stallFrames > 35
        mov stallFrames,0
        call PatrolGoal
    .endif
    ret
MoveHunter endp

; Follow the tilted face as the swimmer sinks. The jaw is in front of
; the body origin, which matters at arm's length.
WatchCaptor proc
    fld faceHeight
    fsub eyeLevel
    fsub eyeShift
    fsub bob
    fild hunterDistance
    fsub faceOffset
    fpatan
    fstp pitch
    ret
WatchCaptor endp

Hunt proc
    .if !hunterState
        cvtss2si eax,player[4]
        .if valveCount || (playTicks >= 1450 && sdword ptr eax > 838) || playTicks >= 3600
            call WakeHunter
        .else
            ret
        .endif
    .endif
    inc hunterAge
    call SensePlayer
    .if area == 3 && (heldGaze || inspection)
        mov hunterTouch,0
        mov agitation,36
        ret
    .endif
    .if stunned
        mov agitation,21
        ret
    .endif
    .if hunterSeen || hunterHeard
        .if chaseTime < 322
            inc chaseTime
        .endif
    .else
        sub chaseTime,3
        .if sdword ptr chaseTime < 0
            mov chaseTime,0
        .endif
    .endif
    .if hunterAge > 59 && (!hunterSeen || hunterDistance > 88)
        call MoveHunter
    .endif
    mov eax,hunterDistance
    shr eax,3
    mov edx,137
    sub edx,eax
    jns hot
    xor edx,edx
hot:
    .if !hunterSeen
        shr edx,1
    .endif
    .if hunterState == 2
        add edx,22
    .endif
    cmp edx,128
    jbe dangerBound
    mov edx,128
dangerBound:
    mov agitation,edx
    .if hunterSeen && hunterDistance < 97
        inc hunterTouch
        .if hunterTouch >= 18
            mov lossReason,0
            .if hiddenIn && coverSeen
                mov lossReason,1
            .elseif area == 2
                mov lossReason,4
            .elseif area == 3
                mov lossReason,5
            .elseif sprinting || chaseTime >= 245
                mov lossReason,2
            .elseif torch
                mov lossReason,3
            .endif
            mov hiddenIn,0
            mov gameState,CAUGHT
            mov sceneTicks,0
            mov attackHeat,125
            fld real4 ptr hunter
            fsub real4 ptr player
            fld real4 ptr hunter[4]
            fsub real4 ptr player[4]
            fpatan
            fstp yaw
            call UpdateYaw
            movss xmm0,sinYaw
            movss xmm1,cosYaw
            unpcklps xmm0,xmm1
            xorps xmm0,neg4
            movq qword ptr hunterDir,xmm0
            call DistanceToPlayer
            call WatchCaptor
            inc lostCount
        .endif
    .else
        mov hunterTouch,0
    .endif
    ret
Hunt endp

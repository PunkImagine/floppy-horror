.data
startPosition real4 38.0,-119.0,0.0,0.0
walkSpeed real4 3.65
diagScale real4 0.70710678
lookRate real4 0.00235
tiltHigh real4 1.24
tiltLow real4 -1.24
phaseStep real4 0.207
bodyR real4 24.0
contactSquared real4 3844.0
.data?
moves dd ?
bumps dd ?
.code
ResetPlayer proc
    movups xmm0,xmmword ptr startPosition
    movaps player,xmm0
    xor eax,eax
    mov yaw,eax
    mov pitch,eax
    mov walkPhase,eax
    mov bob,eax
    mov sprinting,eax
    mov quiet,eax
    mov runLock,eax
    mov stamina,300
    mov eyeShift,eax
    mov lookDX,eax
    mov lookDY,eax
    ret
ResetPlayer endp

; Test a circle against the nearest point of each blocking obstacle.
; xmm0 contains the proposed position. Carry means blocked.
Blocked proc uses esi
    mov ecx,numBoxes
    mov esi,offset boxes
    movss xmm4,bodyR
    mulss xmm4,xmm4
    .while ecx
        test dword ptr [esi+B_ATTR],SOLID
        jz notThisBox
        movaps xmm1,xmm0
        maxps xmm1,[esi+B_MIN]
        minps xmm1,[esi+B_MAX]
        subps xmm1,xmm0
        mulps xmm1,xmm1
        movaps xmm2,xmm1
        shufps xmm2,xmm2,55h
        addss xmm1,xmm2
        comiss xmm1,xmm4
        jb blockedHere
    notThisBox:
        add esi,B_SIZE
        dec ecx
    .endw
    clc
    ret
blockedHere:
    stc
    ret
Blocked endp

; During the grab delay a sprint used to carry the camera through the
; attendant. Keep a shoulder's clearance and always allow retreat.
PlayerBlocked proc
    call Blocked
    jc playerContact
    cmp hunterState,0
    je playerContact
    movaps xmm1,xmm0
    subps xmm1,hunter
    dot3 xmm1,xmm1,xmm2
    comiss xmm1,contactSquared
    jae playerContact
    movaps xmm3,player
    subps xmm3,hunter
    dot3 xmm3,xmm3,xmm2
    comiss xmm1,xmm3
playerContact:
    ret
PlayerBlocked endp

; One simulation step per 800 stereo samples. W S A D are bits 0..3.
MovePlayer proc uses ebx
    cvtsi2ss xmm0,lookDX
    mulss xmm0,lookRate
    addss xmm0,yaw
    movss yaw,xmm0
    cvtsi2ss xmm0,lookDY
    mulss xmm0,lookRate
    addss xmm0,pitch
    minss xmm0,tiltHigh
    maxss xmm0,tiltLow
    movss pitch,xmm0
    mov lookDX,0
    mov lookDY,0
    call UpdateYaw
    xor eax,eax
    xor ebx,ebx
    mov ecx,actions
    .if ecx & 1
        inc eax
    .endif
    .if ecx & 2
        dec eax
    .endif
    .if ecx & 4
        dec ebx
    .endif
    .if ecx & 8
        inc ebx
    .endif
    mov isWalking,0
    mov sprinting,0
    mov quiet,0
    movss xmm5,walkSpeed
    movss xmm4,phaseStep
    .if stamina >= 95
        mov runLock,0
    .endif
    .if (eax || ebx) && (actions & RUN_KEY) && !runLock && stamina
        mov sprinting,1
        sub stamina,1
        .if !stamina
            mov runLock,1
        .endif
        movss xmm5,sprintRate
        divss xmm4,diagScale
    .else
        .if actions & QUIET_KEY
            mov quiet,1
            movss xmm5,quietRate
            mulss xmm4,half
        .endif
        ; The same sprint must last equally long after any title or restart.
        .if stamina < 300 && !(playTicks & 1)
            inc stamina
        .endif
    .endif
    movss actualSpeed,xmm5
    movss stepRate,xmm4
    .if eax || ebx
        cvtsi2ss xmm0,eax
        cvtsi2ss xmm1,ebx
        movss xmm5,actualSpeed
        .if eax && ebx
            mulss xmm5,diagScale
        .endif
        mulss xmm0,xmm5
        mulss xmm1,xmm5
        movaps xmm5,xmm0
        movaps xmm6,xmm1
        mulss xmm0,sinYaw
        mulss xmm1,cosYaw
        mulss xmm5,cosYaw
        mulss xmm6,sinYaw
        addss xmm0,xmm1
        subss xmm5,xmm6
        movaps xmm6,player
        movaps xmm7,xmm6
        addss xmm7,xmm0
        movaps xmm0,xmm7
        call PlayerBlocked
        jc bumpedX
        movaps player,xmm0
        jmp doY
    bumpedX:
        inc bumps
    doY:
        movaps xmm0,player
        xorps xmm1,xmm1
        unpcklps xmm1,xmm5
        movq xmm1,xmm1
        addps xmm0,xmm1
        call PlayerBlocked
        jc bumpedY
        movaps player,xmm0
        jmp stepMoved
    bumpedY:
        inc bumps
    stepMoved:
        subps xmm6,player
        mulps xmm6,xmm6
        movaps xmm1,xmm6
        shufps xmm1,xmm1,55h
        addss xmm6,xmm1
        comiss xmm6,half
        jbe standStill
        inc moves
        mov isWalking,1
        fld walkPhase
        fadd stepRate
        fst walkPhase
        fsin
        fmul bobAmount
        fstp bob
        ret
    .endif
standStill:
    fld bob
    fmul diagScale
    fstp bob
    ret
MovePlayer endp

; Brief impressions of the missing swimmers. Count real movement, not time
; spent in the menu, behind a locker door or reading the evacuation plan.
.data?
nextFright dd ?
.code

RollFright proc
    imul eax,runSeed,1664525
    add eax,1013904223
    mov runSeed,eax
    shr eax,16
    ret
RollFright endp

NewNight proc
    mov eax,tick
    .if !mode
        xor eax,dword ptr startup
    .endif
    imul eax,eax,045d9f3bh
    mov runSeed,eax
    mov scareType,0
    mov scareTicks,0
    mov scareCount,0
    mov frightVoice,0
    call RollFright
    and eax,127
    add eax,208
    mov nextFright,eax
    ret
NewNight endp

Disturb proc
    .if scareTicks
        dec scareTicks
        ret
    .endif
    .if !isWalking || hiddenIn || (actions & MAP_KEY) || scareCount >= 3
        ret
    .endif
    .if hunterState && hunterDistance < 612
        ret
    .endif
    dec nextFright
    jnz later
    call RollFright
    and eax,2
    dec eax
    mov frightSide,eax
    .if !scareCount
        call RollFright
        xor edx,edx
        mov ecx,3
        div ecx
        inc edx
        mov scareType,edx
    .else
        inc scareType
        .if scareType == 4
            mov scareType,1
        .endif
    .endif
    inc scareCount
    mov scareTicks,42
    mov eax,scareType
    mov frightVoice,eax
    call RollFright
    and eax,511
    imul ecx,scareCount,588
    add eax,ecx
    mov nextFright,eax
later:
    ret
Disturb endp

; Split nails and four long jointed fingers. The band still carries
; the red stripe of the public session.
WebbedHand proc uses ebx
    local x1:sdword, x2:sdword, x3:sdword, endZ:sdword
    invoke Tube,-8,6,-67,0,1,-7,7,5,10,T_FLESH
    invoke Tube,-1,1,-17,0,1,-15,6,6,12,T_BONE
    invoke Tube,-1,1,-16,0,1,-13,7,7,12,T_DARKRED
    invoke Tube,0,1,-13,0,1,-12,6,6,12,T_GOLD
    invoke Tube,0,0,-9,0,0,2,4,8,12,T_FLESH
    invoke Tube,0,0,2,0,0,6,8,5,12,T_FLESH
    invoke Tube,0,0,6,0,0,8,5,0,12,T_FLESH
    invoke Tube,-5,-5,-1,-1,-8,3,1,1,5,T_DARKRED
    invoke Tube,-1,-8,3,5,-6,2,1,0,5,T_STAIN
    invoke Tube,1,-7,4,1,-5,-5,1,0,5,T_DARKRED
    invoke Tube,1,-7,4,4,-6,5,1,0,5,T_STAIN
    invoke Tube,-5,-1,-3,-12,-6,1,3,2,6,T_BONE
    invoke Tube,-12,-6,1,-15,-9,7,2,1,6,T_BONE
    invoke Tube,-15,-9,7,-14,-13,10,1,0,5,T_DARKRED
    mov ebx,-3
    .repeat
        imul eax,ebx,2
        mov x1,eax
        imul eax,ebx,4
        mov x2,eax
        lea eax,[eax+ebx]
        mov x3,eax
        mov eax,ebx
        imul eax,eax
        sar eax,1
        neg eax
        add eax,21
        mov endZ,eax
        invoke Tube,x1,0,3,x2,1,14,2,2,7,T_FLESH
        invoke Tube,x2,1,14,x3,-3,endZ,2,1,7,T_FLESH
        invoke Tube,x3,-3,endZ,x3,-8,endZ,1,1,6,T_BONE
        dec endZ
        invoke Tube,x3,-7,endZ,x3,-14,15,1,0,5,T_DARKRED
        add ebx,2
    .until sdword ptr ebx > 3
    ret
WebbedHand endp

; One open drain, inside another. The outer ring collapses into
; the inner teeth as it reaches the swimmer.
Maw proc
    local rowRadius:sdword, spoke:sdword, lipX:sdword,lipZ:sdword,tipX:sdword,tipZ:sdword
    invoke Tube,0,1,0,0,0,0,30,0,28,T_INK
    invoke Tube,0,-2,0,0,0,0,26,32,28,T_FLESH
    invoke Tube,0,-5,0,0,-2,0,19,26,28,T_STAIN
    invoke Tube,0,-6,0,0,-5,0,14,19,28,T_DARKRED
    invoke Tube,0,0,0,0,-4,0,12,8,17,T_STAIN
    invoke Tube,0,-4,0,0,-6,0,8,0,17,T_BONE
    invoke Tube,0,-5,0,0,-7,0,6,0,15,T_INK
    invoke Tube,2,-7,1,2,-8,1,1,0,7,T_LAMP
    push 28
    mov spoke,0
    .repeat
        mov eax,spoke
        imul eax,eax,23
        xor eax,spoke
        shr eax,1
        and eax,7
        add eax,9
        mov rowRadius,eax
        fild spoke
        fmul radian
        fidiv dword ptr [esp]
        fsincos
        fld st(0)
        fimul rowRadius
        fistp tipX
        fmul skinTone
        fistp lipX
        fld st(0)
        fimul rowRadius
        fistp tipZ
        fmul skinTone
        fistp lipZ
        invoke Tube,lipX,-4,lipZ,tipX,-11,tipZ,3,0,5,T_BONE
        invoke Tube,lipX,1,lipZ,tipX,-6,tipZ,4,1,6,T_STAIN
        inc spoke
    .until spoke >= 28
    add esp,4
    ret
Maw endp

VisionMesh proc uses ebx esi edi
    local depth:sdword,slide:sdword,fall:sdword
    .if gameState != IN_BATHS || !scareTicks || hiddenIn
        ret
    .endif
    mov ebx,numFaces
    ; A fast approach, then a different exit for each apparition.
    mov edi,scareTicks
    sub edi,19
    mov eax,edi
    imul eax,eax
    sar eax,1
    add eax,46
    mov depth,eax
    imul eax,edi,2
    mov fall,eax
    mov slide,0
    .if scareType == 1
        call FaceMesh
        invoke Tube,0,3,-7,0,4,-47,8,15,12,T_FLESH
        invoke Tube,-31,10,-61,0,3,-39,8,15,10,T_DARKRED
        invoke Tube,31,10,-61,0,3,-39,8,15,10,T_DARKRED
        mov eax,edi
        imul eax,frightSide
        mov slide,eax
    .elseif scareType == 2
        call WebbedHand
        imul eax,edi,3
        imul eax,frightSide
        mov slide,eax
        add fall,10
        add depth,2
    .else
        call Maw
        mov fall,0
        add depth,18
        mov eax,edi
        neg eax
        add eax,6
        mov slide,eax
    .endif
    call MakeCamera
    movaps xmm0,rightVec
    movaps basisA,xmm0
    movaps xmm1,look
    movaps basisB,xmm1
    movaps xmm2,downVec
    xorps xmm2,neg4
    movaps basisC,xmm2
    cvtsi2ss xmm3,slide
    splat xmm3
    mulps xmm0,xmm3
    cvtsi2ss xmm3,depth
    splat xmm3
    mulps xmm1,xmm3
    cvtsi2ss xmm3,fall
    splat xmm3
    mulps xmm2,xmm3
    addps xmm0,xmm1
    subps xmm0,xmm2
    addps xmm0,eye
    movaps basisO,xmm0
    invoke TransformBatch,ebx
    .while ebx < numFaces
        mov esi,ebx
        shl esi,7
        add esi,offset faces
        movaps xmm0,[esi+F_N]
        movaps xmm2,xmm0
        dot3 xmm0,downVec,xmm1
        dot3 xmm2,rightVec,xmm1
        subss xmm0,xmm2
        mulss xmm0,shadeSide
        cvtss2si eax,xmm0
        add eax,63
        imul eax,10101h
        add eax,020b17h
        or dword ptr [esi+F_FLAGS],LIVE
        .if dword ptr [esi+F_M] == T_LAMP
            mov eax,0ffffffh
        .endif
        mov [esi+F_COLOR],eax
        inc ebx
    .endw
    ret
VisionMesh endp

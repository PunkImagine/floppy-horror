; All four channels share one pump cycle. The signal changes before
; the water rises, leaving room even for a late sprint off the mark.
TIDAL_PERIOD equ 348
YELLOW_AT equ 111
RED_AT equ 224

FloodControl proc uses ebx esi
    mov eax,areaTime
    xor edx,edx
    mov ecx,TIDAL_PERIOD
    div ecx
    mov waveAge,edx
    mov tideSignal,0
    .if edx >= RED_AT
        mov tideSignal,2
    .elseif edx >= YELLOW_AT
        mov tideSignal,1
    .endif
    mov waterBand,0
    cvtss2si esi,player[4]
    xor ebx,ebx
    .repeat
        mov eax,esi
        sub eax,bankY[ebx*4]
        js separated
        .if eax < 512
            lea ecx,[ebx+1]
            mov waterBand,ecx
            .break
        .endif
        lea ecx,[ebx+1]
        bts jobFlags,ecx
        inc ebx
    .until ebx == 4
separated:
    .if tideSignal == 2 && waterBand
        inc underTime
        .if underTime >= 38
            mov lossReason,6
            mov gameState,CAUGHT
            inc lostCount
            mov sceneTicks,0
            mov attackHeat,125
        .endif
    .else
        mov underTime,0
    .endif
    ret
FloodControl endp

ReadTide proc
    .if !station && (actions & USE_KEY)
        or jobFlags,1
        or artSeen,16
        mov inspection,5
    .elseif station == 5 && (pressed & USE_KEY)
        .if jobFlags >= 30
            invoke EnterFloor,6
        .endif
    .endif
    ret
ReadTide endp

; An arm in the surge, anchored to the waterline in the actual room.
; It remains visible on the wet deck when the player turns to the side.
BreakSurface proc uses ebx esi edi,px:sdword,py:sdword,depth:sdword
    local yawStep:real4
    cvtss2si eax,player[4]
    sub eax,py
    add eax,440
    cmp eax,964
    ja away
    mov ebx,numFaces
    call WebbedHand
    mov eax,waveAge
    sub eax,286
    cvtsi2ss xmm0,eax
    mulss xmm0,headTurn
    movss yawStep,xmm0
    fld yawStep
    fsincos
    fstp rotCos
    fstp rotSin
    call SetBasis
    mov eax,px
    sub eax,65
    cvtsi2ss xmm0,eax
    movss basisO,xmm0
    mov eax,py
    add eax,64
    cvtsi2ss xmm0,eax
    movss basisO[4],xmm0
    mov eax,depth
    lea eax,[eax*2-56]
    cvtsi2ss xmm0,eax
    movss basisO[8],xmm0
    invoke TransformBatch,ebx
    .while ebx < numFaces
        mov edi,ebx
        shl edi,7
        or dword ptr faces[edi+F_FLAGS],LIVE
        movss xmm0,real4 ptr faces[edi+F_N+8]
        mulss xmm0,shadeSide
        cvtss2si eax,xmm0
        add eax,101
        imul eax,10101h
        add eax,00152fh
        mov dword ptr faces[edi+F_COLOR],eax
        inc ebx
    .endw
away:
    ret
BreakSurface endp

WaterMesh proc uses ebx esi edi
    local levelZ:dword,x0:sdword,x1:sdword,tip:sdword,rear:sdword,litMat:dword
    mov levelZ,3
    mov litMat,T_FLUOR
    .if tideSignal == 1
        mov litMat,T_GOLD
    .elseif tideSignal == 2
        mov litMat,T_EMBER
        mov eax,waveAge
        sub eax,RED_AT
        mov edx,TIDAL_PERIOD
        sub edx,waveAge
        cmp eax,edx
        cmova eax,edx
        imul eax,3
        mov edx,103
        cmp eax,edx
        cmova eax,edx
        add eax,3
        mov levelZ,eax
    .endif
    xor ebx,ebx
    .repeat
        mov esi,bankX[ebx*4]
        lea eax,[esi-256]
        mov x0,eax
        mov edi,bankY[ebx*4]
        invoke Quad,x0,edi,levelZ,512,0,0,0,512,0,T_POOL
        mov edx,ebx
        shl edx,16
        or edx,SURGE
        or [eax+F_FLAGS],edx
        .if levelZ > 5
            invoke Quad,x0,edi,0,512,0,0,0,0,levelZ,T_POOL
            mov edx,ebx
            shl edx,16
            or edx,SURGE
            or [eax+F_FLAGS],edx
            lea eax,[edi+512]
            lea edx,[esi+256]
            invoke Quad,edx,eax,0,-512,0,0,0,0,levelZ,T_POOL
            mov edx,ebx
            shl edx,16
            or edx,SURGE
            or [eax+F_FLAGS],edx
            .if levelZ >= 41
                invoke BreakSurface,esi,edi,levelZ
            .endif
        .endif
        ; A luminous line across the lintel and two guide lamps.
        lea ecx,[esi-234]
        lea edx,[esi+234]
        mov x0,ecx
        mov x1,edx
        lea eax,[edi-10]
        mov tip,eax
        brick x0,tip,272,x1,edi,288,litMat
        mov edx,x0
        add edx,12
        brick x0,tip,9,edx,edi,213,litMat
        mov edx,x1
        sub edx,12
        brick edx,tip,9,x1,edi,213,litMat
        add edi,518
        lea eax,[edi-5]
        mov rear,eax
        brick x0,rear,268,x1,edi,281,litMat
        inc ebx
    .until ebx >= 4
    ret
WaterMesh endp

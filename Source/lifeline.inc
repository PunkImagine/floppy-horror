; A tied line stays taut only while backing down the painted runway.
; Returning to the kerb re-arms a slipped line. No held-use timer.
TowLine proc
    .if !(jobFlags & 8) || (jobFlags & 16)
        ret
    .endif
    .if floatClock < 36
        inc floatClock
    .endif
    cvtss2si eax,player
    add eax,205
    cmp eax,410
    ja slipped
    movss xmm0,cosYaw
    comiss xmm0,lookNorth
    jb slipped
    movss xmm0,pitch
    andps xmm0,abs4
    comiss xmm0,lookNorth
    ja slipped
    cvtss2si edx,player[4]
    mov eax,1754
    sub eax,edx
    jns lineOut
    xor eax,eax
lineOut:
    mov edx,eax
    sub edx,towLength
    cmp edx,7
    jg slipped
    .if eax > towLength && !(actions & 2)
        jmp slipped
    .endif
    mov towLength,eax
    .if eax >= 1060
        mov towLength,1060
        or jobFlags,16
        mov doorSound,1
    .endif
    ret
slipped:
    and jobFlags,7
    mov towLength,0
    mov floatClock,0
    tally inc mistakes
    mov workDelay,142
    mov workHint,2
    mov doorSound,2
    ret
TowLine endp

CastOff proc
    .if !station && (actions & USE_KEY)
        or jobFlags,1
        tally or artSeen,32
        mov inspection,6
    .elseif pressed & USE_KEY
        .if station == 1 && jobFlags == 1
            or jobFlags,2
            mov doorSound,1
        .elseif station == 2 && jobFlags == 3
            or jobFlags,4
            mov doorSound,1
        .elseif station == 3 && jobFlags == 7
            cvtss2si edx,player[4]
            mov eax,1754
            sub eax,edx
            jns beginPull
            xor eax,eax
        beginPull:
            mov towLength,eax
            mov workDelay,0
            or jobFlags,8
            invoke PlayTrack,5,0
        .elseif station == 3 && jobFlags == 31
            or jobFlags,32
            mov workDelay,222
            mov workHint,1
            call RollFright
            and eax,1
            inc eax
            mov scareType,eax
            mov frightVoice,eax
            mov scareTicks,42
            mov frightSide,1
        .elseif station == 4 && jobFlags == 63
            invoke EnterFloor,7
        .else
            mov doorSound,2
        .endif
    .endif
    ret
CastOff endp

; A ring in the horizontal plane. The alternating bands let the player
; judge how far the catch is from the near wall, even in the dark.
FloatingRing proc uses ebx esi edi
    local prevX:sdword,prevY:sdword,nextX:sdword,nextY:sdword
    mov ebx,0
    mov prevX,56
    mov prevY,0
    push 56
    push 24
    push 0
    .repeat
        inc ebx
        mov [esp],ebx
        fild dword ptr [esp]
        fmul radian
        fidiv dword ptr [esp+4]
        fsincos
        fimul dword ptr [esp+8]
        fistp nextX
        fimul dword ptr [esp+8]
        fistp nextY
        mov edi,T_RED
        test ebx,4
        jz rimPart
        mov edi,T_WHITE
    rimPart:
        pipe prevX,prevY,0,nextX,nextY,0,9,edi,8
        mov eax,nextX
        mov prevX,eax
        mov edx,nextY
        mov prevY,edx
    .until ebx == 24
    add esp,12
    ret
FloatingRing endp

; Long wet hair, one covered eye, a torn jaw and a numbered wristband.
; Model space is anchored to the water line inside the sling.
Swimmer proc uses ebx esi edi
    local sx:sdword,sx2:sdword,handZ:sdword
    invoke Tube,0,3,-14,0,8,33,19,30,15,T_DRESSING
    invoke Tube,0,8,33,0,7,43,30,10,15,T_DRESSING
    pipe 0,7,35,0,2,58,8,T_FLESH
    invoke Tube,0,2,46,0,1,55,7,15,16,T_BONE
    invoke Tube,0,1,55,0,4,73,15,16,16,T_FLESH
    invoke Tube,0,4,73,0,6,82,17,5,15,T_BLACK
    invoke Tube,0,6,82,0,6,83,5,0,15,T_BLACK
    invoke Tube,0,0,66,-2,3,75,17,18,16,T_DRESSING
    pipe -13,-10,57,9,-14,73,6,T_DRESSING
    pipe 8,-9,63,8,-14,63,5,T_INK
    invoke Tube,8,-14,63,8,-15,63,5,0,10,T_INK
    invoke Tube,7,-15,64,7,-16,64,2,0,8,T_LAMP
    invoke Tube,1,-10,62,1,-17,57,3,2,7,T_BONE
    invoke Tube,0,-13,52,0,-15,52,6,3,12,T_DARKRED
    invoke Tube,0,-15,52,0,-16,52,4,0,10,T_INK
    mov ebx,-1
    .repeat
        mov esi,12
        .repeat
            imul eax,esi,7
            and eax,15
            sub eax,4
            mov handZ,eax
            mov edi,esi
            imul edi,ebx
            lea eax,[esi+4]
            imul eax,ebx
            mov sx,eax
            lea edx,[esi+9]
            imul edx,ebx
            mov sx2,edx
            invoke Tube,edi,3,73,sx,0,49,4,5,6,T_BLACK
            invoke Tube,sx,0,49,sx2,-15,handZ,5,1,6,T_INK
            add esi,3
        .until esi > 21
        imul edi,ebx,26
        imul esi,ebx,42
        invoke Tube,edi,5,30,esi,-22,13,9,7,9,T_DRESSING
        invoke Tube,esi,-22,13,edi,-47,13,7,5,9,T_FLESH
        pipe edi,-46,13,edi,-52,11,6,T_GOLD
        invoke Tube,edi,-52,11,edi,-59,8,5,6,9,T_BONE
        lea edx,[edi-5]
        mov sx,edx
        .repeat
            invoke Tube,sx,-59,9,sx,-65,3,2,2,6,T_BONE
            invoke Tube,sx,-65,3,sx,-66,-3,2,1,6,T_FLESH
            add sx,3
            mov eax,sx
            sub eax,edi
        .until sdword ptr eax > 5
        add ebx,2
    .until sdword ptr ebx > 1
    ; The tag hangs over the rim from her right hand.
    pipe -26,-46,19,-27,-69,10,1,T_GOLD,6
    plate -35,-70,-2,16,0,13,T_LANE,232,16
    ret
Swimmer endp

HangingLine proc uses ebx esi edi
    local prevX:sdword,prevZ:sdword,nextX:sdword,nextZ:sdword,curY:sdword
    mov esi,3542
    mov prevX,-1680
    mov prevZ,181
    push 46
    push 32
    push 24
    push 0
    xor ebx,ebx
    .repeat
        inc ebx
        mov [esp],ebx
        fild dword ptr [esp]
        fmul radian
        fidiv dword ptr [esp+4]
        fsincos
        fimul dword ptr [esp+12]
        fistp nextZ
        fimul dword ptr [esp+8]
        fistp nextX
        add nextZ,135
        sub nextX,1680
        mov edi,T_GOLD
        test ebx,8
        jz tone
        mov edi,T_DRESSING
    tone:
        mov eax,ebx
        shr eax,2
        neg eax
        add eax,3542
        mov curY,eax
        pipe prevX,esi,prevZ,nextX,curY,nextZ,3,edi,8
        mov esi,curY
        mov eax,nextZ
        mov prevZ,eax
        mov eax,nextX
        mov prevX,eax
    .until ebx == 112
    add esp,16
    pipe prevX,esi,prevZ,-1622,3490,104,3,T_GOLD
    pipe -1622,3490,104,-1626,3467,83,3,T_GOLD
    pipe -1626,3467,83,-1650,3461,53,3,T_GOLD
    pipe -1650,3461,53,-1654,3461,40,4,T_DARKRED
    ret
HangingLine endp

RescueMesh proc uses ebx esi edi
    local lift:sdword,edge:sdword,azimuth:real4,dropAt:sdword,waterline:sdword
    .if !(jobFlags & 2)
        call HangingLine
    .elseif jobFlags & 4
        mov esi,1579
        .repeat
            lea eax,[esi+9]
            invoke Tube,esi,3280,154,eax,3280,154,60,55,16,T_GOLD
            add esi,10
        .until esi >= 1799
        pipe 1780,3280,208,1862,3279,436,3,T_GOLD
    .endif
    ; A small breathing motion on the surface, then a short ballistic cast.
    cvtsi2ss xmm0,areaTime
    mulss xmm0,floatRate
    movss azimuth,xmm0
    fld azimuth
    fsin
    fstp azimuth
    movss xmm0,azimuth
    addss xmm0,xmm0
    cvtss2si eax,xmm0
    add eax,23
    mov waterline,eax
    mov edi,3065
    sub edi,towLength
    mov ebx,numFaces
    .if !(jobFlags & 32)
        call Swimmer
        mov rotSin,0
        mov rotCos,3f800000h
        call SetBasis
        mov basisO,0
        cvtsi2ss xmm0,edi
        movss basisO[4],xmm0
        cvtsi2ss xmm0,waterline
        movss basisO[8],xmm0
        invoke TransformBatch,ebx
    .endif
    .if jobFlags & 8
        mov esi,numFaces
        call FloatingRing
        mov eax,waterline
        mov lift,eax
        .if floatClock < 36
            mov ecx,36
            sub ecx,floatClock
            mov eax,edi
            sub eax,1900
            imul eax,ecx
            xor edx,edx
            push 36
            div dword ptr [esp]
            add esp,4
            sub edi,eax
            mov eax,floatClock
            add eax,6
            imul eax,ecx
            shr eax,1
            add lift,eax
        .endif
        mov rotSin,0
        mov rotCos,3f800000h
        call SetBasis
        mov basisO,0
        cvtsi2ss xmm0,edi
        movss basisO[4],xmm0
        cvtsi2ss xmm0,lift
        movss basisO[8],xmm0
        invoke TransformBatch,esi
        sub edi,56
        .if jobFlags & 16
            pipe 84,1892,22,0,edi,lift,2,T_GOLD
        .else
            cvtss2si eax,player
            add eax,26
            mov edge,eax
            cvtss2si edx,player[4]
            add edx,7
            mov dropAt,edx
            pipe edge,dropAt,95,0,edi,lift,2,T_GOLD
        .endif
    .endif
    .while ebx < numFaces
        mov esi,ebx
        shl esi,7
        add esi,offset faces
        or dword ptr [esi+F_FLAGS],LIVE
        movss xmm0,real4 ptr [esi+F_N]
        mulss xmm0,shadeSide
        movss xmm1,real4 ptr [esi+F_N+8]
        mulss xmm1,skinTone
        addss xmm0,xmm1
        cvtss2si eax,xmm0
        add eax,97
        imul eax,10101h
        add eax,000d17h
        .if dword ptr [esi+F_M] == T_LAMP
            mov eax,0ffffffh
        .endif
        mov [esi+F_COLOR],eax
        inc ebx
    .endw
    ret
RescueMesh endp

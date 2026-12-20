; Intersect the actual centre sight ray with the enamel plane, then
; convert its bearing around the spindle into the nearest minute.
.data
dialPlane real4 2088.0
dialCentre real4 172.0
innerLimit real4 784.0
outerLimit real4 13456.0
.code

ClockSight proc
    local xHit:real4,zHit:real4
    mov onClock,0
    .if jobFlags & 2
        .if lastGlimpse
            cvtss2si eax,player[4]
            .if eax >= lastGlimpse
                mov lastGlimpse,0
                call RollFright
                and eax,2
                dec eax
                mov frightSide,eax
                call RollFright
                and eax,1
                add eax,2
                mov scareType,eax
                mov frightVoice,eax
                mov scareTicks,42
            .endif
        .endif
        ret
    .endif
    .if !jobFlags || station != 1 || (actions & MAP_KEY)
        ret
    .endif
    movss xmm0,cosYaw
    comiss xmm0,faceLimit
    jb missed
    movss xmm1,dialPlane
    subss xmm1,player[4]
    comiss xmm1,zero
    jbe missed
    divss xmm1,xmm0
    movss xmm0,sinYaw
    mulss xmm0,xmm1
    addss xmm0,player
    movss xHit,xmm0
    fld pitch
    fptan
    fstp st(0)
    fstp zHit
    mulss xmm1,zHit
    addss xmm1,eyeLevel
    addss xmm1,bob
    subss xmm1,dialCentre
    movss zHit,xmm1
    mulss xmm0,xmm0
    mulss xmm1,xmm1
    addss xmm0,xmm1
    comiss xmm0,innerLimit
    jb missed
    comiss xmm0,outerLimit
    ja missed
    fld xHit
    fld zHit
    fpatan
    fdiv tickAngle
    fistp onClock
    mov eax,onClock
    test eax,eax
    jns positive
    add eax,60
positive:
    mov minute,eax
    mov onClock,1
missed:
    ret
ClockSight endp

; Four vertical strips run in eight detents each. E holds them in view.
; A/D select, W/S translate the chosen strip by one perforation.
AlignPortrait proc
    mov inspection,9
    tally or artSeen,256
    .if !(jobFlags & 4)
        .if pressed & 4
            dec stripChoice
        .elseif pressed & 8
            inc stripChoice
        .endif
        and stripChoice,3
        mov eax,stripChoice
        .if pressed & 1
            sub stripRow[eax],32
        .elseif pressed & 2
            add stripRow[eax],32
        .endif
        .if pressed & 15
            mov menuSound,1
        .endif
        .if !dword ptr stripRow
            or jobFlags,4
            invoke PlayTrack,8,0
            mov workDelay,154
        .endif
    .endif
    ret
AlignPortrait endp

PayOut proc
    .if !station && (actions & USE_KEY)
        or jobFlags,1
        tally or artSeen,128
        mov inspection,8
    .elseif station == 4 && (jobFlags & 2) && (actions & USE_KEY)
        call AlignPortrait
    .elseif pressed & USE_KEY
        .if station == 1 && jobFlags == 1 && onClock
            .if minute == 17
                or jobFlags,2
                mov workDelay,224
                mov workHint,1
                mov photoFlash,7
                invoke PlayTrack,7,0
                call RollFright
                and eax,255
                add eax,2320
                mov lastGlimpse,eax
            .else
                tally inc mistakes
                mov workHint,2
                mov workDelay,180
                mov doorSound,2
                mov blackout,14
            .endif
        .elseif station >= 2 && station <= 3 && jobFlags == 7
            mov eax,station
            sub eax,2
            mov nightShift,eax
            call ComeHome
        .else
            mov doorSound,2
        .endif
    .endif
    ret
PayOut endp

TicketMesh proc uses ebx esi edi
    ; A stopped minute hand and a separate brass hour hand just past 3.
    mov esi,T_RED
    mov edi,T_EMBER
    .if jobFlags & 2
        mov esi,T_GOLD
    .endif
    .if jobFlags == 7
        mov edi,T_FLUOR
    .else
        brick -104,3408,104,104,3415,238,T_GRATE
        brick -114,3406,167,114,3408,175,T_GOLD
    .endif
    invoke Tube,0,2083,172,49,2083,159,5,3,10,T_PIPE
    invoke DialPosition,minute,103
    add edx,172
    invoke Tube,0,2079,172,eax,2079,edx,4,2,9,esi
    invoke Tube,0,2084,172,0,2071,172,9,8,16,T_STEEL
    invoke Tube,0,2071,172,0,2069,172,8,0,16,T_GOLD
    mov ebx,-1620
    .repeat
        lea eax,[ebx-89]
        lea edx,[ebx+89]
        brick eax,4332,185,edx,4344,193,edi
        lea eax,[ebx+133]
        lea edx,[ebx+165]
        brick eax,4264,159,edx,4268,165,edi
        add ebx,3240
    .until sdword ptr ebx >= 1650
    ret
TicketMesh endp

; Seen from the attendant's end of the hall. The cord swings into view
; under the new keeper's sleeve. It is not part of the end-card graphics.
NextWatch proc uses ebx esi
    local j:sdword
    mov ebx,numFaces
    fild sceneTicks
    fmul heaveTime
    fsin
    push 3
    fimul dword ptr [esp]
    add esp,4
    fistp j
    call WebbedHand
    pipe -16,-10,5,-11,-13,15,1,T_INK,5
    pipe -11,-13,15,8,-14,-13,1,T_INK,5
    pipe 8,-14,-13,2,-13,11,1,T_INK,5
    pipe 6,-15,-15,10,-15,-15,4,T_GOLD,12
    invoke Tube,10,-15,-15,11,-15,-15,4,0,12,T_FERRIC
    brick 6,-19,-16,10,-13,-13,T_GOLD
    brick 6,-25,-14,10,-17,-12,T_GOLD
    brick 7,-21,-14,9,-18,-11,T_INK
    mov rotCos,3f800000h
    mov rotSin,0
    call SetBasis
    loadi xmm0,-201
    movss basisO,xmm0
    loadi xmm0,1096
    movss basisO[4],xmm0
    mov eax,j
    add eax,160
    cvtsi2ss xmm0,eax
    movss basisO[8],xmm0
    invoke TransformBatch,ebx
    .while ebx < numFaces
        mov esi,ebx
        shl esi,7
        or dword ptr faces[esi+F_FLAGS],LIVE
        movss xmm0,real4 ptr faces[esi+F_N]
        mulss xmm0,shadeSide
        cvtss2si eax,xmm0
        add eax,74
        imul eax,10101h
        add eax,1e1206h
        mov dword ptr faces[esi+F_COLOR],eax
        inc ebx
    .endw
    ret
NextWatch endp

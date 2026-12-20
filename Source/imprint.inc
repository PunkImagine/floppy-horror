; Only the attendant can close the floor contact. Light, a whistle and
; footsteps attract him through normal perception and navigation.
MatSensor proc
    .if jobFlags != 3
        ret
    .endif
    cvtss2si eax,hunter
    add eax,245
    cmp eax,490
    ja clear
    cvtss2si edx,hunter[4]
    sub edx,2138
    cmp edx,464
    ja clear
    or jobFlags,4
    mov stunned,224
    mov hunterTouch,0
    mov valveNoise,0
    mov workDelay,208
    mov shutter,1
    mov photoFlash,8
    invoke PlayTrack,6,16
clear:
    ret
MatSensor endp

FileCopy proc
    .if !station && (actions & USE_KEY)
        or jobFlags,1
        tally or artSeen,64
        mov inspection,7
    .elseif station == 2 && jobFlags == 3 && (pressed & WHISTLE_KEY)
        ; This horn uses a long resonator to carry the sound down the stacks.
        mov valveNoise,413
        mov whistleSound,1
    .elseif pressed & USE_KEY
        .if station == 1 && jobFlags == 1
            or jobFlags,2
            mov doorSound,1
            xorps xmm0,xmm0
            movaps hunter,xmm0
            loadi xmm0,4090
            movss hunter[4],xmm0
            mov hunterState,1
            mov hunterAlert,0
            call PatrolGoal
            mov blackout,16
            tally inc huntEvents
        .elseif station == 3 && jobFlags == 7
            or jobFlags,8
            mov doorSound,1
            mov valveNoise,38
            mov workDelay,196
        .elseif station == 4 && jobFlags == 15
            invoke EnterFloor,8
        .else
            mov doorSound,2
        .endif
    .endif
    ret
FileCopy endp

ImprintMesh proc uses ebx esi edi
    local lowZ:sdword,outPos:sdword
    mov ebx,T_INK
    mov esi,180
    .if jobFlags & 2
        mov ebx,T_EMBER
        brick -527,1933,102,-369,2050,107,T_GAUZE
    .endif
    .if jobFlags & 4
        mov ebx,T_FLUOR
        .if jobFlags == 7 && workDelay >= 168
            mov esi,104
            .if workDelay < 185
                mov eax,185
                sub eax,workDelay
                shl eax,2
                add esi,eax
            .endif
        .endif
        brick -490,1938,107,-394,1998,109,T_DARKRED
        .if jobFlags == 7 && workDelay < 185
            mov eax,workDelay
            sub eax,151
            jns feeding
            xor eax,eax
        feeding:
            lea eax,[eax*2+3108]
            mov outPos,eax
            brick 1634,outPos,116,1826,3184,120,T_GAUZE
            .if workDelay < 151
                ; Reuse the report as a hanging strip. Feed it downwards
                ; from under the roll; cut the printed page at its top edge.
                mov edi,116
                .if workDelay > 122
                    mov eax,151
                    sub eax,workDelay
                    lea edi,[eax*4]
                .endif
                mov eax,121
                sub eax,edi
                invoke Quad,1634,3107,eax,192,0,0,0,0,edi,T_PRINT+6
                mov edx,256
                sub edx,edi
                mov [eax+F_T],edx
                .if workDelay < 120
                    ; Wet tread across the forged entry.
                    mov esi,1676
                    .repeat
                        lea eax,[esi+6]
                        brick esi,3104,63,eax,3106,86,T_DARKRED
                        add esi,10
                    .until esi > 1718
                    brick 1732,3104,69,1750,3106,83,T_DARKRED
                .endif
            .endif
        .endif
    .endif
    brick -119,2128,4,119,2141,7,ebx
    brick -119,2598,4,119,2611,7,ebx
    brick -446,2242,317,-396,2257,361,ebx
    brick 396,2242,317,446,2257,361,ebx
    pipe -453,2024,esi,-453,2024,219,28,T_STEEL,10
    lea eax,[esi+21]
    mov lowZ,eax
    brick -547,1932,esi,-357,2090,lowZ,T_DARKRED
    .if jobFlags & 4
        brick 1551,3151,112,1578,3178,182,ebx
    .endif
    ret
ImprintMesh endp

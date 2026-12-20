; When a fuse powers the motor, the grille lifts between both maintenance
; rooms. Use the same change for movement, sound occlusion and pursuit.
.data?
gateGrid db CELLS dup(?)
.code

ShutterBox proc
    brick -80,2100,0,80,2510,310,-1,SOLID
    ret
ShutterBox endp

BakeClosed proc uses esi edi
    call ShutterBox
    call BakeGrid
    mov esi,offset grid
    mov edi,offset gateGrid
    mov ecx,CELLS/4
    rep movsd
    dec numBoxes
    ret
BakeClosed endp

GateState proc uses esi edi,opening:dword
    .if opening
        dec numBoxes
        mov esi,gateOpen
    .else
        call ShutterBox
        mov leverTime,0
        mov esi,offset gateGrid
    .endif
    mov edi,offset grid
    mov ecx,CELLS/4
    rep movsd
    mov floodTarget,-1
    ret
GateState endp

; One free hand. The other holds the torch. Allow either order, and
; let the visitor put a fuse back into its original rack.
SwitchCabinet proc uses ebx
    .if !station
        .if actions & USE_KEY
            .if !(jobFlags & 1)
                mov menuSound,1
                tally or artSeen,8
                or jobFlags,1
            .endif
            mov inspection,4
        .endif
        ret
    .endif
    .if !(pressed & USE_KEY)
        ret
    .endif
    .if station == 5
        .if jobFlags == 21
            invoke EnterFloor,5
        .else
            mov doorSound,2
        .endif
        ret
    .endif
    .if !jobFlags
        mov doorSound,2
        ret
    .endif
    mov doorSound,1
    mov workDelay,138
    mov workHint,0
    mov ebx,station
    or ebx,1
    .if !(station & 1)
        sub ebx,2
    .endif
    lea ecx,[ebx+1]
    bt jobFlags,ecx
    jc activated
    bt jobFlags,ebx
    jc carrying
    .if !(station & 1)
        jmp incorrect
    .endif
    .if jobFlags & 10
        mov workHint,1
        jmp warning
    .endif
    bts jobFlags,ebx
    .if !hunterState
        xorps xmm0,xmm0
        movaps hunter,xmm0
        loadi xmm0,4340
        movss hunter[4],xmm0
        mov hunterState,2
        movaps xmm0,player
        movaps hunterGoal,xmm0
        mov hunterAlert,255
        tally inc huntEvents
        mov blackout,31
        mov workHint,4
    .endif
    mov valveNoise,29
    .if ebx == 3
        mov valveNoise,106
    .endif
    ret
carrying:
    btr jobFlags,ebx
    .if station & 1
        mov workHint,3
        ret
    .endif
    bts jobFlags,ecx
    mov valveNoise,34
    .if ebx == 1
        mov leverTime,66
        ; The motor whine draws him down the east aisle.
        mov valveNoise,179
        invoke PlayTrack,3,7
        mov workHint,5
    .else
        mov shutter,1
        mov workHint,6
    .endif
    mov blackout,13
    ret
activated:
    mov workHint,7
    ret
incorrect:
    mov workHint,2
warning:
    mov doorSound,2
    tally inc mistakes
    ret
SwitchCabinet endp

; The cabinet itself is baked. Add only the fuse, lamp and state flag.
CircuitMesh proc uses ebx esi edi
    local x:sdword,y:sdword,base:sdword,rim:sdword,col:dword,liftZ:sdword
    mov esi,offset electricJobs+16
    mov ebx,1
    .repeat
        mov eax,[esi]
        mov edx,[esi+4]
        sub edx,36
        mov x,eax
        mov y,edx
        mov col,T_RED
        .if ebx > 2
            mov col,T_WHITE
        .endif
        mov edi,T_EMBER
        .if ebx & 1
            mov eax,3
            mov ecx,ebx
            shl eax,cl
            test jobFlags,eax
            jnz absent
        .else
            bt jobFlags,ebx
            jnc absent
        .endif
        mov edi,T_FLUOR
        pipe x,y,112,x,y,189,19,col,14
        pipe x,y,110,x,y,120,21,T_GOLD,14
        pipe x,y,181,x,y,191,21,T_GOLD,14
        pipe x,y,141,x,y,157,20,T_INK,14
    absent:
        mov edx,y
        add edx,15
        mov base,edx
        dec edx
        mov rim,edx
        invoke Tube,x,base,297,x,rim,297,13,0,13,edi
        mov eax,x
        add eax,58
        mov ecx,eax
        sub ecx,8
        .if edi == T_FLUOR
            add ecx,16
        .endif
        mov edx,y
        add edx,13
        pipe eax,edx,193,ecx,edx,204,1,T_RED,5
        add esi,16
        inc ebx
    .until ebx > 4
    .if !(jobFlags & 4) || leverTime
        mov liftZ,0
        .if leverTime
            imul eax,leverTime,5
            neg eax
            add eax,330
            mov liftZ,eax
        .endif
        .if liftZ < 312
            brick -16,2100,liftZ,16,2510,314,T_GRATE
            mov eax,liftZ
            add eax,14
            brick -31,2100,liftZ,31,2510,eax,T_BORDER
        .endif
    .endif
    .if jobFlags & 4
        ; The live rotor can be seen through both mouths of the shortcut.
        mov edi,numFaces
        mov ebx,0
        .repeat
            pipe -84,0,0,84,0,0,8,T_BORDER
            pipe 0,-84,0,0,84,0,8,T_BORDER
            fild areaTime
            fmul pulleyRate
            fsincos
            fstp rotCos
            fstp rotSin
            call SetBasis
            loadi xmm0,2304
            movss basisO[4],xmm0
            loadi xmm0,305
            movss basisO[8],xmm0
            loadi xmm0,252
            .if !ebx
                xorps xmm0,neg4
            .endif
            movss basisO,xmm0
            invoke TransformBatch,edi
            mov edi,numFaces
            inc ebx
        .until ebx == 2
    .endif
    ret
CircuitMesh endp

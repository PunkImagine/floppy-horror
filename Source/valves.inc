; Three pressure stations. The hinge axes and moving hand wheels use the same
; local-to-world transform as moving actors. Local forward is negative Y.
.data
align 16
valveTone dd 0a6aaaaH,939393h,0badce1h,0
valveTurn real4 0.051
.data?
align 16
basisA real4 4 dup(?)
basisB real4 4 dup(?)
basisC real4 4 dup(?)
basisO real4 4 dup(?)
rotCos real4 ?
rotSin real4 ?
wheelPhase real4 ?
.code

SetBasis proc
    movss xmm0,rotCos
    movss xmm1,rotSin
    movaps xmm2,xmm1
    xorps xmm2,neg4
    unpcklps xmm2,xmm0
    unpcklps xmm0,xmm1
    ; A previous tilted head may have left nonzero Z components. Reset
    ; every lane before transforming the body or the next hand wheel.
    movq xmm0,xmm0
    movq xmm2,xmm2
    movaps basisA,xmm0
    movaps basisB,xmm2
    movaps xmm0,xmmword ptr unitZ
    movaps basisC,xmm0
    ret
SetBasis endp

rotateVector macro v,tmp1,tmp2
    movaps tmp1,v
    movaps tmp2,v
    splat v
    shufps tmp1,tmp1,55h
    shufps tmp2,tmp2,0aah
    mulps v,basisA
    mulps tmp1,basisB
    mulps tmp2,basisC
    addps v,tmp1
    addps v,tmp2
endm

TransformBatch proc uses esi ebx,fromIndex:dword
    mov ebx,fromIndex
    .while ebx < numFaces
        mov esi,ebx
        shl esi,7
        add esi,offset faces
        movaps xmm0,[esi+F_O]
        rotateVector xmm0,xmm1,xmm2
        addps xmm0,basisO
        movaps [esi+F_O],xmm0
        movaps xmm0,[esi+F_U]
        rotateVector xmm0,xmm1,xmm2
        movaps [esi+F_U],xmm0
        movaps xmm0,[esi+F_V]
        rotateVector xmm0,xmm1,xmm2
        movaps [esi+F_V],xmm0
        movaps xmm0,[esi+F_N]
        rotateVector xmm0,xmm1,xmm2
        movaps [esi+F_N],xmm0
        movss xmm3,real4 ptr [esi+F_RAD]
        movaps xmm0,[esi+F_CENTER]
        rotateVector xmm0,xmm1,xmm2
        addps xmm0,basisO
        movaps [esi+F_CENTER],xmm0
        movss real4 ptr [esi+F_RAD],xmm3
        .if dword ptr [esi+F_FLAGS] & BENT
            movq xmm0,qword ptr [esi+F_DELTA]
            movss xmm1,real4 ptr [esi+F_DELTA+8]
            movlhps xmm0,xmm1
            rotateVector xmm0,xmm1,xmm2
            movq qword ptr [esi+F_DELTA],xmm0
            shufps xmm0,xmm0,0aah
            movss real4 ptr [esi+F_DELTA+8],xmm0
        .endif
        inc ebx
    .endw
    ret
TransformBatch endp

ValveBasis proc idx:dword
    mov ecx,idx
    cvtsi2ss xmm0,valveX[ecx*4]
    cvtsi2ss xmm1,valveY[ecx*4]
    unpcklps xmm0,xmm1
    movq qword ptr basisO,xmm0
    mov dword ptr basisO[8],0
    mov dword ptr basisO[12],0
    mov eax,one
    .if ecx == 1
        mov rotSin,0bf800000h
        mov rotCos,0
    .else
        mov rotSin,0
        mov rotCos,eax
    .endif
    call SetBasis
    ret
ValveBasis endp

ValveMount proc uses esi,idx:dword
    local startFace:dword
    mov esi,idx
    mov eax,numFaces
    mov startFace,eax
    brick -89,38,12,89,73,262,T_ENAMEL
    brick -82,34,185,82,38,249,T_BLACK
    brick -78,31,190,78,34,192,T_GOLD
    brick -78,31,240,78,34,242,T_GOLD
    imul edx,esi,48
    push edx
    invoke Quad,-68,30,195,139,0,0,0,0,42,T_VALVE
    pop edx
    neg edx
    add edx,214
    mov [eax+F_T],edx
    pipe 0,26,0,0,26,179,19,T_RUST,12
    pipe 0,26,56,0,26,70,23,T_STRIPE,12
    pipe 0,26,155,0,26,169,23,T_STRIPE,12
    pipe 0,24,144,0,-1,144,12,T_STEEL
    pipe -57,30,5,-57,30,176,9,T_PIPE
    pipe 57,30,5,57,30,176,9,T_PIPE
    brick -61,13,16,-53,47,45,T_RUST
    brick 53,13,16,61,47,45,T_RUST
    brick -84,24,13,84,37,29,T_STRIPE
    brick -43,27,263,43,52,268,T_LAMP
    invoke ValveBasis,esi
    invoke TransformBatch,startFace
    ret
ValveMount endp

Stations proc
    brick -1870,2956,0,-1690,3040,268,-1,1
    brick 2246,1636,0,2330,1816,268,-1,1
    brick -90,4686,0,90,4770,268,-1,1
    lamp -1780,2810,224,556,202,162,94
    lamp 2099,1726,225,475,201,158,99
    lamp 0,4530,226,498,209,152,91
    invoke ValveMount,0
    invoke ValveMount,1
    invoke ValveMount,2
    ret
Stations endp

; Rotate the hands by 370 degrees over a complete turn.
Handwheel proc uses esi ebx edi,idx:dword
    local material:dword,wheelStart:dword,ax0:sdword,az0:sdword,ax1:sdword,az1:sdword
    mov esi,idx
    mov eax,numFaces
    mov wheelStart,eax
    mov material,T_GOLD
    mov wheelPhase,0
    bt valveMask,esi
    jnc notOpen
    mov material,T_AQUA
    jmp crankSet
notOpen:
    .if operating == esi
        cvtsi2ss xmm1,crank
        mulss xmm1,valveTurn
        movss wheelPhase,xmm1
    .endif
crankSet:
    xor ebx,ebx
    .repeat
        cvtsi2ss xmm0,ebx
        movss tubeCos,xmm0
        fld tubeCos
        fmul dialStep
        fadd wheelPhase
        fsincos
        fstp tubeCos
        fstp tubeSin
        loadi xmm0,36
        movaps xmm1,xmm0
        mulss xmm0,tubeCos
        mulss xmm1,tubeSin
        cvtss2si eax,xmm0
        cvtss2si edx,xmm1
        add edx,119
        mov ax1,eax
        mov az1,edx
        .if ebx
            pipe ax0,0,az0,ax1,0,az1,4,material,6
            .if !(ebx & 1)
                pipe 0,0,119,ax1,0,az1,3,material,5
            .endif
        .else
            pipe ax1,0,az1,ax1,-15,az1,4,T_RED,6
        .endif
        mov eax,ax1
        mov ax0,eax
        mov eax,az1
        mov az0,eax
        inc ebx
    .until ebx > 12
    pipe 0,12,119,0,-7,119,9,T_STEEL
    invoke Tube,0,-7,119,0,-8,119,9,0,8,T_ENAMEL
    invoke ValveBasis,esi
    loadi xmm0,25
    movss basisO[8],xmm0
    invoke TransformBatch,wheelStart
    mov edi,wheelStart
    ; loadi uses EAX. Load the scale before computing the face offset.
    loadi xmm1,38
    .while edi < numFaces
        mov eax,edi
        shl eax,7
        movss xmm0,real4 ptr faces[eax+F_N+8]
        mulss xmm0,xmm1
        cvtss2si edx,xmm0
        add edx,124
        imul edx,10101h
        mov dword ptr faces[eax+F_COLOR],edx
        inc edi
    .endw
    ret
Handwheel endp

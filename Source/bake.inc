; Light maps are rebuilt for this world at launch. Their samples sit on an
; eight-centimetre grid. Shadow rays are clipped to a light's local occluders.
.data
align 16
rayEpsilon real4 4 dup(0.00001)
bounce real4 14.0,12.0,10.0,0.0
align 16
nudge real4 4 dup(0.85)
luxStep real4 4 dup(8.0)
softCos real4 0.13
lightFall real4 0.0000095
maxRay real4 0.998
minRay real4 0.0001
.data?
align 16
rayStart real4 4 dup(?)
luxBase real4 4 dup(?)
luxU real4 4 dup(?)
luxV real4 4 dup(?)
luxNormal real4 4 dup(?)
luxTotal real4 4 dup(?)
lightSet dd MAXLAMP dup(?)
endsOfSet dd ?
casters dd MAXLAMP*MAXBOX dup(?)
lastCaster dd MAXLAMP dup(?)
.code
GatherCasters proc uses ebx esi edi
    xor ebx,ebx
    mov esi,offset lamps
    .while ebx < numLights
        imul edi,ebx,MAXBOX*4
        add edi,offset casters
        mov edx,offset boxes
        mov ecx,numBoxes
        movaps xmm0,[esi+L_POS]
        movss xmm4,real4 ptr [esi+L_RAD]
        mulss xmm4,xmm4
        .while ecx
            test dword ptr [edx+B_ATTR],CASTS
            jz skipCaster
            movaps xmm1,xmm0
            maxps xmm1,[edx+B_MIN]
            minps xmm1,[edx+B_MAX]
            subps xmm1,xmm0
            dot3 xmm1,xmm1,xmm2
            comiss xmm1,xmm4
            ja skipCaster
            comiss xmm1,zero
            jbe skipCaster
            mov [edi],edx
            add edi,4
        skipCaster:
            add edx,B_SIZE
            dec ecx
        .endw
        mov lastCaster[ebx*4],edi
        inc ebx
        add esi,L_SIZE
    .endw
    ret
GatherCasters endp

; Does box intersection [entry, exit] overlap the open light segment?
; xmm0 = light - sample, eax = light index.
RayClear proc
    addps xmm0,rayEpsilon
    rcpps xmm0,xmm0
    mov edx,lastCaster[eax*4]
    shl eax,14
    add eax,offset casters
    movaps xmm5,xmmword ptr rayStart
    .while eax < edx
        mov ecx,[eax]
        movaps xmm1,[ecx+B_MIN]
        movaps xmm2,[ecx+B_MAX]
        subps xmm1,xmm5
        subps xmm2,xmm5
        mulps xmm1,xmm0
        mulps xmm2,xmm0
        movaps xmm3,xmm1
        minps xmm1,xmm2
        maxps xmm3,xmm2
        ; Largest entry, smallest exit across X,Y,Z.
        movaps xmm2,xmm1
        shufps xmm2,xmm2,55h
        maxss xmm2,xmm1
        shufps xmm1,xmm1,0aah
        maxss xmm2,xmm1
        comiss xmm2,maxRay
        jae nextOccluder
        movaps xmm4,xmm3
        shufps xmm4,xmm4,55h
        minss xmm4,xmm3
        shufps xmm3,xmm3,0aah
        minss xmm4,xmm3
        comiss xmm4,minRay
        jbe nextOccluder
        comiss xmm4,xmm2
        jae rayHit
    nextOccluder:
        add eax,4
    .endw
    clc
    ret
rayHit:
    stc
    ret
RayClear endp

BakePoint proc uses ebx esi
    movaps xmm0,xmmword ptr bounce
    movaps luxTotal,xmm0
    mov ebx,offset lightSet
    .while ebx < endsOfSet
        mov esi,[ebx]
        movaps xmm0,[esi+L_POS]
        subps xmm0,rayStart
        movaps xmm1,xmm0
        dot3 xmm1,xmm0,xmm2
        movaps xmm3,xmm1
        mulss xmm3,real4 ptr [esi+L_INV]
        movss xmm4,one
        subss xmm4,xmm3
        comiss xmm4,zero
        jbe pointNext
        mulss xmm4,xmm4
        maxss xmm1,one
        rsqrtss xmm3,xmm1
        mulss xmm1,lightFall
        addss xmm1,one
        divss xmm4,xmm1
        movaps xmm2,xmm0
        dot3 xmm2,luxNormal,xmm1
        mulss xmm2,xmm3
        addss xmm2,softCos
        maxss xmm2,zero
        mulss xmm4,xmm2
        splat xmm4
        movaps xmm6,[esi+L_TINT]
        mulps xmm6,xmm4
        mov eax,esi
        sub eax,offset lamps
        xor edx,edx
        mov ecx,L_SIZE
        div ecx
        call RayClear
        jc pointNext
        addps xmm6,luxTotal
        movaps luxTotal,xmm6
    pointNext:
        add ebx,4
    .endw
    cvtps2dq xmm0,xmmword ptr luxTotal
    packssdw xmm0,xmm0
    packuswb xmm0,xmm0
    movd eax,xmm0
    ret
BakePoint endp

LightsForFace proc uses esi edi ebx,pFace:dword
    mov ebx,pFace
    mov esi,offset lamps
    mov edi,offset lightSet
    mov ecx,numLights
    .while ecx
        movaps xmm0,[esi+L_POS]
        subps xmm0,[ebx+F_CENTER]
        movaps xmm1,xmm0
        dot3 xmm1,[ebx+F_N],xmm2
        comiss xmm1,zero
        jb skipLamp
        comiss xmm1,real4 ptr [esi+L_RAD]
        ja skipLamp
        dot3 xmm0,xmm0,xmm2
        movss xmm1,real4 ptr [ebx+F_RAD]
        addss xmm1,real4 ptr [esi+L_RAD]
        mulss xmm1,xmm1
        comiss xmm0,xmm1
        ja skipLamp
        mov [edi],esi
        add edi,4
    skipLamp:
        add esi,L_SIZE
        dec ecx
    .endw
    mov endsOfSet,edi
    ret
LightsForFace endp

BakeWorld proc uses esi edi ebx
    local leftCount:dword,rows:dword,cols:dword,vCoord:dword
    call GatherCasters
    mov eax,numFaces
    mov numStatic,eax
    mov leftCount,eax
    mov esi,offset faces
    mov edi,offset lightAtlas
    .while leftCount
        test dword ptr [esi+F_FLAGS],GLOW
        jnz nextSurface
        invoke LightsForFace,esi
        .if endsOfSet == offset lightSet
            mov dword ptr [esi+F_COLOR],0a0c0eh
            jmp nextSurface
        .endif
        mov [esi+F_LUX],edi
        cvttss2si eax,real4 ptr [esi+F_W]
        shr eax,3
        add eax,2
        mov cols,eax
        shl eax,2
        mov [esi+F_STRIDE],eax
        cvttss2si edx,real4 ptr [esi+F_H]
        shr edx,3
        add edx,2
        mov rows,edx
        imul eax,edx
        add eax,edi
        cmp eax,offset lightAtlas+4*MAXLUX
        ja Fatal
        movaps xmm1,[esi+F_N]
        movaps luxNormal,xmm1
        mulps xmm1,nudge
        addps xmm1,[esi+F_O]
        movaps luxBase,xmm1
        movss xmm1,real4 ptr [esi+F_W]
        movss xmm2,real4 ptr [esi+F_H]
        splat xmm1
        splat xmm2
        movaps xmm3,[esi+F_U]
        movaps xmm4,[esi+F_V]
        divps xmm3,xmm1
        divps xmm4,xmm2
        movaps luxU,xmm3
        movaps luxV,xmm4
        mov vCoord,0
        .repeat
            xor ebx,ebx
            .repeat
                cvtsi2ss xmm1,ebx
                cvtsi2ss xmm2,vCoord
                minss xmm1,real4 ptr [esi+F_W]
                minss xmm2,real4 ptr [esi+F_H]
                splat xmm1
                splat xmm2
                mulps xmm1,luxU
                mulps xmm2,luxV
                addps xmm1,xmm2
                addps xmm1,luxBase
                movaps rayStart,xmm1
                call BakePoint
                stosd
                add ebx,8
                mov eax,ebx
                shr eax,3
            .until eax >= cols
            add vCoord,8
            dec rows
        .until zero?
    nextSurface:
        add esi,F_SIZE
        dec leftCount
    .endw
    sub edi,offset lightAtlas
    mov endLux,edi
    ret
BakeWorld endp

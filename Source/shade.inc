; Perspective texture sampling, bilinear light maps, depth haze and wet floors.
.data
fogColor dd 09151ah
uv16 real4 16.0
vignetteScale real4 0.000371
beamScale real4 0.00228
beamEnergy real4 134.0
align 16
nightLight dw 78,67,61,0,78,67,61,0
cutPower dw 32,25,24,0,32,25,24,0
lampTint dw 107,124,128,0,107,124,128,0
.data?
beamEnabled dd ?
align 16
sceneGain dw 8 dup(?)
distanceGain dw 4096*8 dup(?)
distanceFog dw 4096*8 dup(?)
distanceBeam dw 4096*8 dup(?)
vignette dd NPIX dup(?)
beam dd NPIX dup(?)
reflectIndex dd NPIX dup(?)
portraitIndex dd NPIX dup(?)
.code
LightSetting proc
    movdqa xmm0,xmmword ptr word128
    mov beamEnabled,1
    .if gameState == IN_BATHS
        movdqa xmm0,xmmword ptr nightLight
        mov eax,torch
        mov beamEnabled,eax
        .if hiddenIn
            mov beamEnabled,0
        .endif
        .if scareTicks > 10
            movdqa xmm0,xmmword ptr cutPower
        .endif
    .endif
    movdqa xmmword ptr sceneGain,xmm0
    ret
LightSetting endp

; EDX points at the upper left texel. ECX is the byte stride, EAX and
; EBX the vertical and horizontal fractions in units of 1/128. Share the
; interpolation kernel between room lighting and moving water caustics.
SampleLight proc
    movq xmm1,qword ptr [edx]
    movq xmm2,qword ptr [edx+ecx]
    punpcklbw xmm1,xmm7
    punpcklbw xmm2,xmm7
    movd xmm3,eax
    pshuflw xmm3,xmm3,0
    punpcklqdq xmm3,xmm3
    psubw xmm2,xmm1
    pmullw xmm2,xmm3
    psraw xmm2,7
    paddw xmm1,xmm2
    movd xmm3,ebx
    pshuflw xmm3,xmm3,0
    movhlps xmm2,xmm1
    psubw xmm2,xmm1
    pmullw xmm2,xmm3
    psraw xmm2,7
    paddw xmm1,xmm2
    ret
SampleLight endp

ShadeBand proc uses ebx esi edi,firstRow:dword,pastRow:dword
    local limit:dword,dst:dword,tu:dword,tv:dword,depth:dword,shine:dword
    mov eax,offset frame
    .if reflected == 2
        mov eax,offset portrait
    .elseif reflected
        mov eax,offset mirror
    .endif
    mov dst,eax
    mov edi,firstRow
    imul edi,imageW
    mov eax,pastRow
    imul eax,imageW
    mov limit,eax
    pxor xmm7,xmm7
    align 16
pixelLoop:
    movss xmm0,zBuffer[edi*4]
    comiss xmm0,zero
    jbe noPixel
    mov esi,faceIds[edi*4]
    movss xmm1,one
    divss xmm1,xmm0
    movss xmm2,uBuffer[edi*4]
    movss xmm3,vBuffer[edi*4]
    mulss xmm2,xmm1
    mulss xmm3,xmm1
    cvttss2si eax,xmm1
    cmp eax,3000
    ja noPixel
    mov depth,eax
    maxss xmm2,zero
    maxss xmm3,zero
    minss xmm2,real4 ptr [esi+F_W]
    minss xmm3,real4 ptr [esi+F_H]
    mulss xmm2,uv16
    mulss xmm3,uv16
    cvttss2si ebx,xmm2
    cvttss2si ecx,xmm3
    mov tu,ebx
    mov tv,ecx
    mov edx,[esi+F_M]
    .if edx >= T_SKIN && edx < T_DIAL && edx != T_SILVER && edx != T_MOSAIC && edx != T_MATTING
        ; Double before discarding the fraction so that odd texels survive.
        ; Light maps remain in world centimetres.
        add ebx,ebx
        add ecx,ecx
        add eax,eax
    .endif
    shr ebx,4
    shr ecx,4
    add ebx,[esi+F_S]
    add ecx,[esi+F_T]
    and ebx,255
    and ecx,255
    .if edx == T_CHECK && tu >= 4096 && tu < 8192 && tv >= 4096 && tv < 12288
        mov edx,T_STEPS
    .endif
    imul edx,PAGEBYTES
    cmp eax,680
    ja mip1
    shl ecx,8
    add ebx,ecx
    jmp sample
mip1:
    cmp eax,1360
    ja mip2
    shr ebx,1
    shr ecx,1
    shl ecx,7
    lea ebx,[ebx+ecx+65536]
    jmp sample
mip2:
    shr ebx,2
    shr ecx,2
    shl ecx,6
    lea ebx,[ebx+ecx+81920]
sample:
    mov eax,dword ptr pages[edx+ebx*4]
    movd xmm0,eax
    shr eax,24
    mov shine,eax
    punpcklbw xmm0,xmm7
    mov edx,[esi+F_LUX]
    test edx,edx
    jz flatLux
    ; Four 8-bit RGB samples. Seven fractional bits keep products in signed words.
    mov eax,tv
    shr eax,7
    mov ecx,[esi+F_STRIDE]
    imul eax,ecx
    add edx,eax
    mov eax,tu
    shr eax,7
    lea edx,[edx+eax*4]
    mov eax,tv
    and eax,127
    mov ebx,tu
    and ebx,127
    call SampleLight
    jmp lit
flatLux:
    movd xmm1,dword ptr [esi+F_COLOR]
    punpcklbw xmm1,xmm7
lit:
    mov eax,depth
    shl eax,4
    test dword ptr [esi+F_FLAGS],LIVE
    jnz emissive
    .if dword ptr [esi+F_M] != T_LAMP
        pmullw xmm1,xmmword ptr sceneGain
        psrlw xmm1,7
    .endif
    .if !reflected && beamEnabled
        movd xmm2,beam[edi*4]
        pshuflw xmm2,xmm2,0
        pmullw xmm2,xmmword ptr distanceBeam[eax]
        psrlw xmm2,7
        paddw xmm1,xmm2
        pminsw xmm1,xmmword ptr word255
    .endif
emissive:
    ; The image of the patient cuts through the front layer of mist.
    .if reflected == 2 && (dword ptr [esi+F_FLAGS] & LIVE)
        shr eax,1
        and eax,-16
    .endif
    pmullw xmm0,xmm1
    psrlw xmm0,7
    pmullw xmm0,xmmword ptr distanceGain[eax]
    psrlw xmm0,7
    paddw xmm0,xmmword ptr distanceFog[eax]
    test dword ptr [esi+F_FLAGS],SURGE
    jz noFlux
    mov eax,tu
    mov ecx,tv
    shr eax,6
    shr ecx,6
    and eax,127
    and ecx,127
    imul ecx,FLUX_ROW
    add eax,ecx
    mov edx,[esi+F_FLAGS]
    shr edx,16
    and edx,3
    imul edx,FLUX_PAGE*4
    lea edx,currentLight[edx+eax*4]
    mov ecx,FLUX_ROW*4
    mov eax,tv
    mov ebx,tu
    and eax,63
    and ebx,63
    add eax,eax
    add ebx,ebx
    call SampleLight
    mov eax,depth
    shl eax,4
    pmullw xmm1,xmmword ptr distanceGain[eax]
    psrlw xmm1,7
    paddw xmm0,xmm1
noFlux:
    cmp reflected,0
    jne packPixel
    .if dword ptr [esi+F_M] == T_SILVER
        ; Dark, clear regions return the reflected scene. Corrosion and
        ; de-silvered edges obscure it with the wall's local colour.
        mov ebx,portraitIndex[edi*4]
        movd xmm1,portrait[ebx*4]
        punpcklbw xmm1,xmm7
        movdqa xmm2,xmmword ptr word128
        psubusw xmm2,xmm0
        pmullw xmm1,xmm2
        psrlw xmm1,7
        paddw xmm0,xmm1
        jmp darkEdges
    .endif
    test dword ptr [esi+F_FLAGS],WET
    jz darkEdges
    mov ebx,reflectIndex[edi*4]
    .if dword ptr [esi+F_M] == T_POOL
        mov eax,tv
        shr eax,2
        mov ecx,tu
        shr ecx,4
        mov edx,tick
        shr edx,2
        add eax,edx
        add ecx,edx
        mov ch,al
        and ecx,65535
        movzx eax,water[ecx]
        sub eax,128
        sar eax,4
        imul eax,SWIDTH/2
        add eax,ebx
        cmp eax,NPIX/4-1
        cmovb ebx,eax
    .endif
    movd xmm1,mirror[ebx*4]
    punpcklbw xmm1,xmm7
    movd xmm2,shine
    pshuflw xmm2,xmm2,0
    pmullw xmm1,xmm2
    psrlw xmm1,7
    paddw xmm0,xmm1
darkEdges:
    movd xmm1,vignette[edi*4]
    pshuflw xmm1,xmm1,0
    pminsw xmm0,xmmword ptr word255
    pmullw xmm0,xmm1
    psrlw xmm0,7
packPixel:
    packuswb xmm0,xmm7
    movd eax,xmm0
    jmp savePixel
noPixel:
    mov eax,fogColor
savePixel:
    mov edx,dst
    mov [edx+edi*4],eax
    inc edi
    cmp edi,limit
    jb pixelLoop
    ret
ShadeBand endp

MakeFog proc uses esi ebx edi
    xor esi,esi
    pxor xmm7,xmm7
    .repeat
        mov eax,esi
        imul eax,esi
        shr eax,15
        cmp eax,128
        jbe boundedFog
        mov eax,128
    boundedFog:
        movd xmm0,eax
        pshuflw xmm0,xmm0,0
        movd xmm1,fogColor
        punpcklbw xmm1,xmm7
        pmullw xmm1,xmm0
        psrlw xmm1,7
        movdqa xmm2,xmmword ptr word128
        psubw xmm2,xmm0
        mov edx,esi
        shl edx,4
        movdqa xmmword ptr distanceGain[edx],xmm2
        movdqa xmmword ptr distanceFog[edx],xmm1
        mov eax,esi
        shr eax,4
        mov ecx,128
        sub ecx,eax
        jns beamOK
        xor ecx,ecx
    beamOK:
        movd xmm1,ecx
        pshuflw xmm1,xmm1,0
        pmullw xmm1,xmmword ptr lampTint
        psrlw xmm1,7
        movdqa xmmword ptr distanceBeam[edx],xmm1
        inc esi
    .until esi >= 4096
    xor edi,edi
    xor ebx,ebx
    .repeat
        xor esi,esi
        .repeat
            mov eax,SHEIGHT-1
            sub eax,ebx
            shr eax,1
            imul eax,SWIDTH/2
            mov edx,esi
            shr edx,1
            add eax,edx
            mov reflectIndex[edi*4],eax
            mov eax,ebx
            shr eax,1
            imul eax,SWIDTH/2
            add eax,edx
            mov portraitIndex[edi*4],eax
            lea eax,[esi-SWIDTH/2-9]
            lea edx,[ebx-SHEIGHT/2-16]
            imul eax,eax
            imul edx,edx
            add eax,edx
            cvtsi2ss xmm1,eax
            movaps xmm2,xmm1
            mulss xmm1,vignetteScale
            cvttss2si edx,xmm1
            mov eax,135
            sub eax,edx
            mov vignette[edi*4],eax
            mulss xmm2,beamScale
            movss xmm1,beamEnergy
            subss xmm1,xmm2
            maxss xmm1,zero
            ; A soft penumbra with a subtle reflector ring and spill.
            mulss xmm1,xmm1
            divss xmm1,beamEnergy
            cvttss2si eax,xmm1
            mov ecx,edx
            sub ecx,12
            jns ringFall
            neg ecx
        ringFall:
            mov edx,10
            sub edx,ecx
            jle noRing
            add eax,edx
        noRing:
            mov beam[edi*4],eax
            inc edi
            inc esi
        .until esi >= SWIDTH
        inc ebx
    .until ebx >= SHEIGHT
    ret
MakeFog endp

; Perspective texture sampling, bilinear light maps, depth haze and wet floors.
.data
fogColor dd 10232ah
uv16 real4 16.0
vignetteScale real4 0.000315
beamScale real4 0.00155
beamEnergy real4 58.0
.data?
align 16
distanceGain dw 4096*8 dup(?)
distanceFog dw 4096*8 dup(?)
distanceBeam dw 4096*8 dup(?)
vignette dd NPIX dup(?)
beam dd NPIX dup(?)
reflectIndex dd NPIX dup(?)
.code
ShadeBand proc uses ebx esi edi,firstRow:dword,pastRow:dword
    local limit:dword,dst:dword,tu:dword,tv:dword,depth:dword,shine:dword
    mov eax,offset frame
    .if reflected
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
    shr ebx,4
    shr ecx,4
    add ebx,[esi+F_S]
    add ecx,[esi+F_T]
    and ebx,255
    and ecx,255
    mov edx,[esi+F_M]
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
    movq xmm1,qword ptr [edx]
    movq xmm2,qword ptr [edx+ecx]
    punpcklbw xmm1,xmm7
    punpcklbw xmm2,xmm7
    mov eax,tv
    and eax,127
    movd xmm3,eax
    pshuflw xmm3,xmm3,0
    punpcklqdq xmm3,xmm3
    psubw xmm2,xmm1
    pmullw xmm2,xmm3
    psraw xmm2,7
    paddw xmm1,xmm2
    mov eax,tu
    and eax,127
    movd xmm3,eax
    pshuflw xmm3,xmm3,0
    movhlps xmm2,xmm1
    psubw xmm2,xmm1
    pmullw xmm2,xmm3
    psraw xmm2,7
    paddw xmm1,xmm2
    jmp lit
flatLux:
    movd xmm1,dword ptr [esi+F_COLOR]
    punpcklbw xmm1,xmm7
lit:
    mov eax,depth
    shl eax,4
    .if !reflected
        movd xmm2,beam[edi*4]
        pshuflw xmm2,xmm2,0
        pmullw xmm2,xmmword ptr distanceBeam[eax]
        psrlw xmm2,7
        paddw xmm1,xmm2
        pminsw xmm1,xmmword ptr word255
    .endif
    pmullw xmm0,xmm1
    psrlw xmm0,7
    pmullw xmm0,xmmword ptr distanceGain[eax]
    psrlw xmm0,7
    paddw xmm0,xmmword ptr distanceFog[eax]
    cmp reflected,0
    jne packPixel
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
        shr eax,2
        mov ecx,128
        sub ecx,eax
        jns beamOK
        xor ecx,ecx
    beamOK:
        movd xmm1,ecx
        pshuflw xmm1,xmm1,0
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
            lea eax,[esi-SWIDTH/2]
            lea edx,[ebx-SHEIGHT/2]
            imul eax,eax
            imul edx,edx
            add eax,edx
            cvtsi2ss xmm1,eax
            movaps xmm2,xmm1
            mulss xmm1,vignetteScale
            cvttss2si edx,xmm1
            mov eax,139
            sub eax,edx
            mov vignette[edi*4],eax
            mulss xmm2,beamScale
            movss xmm1,beamEnergy
            subss xmm1,xmm2
            maxss xmm1,zero
            cvttss2si eax,xmm1
            mov beam[edi*4],eax
            inc edi
            inc esi
        .until esi >= SWIDTH
        inc ebx
    .until ebx >= SHEIGHT
    ret
MakeFog endp

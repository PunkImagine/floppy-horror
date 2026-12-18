; Reconstruct surface coordinates once for the closest fragment.
.data
fogColor dd 0b151bh
.data?
align 16
distanceGain dw 4096*8 dup(?)
distanceFog dw 4096*8 dup(?)
.code
ShadeBand proc uses ebx esi edi,firstRow:dword,pastRow:dword
    local limit:dword,dst:dword,tu:dword,tv:dword,depth:dword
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
    cvttss2si ebx,xmm2
    cvttss2si ecx,xmm3
    mov tu,ebx
    mov tv,ecx
    add ebx,[esi+F_S]
    add ecx,[esi+F_T]
    and ebx,255
    and ecx,255
    shl ecx,8
    add ebx,ecx
    mov eax,[esi+F_M]
    imul eax,PAGEBYTES
    movd xmm0,dword ptr pages[eax+ebx*4]
    punpcklbw xmm0,xmm7
    movd xmm1,dword ptr [esi+F_COLOR]
    punpcklbw xmm1,xmm7
    pmullw xmm0,xmm1
    psrlw xmm0,7
    mov eax,depth
    shl eax,4
    pmullw xmm0,xmmword ptr distanceGain[eax]
    psrlw xmm0,7
    paddw xmm0,xmmword ptr distanceFog[eax]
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

MakeFog proc uses esi
    xor esi,esi
    pxor xmm7,xmm7
    .repeat
        mov eax,esi
        shr eax,4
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
        inc esi
    .until esi >= 4096
    ret
MakeFog endp

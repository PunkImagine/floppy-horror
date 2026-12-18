; Light scattering is a screen-space addition, visibility tested against
; the same reciprocal depth buffer that resolved the room.
.data
haloSpread real4 1.65
haloMax real4 205.0
haloNear real4 45.0
haloMin real4 7.0
haloGain real4 0.19
haloDecay real4 13.0
.data?
haloX dd ?
haloY dd ?
haloR dd ?
haloZ real4 ?
haloNorm real4 ?
haloColor dd ?
align 16
film dd (NPIX+8192) dup(?)
.code
MakeFilm proc uses edi
    mov edi,offset film
    mov ecx,NPIX+8192
    mov eax,40452741h
    .repeat
        call Rand32
        mov edx,eax
        and edx,7
        imul edx,010101h
        mov [edi],edx
        add edi,4
        dec ecx
    .until zero?
    ret
MakeFilm endp

FilmGrain proc uses esi edi
    mov eax,tick
    shr eax,1
    imul eax,4177
    and eax,8191
    lea esi,film[eax*4]
    mov edi,offset frame
    mov eax,03030303h
    movd xmm3,eax
    pshufd xmm3,xmm3,0
    mov ecx,NPIX/4
    .repeat
        movdqa xmm0,[edi]
        movdqu xmm1,[esi]
        paddusb xmm0,xmm1
        psubusb xmm0,xmm3
        movdqa [edi],xmm0
        add esi,16
        add edi,16
        dec ecx
    .until zero?
    ret
FilmGrain endp

GlowDisk proc uses ebx edi esi
    local xLeft:dword,xPast:dword,yEnd:dword
    mov eax,haloX
    sub eax,haloR
    xor edx,edx
    cmp eax,edx
    cmovl eax,edx
    mov xLeft,eax
    mov eax,haloX
    add eax,haloR
    mov edx,SWIDTH
    cmp eax,edx
    cmovg eax,edx
    mov xPast,eax
    mov ebx,haloY
    sub ebx,haloR
    xor edx,edx
    cmp ebx,edx
    cmovl ebx,edx
    mov eax,haloY
    add eax,haloR
    mov edx,SHEIGHT
    cmp eax,edx
    cmovg eax,edx
    mov yEnd,eax
    pxor xmm7,xmm7
    movd xmm6,haloColor
    punpcklbw xmm6,xmm7
    .while ebx < yEnd
        mov eax,ebx
        sub eax,haloY
        imul eax,eax
        cvtsi2ss xmm5,eax
        mov esi,xLeft
        imul edi,ebx,SWIDTH
        add edi,esi
        .while esi < xPast
            mov eax,esi
            sub eax,haloX
            imul eax,eax
            cvtsi2ss xmm0,eax
            addss xmm0,xmm5
            mulss xmm0,haloNorm
            movss xmm1,one
            subss xmm1,xmm0
            comiss xmm1,zero
            jbe dimGlow
            mulss xmm1,xmm1
            mulss xmm0,haloDecay
            addss xmm0,one
            divss xmm1,xmm0
            mulss xmm1,uv16
            mulss xmm1,uv16
            cvtss2si eax,xmm1
            movd xmm0,eax
            pshuflw xmm0,xmm0,0
            pmullw xmm0,xmm6
            psrlw xmm0,8
            packuswb xmm0,xmm7
            movd xmm1,frame[edi*4]
            paddusb xmm0,xmm1
            movd frame[edi*4],xmm0
        dimGlow:
            inc edi
            inc esi
        .endw
        inc ebx
    .endw
    ret
GlowDisk endp

LightGlows proc uses esi ebx
    mov esi,offset lamps
    mov ebx,numLights
    .while ebx
        cmp dword ptr [esi+L_GLOW],0
        je noGlow
        movaps xmm0,[esi+L_POS]
        subps xmm0,eye
        call ToView
        movaps xmm1,xmm0
        shufps xmm1,xmm1,0aah
        comiss xmm1,haloNear
        jb noGlow
        comiss xmm1,farCut
        ja noGlow
        movss haloZ,xmm1
        movss xmm2,focal
        divss xmm2,xmm1
        splat xmm2
        mulps xmm0,xmm2
        cvtss2si eax,xmm0
        shufps xmm0,xmm0,55h
        cvtss2si edx,xmm0
        add eax,SWIDTH/2
        add edx,SHEIGHT/2
        cmp eax,SWIDTH
        jae noGlow
        cmp edx,SHEIGHT
        jae noGlow
        mov haloX,eax
        mov haloY,edx
        imul edx,SWIDTH
        add edx,eax
        subss xmm1,haloNear
        mulss xmm1,zBuffer[edx*4]
        comiss xmm1,one
        ja noGlow
        cvtsi2ss xmm0,dword ptr [esi+L_GLOW]
        mulss xmm0,xmm2
        mulss xmm0,haloSpread
        minss xmm0,haloMax
        maxss xmm0,haloMin
        cvtss2si eax,xmm0
        mov haloR,eax
        mulss xmm0,xmm0
        movss xmm1,one
        divss xmm1,xmm0
        movss haloNorm,xmm1
        movss xmm1,haloGain
        splat xmm1
        mulps xmm1,[esi+L_TINT]
        cvtps2dq xmm1,xmm1
        packssdw xmm1,xmm1
        packuswb xmm1,xmm1
        movd haloColor,xmm1
        call GlowDisk
    noGlow:
        add esi,L_SIZE
        dec ebx
    .endw
    ret
LightGlows endp

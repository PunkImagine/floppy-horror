; A pressure track is mono at 24 kHz. Decode four-bit adaptive differences
; and interpolate to the game's stereo bus before applying room reflections.
.data
stepGains db 52,56,60,65,75,87,104,144
trackLevel real4 0.41
.data?
tapePos dd ?
tapeEnd dd ?
tapeStep dd ?
tapeSample sdword ?
ifndef GAME_ONLY
trackHash dd ?
trackIndex dd ?
trackHeard dd ?
endif
align 16
tapeGain real4 4 dup(?)
.code
PlayTrack proc uses esi,idx:dword,pan:sdword
    mov esi,offset trackSource
    mov ecx,idx
    .repeat
ifdef HALF_RATE
        ; Only the comparison build has short (12 kHz) records.
        movzx eax,word ptr [esi]
        add esi,2
else
        mov eax,[esi]
        add esi,4
endif
        .break .if !ecx
        add esi,eax
        dec ecx
    .until 0
    mov tapePos,esi
    add eax,esi
    cmp eax,offset trackLimit
    ja Fatal
    mov tapeEnd,eax
    mov tapeStep,64
    mov tapeSample,0
ifndef GAME_ONLY
    mov eax,idx
    bts tapeMask,eax
    mov trackHash,0
    mov trackIndex,eax
endif
    cvtsi2ss xmm1,pan
    mulss xmm1,ampPan
    movss xmm0,one
    movaps xmm2,xmm0
    subss xmm0,xmm1
    addss xmm2,xmm1
    unpcklps xmm0,xmm2
    movlhps xmm0,xmm0
    movss xmm1,trackLevel
    splat xmm1
    mulps xmm0,xmm1
    movaps tapeGain,xmm0
    ret
PlayTrack endp

ReadTrack proc uses ebx esi edi
    local second:dword
    mov esi,tapePos
    cmp esi,tapeEnd
    jae finished
    mov edi,offset mixBus
    mov ebx,tapeSample
    mov ecx,tapeStep
    movaps xmm5,tapeGain
    cvtsi2ss xmm4,ebx
    .repeat
        movzx eax,byte ptr [esi]
        inc esi
        mov edx,eax
        shr edx,4
        mov second,edx
        and eax,15
    nextSample:
        mov edx,eax
        and edx,7
        push edx
        lea edx,[edx*2+1]
        imul edx,ecx
        shr edx,3
        test eax,8
        jz addSample
        neg edx
    addSample:
        add ebx,edx
        mov eax,-32768
        cmp ebx,eax
        cmovl ebx,eax
        mov eax,32767
        cmp ebx,eax
        cmovg ebx,eax
        pop edx
ifndef GAME_ONLY
        rol trackHash,5
        xor trackHash,ebx
endif
        movzx eax,stepGains[edx]
        imul ecx,eax
        add ecx,32
        shr ecx,6
        mov eax,8
        cmp ecx,eax
        cmovb ecx,eax
        mov eax,24576
        cmp ecx,eax
        cmova ecx,eax
        cvtsi2ss xmm0,ebx
ifdef HALF_RATE
        ; Insert three interpolated frames instead of one before the sample.
        movaps xmm2,xmm4
        addss xmm4,xmm0
        mulss xmm4,half
        addss xmm2,xmm4
        mulss xmm2,half
        unpcklps xmm2,xmm4
        punpckldq xmm2,xmm2
        mulps xmm2,xmm5
        addps xmm2,[edi]
        movaps [edi],xmm2
        add edi,16
endif
        addss xmm4,xmm0
        mulss xmm4,half
        unpcklps xmm4,xmm0
        punpckldq xmm4,xmm4
        mulps xmm4,xmm5
        addps xmm4,[edi]
        movaps [edi],xmm4
        movaps xmm4,xmm0
        add edi,16
        mov eax,second
        mov second,-1
        cmp eax,-1
        jne nextSample
    .until edi >= offset mixBus+8*AUDIOFRAMES || esi >= tapeEnd
    mov tapeSample,ebx
    mov tapeStep,ecx
    mov tapePos,esi
ifndef GAME_ONLY
    .if esi == tapeEnd
        mov eax,trackIndex
        bts trackHeard,eax
    .endif
endif
finished:
    ret
ReadTrack endp

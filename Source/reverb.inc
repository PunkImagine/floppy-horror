; Four mutually prime delays with orthogonal feedback. Each reflection loses
; treble. The hall has a longer tail than the narrow service corridors.
.data
align 16
sign23 dd 0,0,80000000h,80000000h
sign13 dd 0,80000000h,0,80000000h
sign3 dd 0,0,0,80000000h
damping real4 4 dup(0.43)
inject real4 4 dup(0.49)
wetGain real4 4 dup(0.51)
compress real4 4 dup(0.000022)
headroom real4 4 dup(1.33)
hallDecay real4 0.429
smallDecay real4 0.352
.data?
align 16
tailBus real4 8192*4 dup(?)
tailFilter real4 4 dup(?)
tailHead dd ?
.code

Diffuse proc uses esi edi ebx
    mov esi,offset mixBus
    mov edi,offset mixBuffer
    mov ebx,tailHead
    movaps xmm7,xmmword ptr tailFilter
    movss xmm6,smallDecay
    movss xmm0,player
    andps xmm0,abs4
    loadi xmm1,940
    comiss xmm0,xmm1
    ja narrowTail
    loadi xmm1,824
    comiss xmm1,player[4]
    ja narrowTail
    movss xmm6,hallDecay
narrowTail:
    splat xmm6
    mov ecx,AUDIOFRAMES
    align 16
scatter:
    lea eax,[ebx-1423]
    lea edx,[ebx-2251]
    and eax,8191
    and edx,8191
    shl eax,4
    shl edx,4
    movss xmm0,tailBus[eax]
    movss xmm1,tailBus[edx+4]
    unpcklps xmm0,xmm1
    lea eax,[ebx-3181]
    lea edx,[ebx-4159]
    and eax,8191
    and edx,8191
    shl eax,4
    shl edx,4
    movss xmm2,tailBus[eax+8]
    movss xmm3,tailBus[edx+12]
    unpcklps xmm2,xmm3
    movlhps xmm0,xmm2
    movq xmm5,qword ptr [esi]
    pshufd xmm4,xmm0,1bh
    addps xmm4,xmm0
    mulps xmm4,wetGain
    addps xmm4,xmm5
    pshufd xmm1,xmm0,4eh
    xorps xmm0,sign23
    addps xmm0,xmm1
    pshufd xmm1,xmm0,0b1h
    xorps xmm0,sign13
    addps xmm0,xmm1
    mulps xmm0,xmm6
    pshufd xmm5,xmm5,14h
    xorps xmm5,sign3
    mulps xmm5,inject
    addps xmm0,xmm5
    subps xmm0,xmm7
    mulps xmm0,damping
    addps xmm7,xmm0
    mov eax,ebx
    shl eax,4
    movaps tailBus[eax],xmm7
    inc ebx
    and ebx,8191
    ; A gradual knee on impacts rather than wrapping at the signed PCM limits.
    movaps xmm1,xmm4
    andps xmm1,abs4
    mulps xmm1,compress
    addps xmm1,ones4
    mulps xmm4,headroom
    divps xmm4,xmm1
    cvtps2dq xmm4,xmm4
    packssdw xmm4,xmm4
    movd dword ptr [edi],xmm4
    add esi,8
    add edi,4
    dec ecx
    jnz scatter
    movaps tailFilter,xmm7
    mov tailHead,ebx
    ret
Diffuse endp

; Software synthesizer. Oscillator phases wrap in 32 bits. Noise voices use
; two one-pole filters for breath, spray and the scraping of metal.
NUMVOICES equ 96
SUSTAINED equ 24
V_PAIR equ 0
V_TARGET equ 16
V_ATTACK equ 32
V_DECAY equ 36
V_PHASE equ 40
V_STEP equ 44
V_SLIDE equ 48
V_KIND equ 52
V_TTL equ 56
V_KEY equ 60
V_LOW equ 64
V_HP equ 68
V_CUT equ 72
V_BASS equ 76
V_SIZE equ 80
SINE equ 0
HISS equ 1
SCRAPE equ 2
PULSE equ 3

.data
phaseUnit real4 89478.48533333
sineUnit real4 0.000383495197
ampPan real4 0.01
invWhite real4 4.65661287308e-10
seven real4 7.0
slewFactor real4 0.00015
permille real4 0.001
inv10 real4 0.1
floorAmp real4 0.000001
noiseKey dd 05a94663fh
.data?
align 16
sineTable real4 16384 dup(?)
sawTable real4 16384 dup(?)
voices db NUMVOICES*V_SIZE dup(?)
mixBus real4 AUDIOFRAMES*2 dup(?)
mixOverflow dd ?
.code

PrepareWaves proc uses ebx
    local pos:dword
    xor ebx,ebx
    .repeat
        mov pos,ebx
        fild pos
        fmul sineUnit
        fsin
        fstp sineTable[ebx*4]
        mov eax,ebx
        sub eax,8192
        cvtsi2ss xmm1,eax
        loadi xmm0,8192
        divss xmm1,xmm0
        movss sawTable[ebx*4],xmm1
        inc ebx
    .until ebx >= 16384
    ret
PrepareWaves endp

; amplitude and pan in xmm0 and xmm1, destination in edi.
SetPair proc
    mulss xmm1,ampPan
    mulss xmm1,xmm0
    movaps xmm2,xmm0
    subss xmm2,xmm1
    addss xmm0,xmm1
    unpcklps xmm2,xmm0
    movq qword ptr [edi+V_TARGET],xmm2
    ret
SetPair endp

; Steady oscillators remain phase continuous. Rates in tenths of a Hz.
Drone proc uses edi,idx:dword,frequency10:sdword,level:sdword,pan:sdword,kind:dword,cutoff:dword
    imul edi,idx,V_SIZE
    add edi,offset voices
    cvtsi2ss xmm0,level
    cvtsi2ss xmm1,pan
    call SetPair
    cvtsi2ss xmm0,frequency10
    mulss xmm0,inv10
    mulss xmm0,phaseUnit
    cvtss2si eax,xmm0
    mov [edi+V_STEP],eax
    mov eax,kind
    mov [edi+V_KIND],eax
    mov eax,slewFactor
    mov [edi+V_ATTACK],eax
    mov eax,one
    mov [edi+V_DECAY],eax
    mov dword ptr [edi+V_TTL],-1
    cvtsi2ss xmm0,cutoff
    mulss xmm0,permille
    movss real4 ptr [edi+V_CUT],xmm0
    mulss xmm0,inv10
    movss real4 ptr [edi+V_BASS],xmm0
    .if !dword ptr [edi+V_KEY]
        mov eax,noiseKey
        call Rand32
        mov noiseKey,eax
        mov [edi+V_KEY],eax
    .endif
    ret
Drone endp

; Frequency trajectory in Hz. Duration in ms is the time to -60 dB.
Strike proc uses edi ebx,hz:sdword,hzEnd:sdword,level:sdword,pan:sdword,duration:dword,rise:dword,kind:dword,cutoff:dword
    mov edi,offset voices+SUSTAINED*V_SIZE
    .while dword ptr [edi+V_TTL]
        add edi,V_SIZE
        cmp edi,offset voices+NUMVOICES*V_SIZE
        jb available
        inc mixOverflow
        ret
    available:
    .endw
    pxor xmm0,xmm0
    movaps [edi+V_PAIR],xmm0
    movq qword ptr [edi+V_LOW],xmm0
    cvtsi2ss xmm0,level
    cvtsi2ss xmm1,pan
    call SetPair
    imul ebx,duration,48
    mov [edi+V_TTL],ebx
    cvtsi2ss xmm2,ebx
    cvtsi2ss xmm0,hz
    mulss xmm0,phaseUnit
    cvtss2si eax,xmm0
    mov [edi+V_STEP],eax
    cvtsi2ss xmm1,hzEnd
    mulss xmm1,phaseUnit
    subss xmm1,xmm0
    divss xmm1,xmm2
    cvtss2si eax,xmm1
    mov [edi+V_SLIDE],eax
    movss xmm0,seven
    divss xmm0,xmm2
    movss xmm1,one
    subss xmm1,xmm0
    movss real4 ptr [edi+V_DECAY],xmm1
    imul eax,rise,48
    inc eax
    cvtsi2ss xmm0,eax
    movss xmm1,one
    divss xmm1,xmm0
    movss real4 ptr [edi+V_ATTACK],xmm1
    mov eax,kind
    mov [edi+V_KIND],eax
    cvtsi2ss xmm0,cutoff
    mulss xmm0,permille
    movss real4 ptr [edi+V_CUT],xmm0
    mulss xmm0,inv10
    movss real4 ptr [edi+V_BASS],xmm0
    mov dword ptr [edi+V_PHASE],0
    mov eax,noiseKey
    call Rand32
    mov noiseKey,eax
    mov [edi+V_KEY],eax
    ret
Strike endp

RenderVoices proc uses ebx esi edi
    local past:dword,kind:dword
    mov edi,offset mixBus
    xor eax,eax
    mov ecx,AUDIOFRAMES*2
    rep stosd
    mov esi,offset voices
    .repeat
        mov ecx,[esi+V_TTL]
        test ecx,ecx
        jz skipVoice
        cmp ecx,AUDIOFRAMES
        jbe smallTail
        mov ecx,AUDIOFRAMES
    smallTail:
        .if dword ptr [esi+V_TTL] != -1
            sub [esi+V_TTL],ecx
        .endif
        lea eax,mixBus[ecx*8]
        mov past,eax
        mov edi,offset mixBus
        mov eax,[esi+V_KIND]
        mov kind,eax
        mov ebx,[esi+V_PHASE]
        mov ecx,[esi+V_STEP]
        movq xmm0,qword ptr [esi+V_PAIR]
        movq xmm1,qword ptr [esi+V_TARGET]
        movss xmm2,real4 ptr [esi+V_ATTACK]
        movss xmm3,real4 ptr [esi+V_DECAY]
        splat xmm2
        splat xmm3
        movss xmm6,real4 ptr [esi+V_LOW]
        movss xmm7,real4 ptr [esi+V_HP]
        align 16
    voiceSample:
        movaps xmm4,xmm1
        subps xmm4,xmm0
        mulps xmm4,xmm2
        addps xmm0,xmm4
        mulps xmm1,xmm3
        mov edx,ebx
        shr edx,18
        .if !kind
            movss xmm4,sineTable[edx*4]
        .elseif kind == PULSE
            movss xmm4,sawTable[edx*4]
        .else
            mov eax,[esi+V_KEY]
            imul eax,eax,1664525
            add eax,1013904223
            mov [esi+V_KEY],eax
            cvtsi2ss xmm4,eax
            mulss xmm4,invWhite
            subss xmm4,xmm6
            mulss xmm4,real4 ptr [esi+V_CUT]
            addss xmm6,xmm4
            movaps xmm4,xmm6
            subss xmm4,xmm7
            movaps xmm5,xmm4
            mulss xmm5,real4 ptr [esi+V_BASS]
            addss xmm7,xmm5
            .if kind == SCRAPE
                mulss xmm4,sineTable[edx*4]
            .endif
        .endif
        add ebx,ecx
        add ecx,[esi+V_SLIDE]
        splat xmm4
        mulps xmm4,xmm0
        movq xmm5,qword ptr [edi]
        addps xmm4,xmm5
        movq qword ptr [edi],xmm4
        add edi,8
        cmp edi,past
        jb voiceSample
        movss real4 ptr [esi+V_LOW],xmm6
        movss real4 ptr [esi+V_HP],xmm7
        movq qword ptr [esi+V_PAIR],xmm0
        movq qword ptr [esi+V_TARGET],xmm1
        mov [esi+V_PHASE],ebx
        mov [esi+V_STEP],ecx
    skipVoice:
        add esi,V_SIZE
    .until esi >= offset voices+NUMVOICES*V_SIZE
    ret
RenderVoices endp

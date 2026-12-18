; One simulation quantum of stereo at 48 kHz.
AUDIOFRAMES equ 800
CHUNK equ AUDIOFRAMES*4
.data
toneStep real4 0.006414085
toneStep2 real4 0.009675
toneAmp real4 1550.0
tonePhase real4 0.0
tonePhase2 real4 0.0
.data?
mixBuffer dd AUDIOFRAMES dup(?)
.code
MixSound proc uses edi
    mov edi,offset mixBuffer
    mov ecx,AUDIOFRAMES
    .repeat
        fld tonePhase
        fadd toneStep
        fst tonePhase
        fsin
        fld tonePhase2
        fadd toneStep2
        fst tonePhase2
        fsin
        fmul half
        faddp st(1),st
        fmul toneAmp
        fistp word ptr [edi]
        mov ax,[edi]
        mov [edi+2],ax
        add edi,4
        dec ecx
    .until zero?
    ret
MixSound endp

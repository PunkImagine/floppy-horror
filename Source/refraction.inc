; Moving irradiance on the four independent sides of the surge tank.
; Each super-sampled source is a cycle of twelve phase maps. All mixing
; and projection onto the receiver geometry is done by the CPU.
.data?
align 16
fluxFrames dd FIELD_COUNT*FIELD_FRAMES*FIELD_PIXELS dup(?)
; Wrap the right and bottom edges once per frame for branchless bilinear
; sampling. Four guard texels make each row a multiple of 16 bytes.
FLUX_ROW equ 132
FLUX_PAGE equ FLUX_ROW*129
currentLight dd FIELD_COUNT*FLUX_PAGE dup(?)
.code

LoadIrradiance proc uses ebx esi edi
    mov esi,offset fieldSource
    mov edi,offset fluxFrames
    mov ebx,FIELD_COUNT
    .repeat
        invoke ReadPrint,esi,edi,128,FIELD_FRAMES*FIELD_PIXELS
        mov esi,eax
        add edi,FIELD_FRAMES*FIELD_PIXELS*4
        dec ebx
    .until zero?
    cmp esi,offset fieldLimit
    jne Fatal
    ret
LoadIrradiance endp

WaterLight proc uses ebx esi edi
    mov eax,tick
    xor edx,edx
    mov ecx,8*FIELD_FRAMES
    div ecx
    mov eax,edx
    and eax,7
    movd xmm6,eax
    pshuflw xmm6,xmm6,0
    punpcklqdq xmm6,xmm6
    shr edx,3
    imul esi,edx,FIELD_PIXELS*4
    add esi,offset fluxFrames
    mov ebx,FIELD_PIXELS*4
    .if edx == FIELD_FRAMES-1
        mov ebx,-(FIELD_FRAMES-1)*FIELD_PIXELS*4
    .endif
    xorps xmm7,xmm7
    mov edi,offset currentLight
    .repeat
        mov edx,128
        .repeat
            mov ecx,128/4
            .repeat
                movdqa xmm0,xmmword ptr [esi]
                movdqa xmm1,xmmword ptr [esi+ebx]
                movdqa xmm2,xmm0
                movdqa xmm3,xmm1
                punpcklbw xmm0,xmm7
                punpcklbw xmm1,xmm7
                punpckhbw xmm2,xmm7
                punpckhbw xmm3,xmm7
                psubw xmm1,xmm0
                psubw xmm3,xmm2
                pmullw xmm1,xmm6
                pmullw xmm3,xmm6
                psraw xmm1,3
                psraw xmm3,3
                paddw xmm0,xmm1
                paddw xmm2,xmm3
                packuswb xmm0,xmm2
                movdqa [edi],xmm0
                add esi,16
                add edi,16
                dec ecx
            .until zero?
            movdqa xmm0,xmmword ptr [edi-512]
            movdqa xmmword ptr [edi],xmm0
            add edi,16
            dec edx
        .until zero?
        push esi
        lea esi,[edi-FLUX_ROW*128*4]
        mov ecx,FLUX_ROW
        rep movsd
        pop esi
        add esi,(FIELD_FRAMES-1)*FIELD_PIXELS*4
    .until edi >= offset currentLight+FIELD_COUNT*FLUX_PAGE*4
    ret
WaterLight endp

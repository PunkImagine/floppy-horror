; A print or relief contains a counted BGR palette, a counted binary tree
; and a prefix stream of modulo-32 differences from a median predictor.
.data?
align 16
sheetPixels dd PLATE_SIZE*PRINT_COUNT dup(?)
printIndex db FIELD_FRAMES*FIELD_PIXELS dup(?)
.code

ReadPrint proc uses esi edi ebx,pSource:dword,pDest:dword,rowWidth:dword,pixelCount:dword
    local tree:dword
    mov esi,pSource
    movzx eax,byte ptr [esi]
    inc esi
    mov pSource,esi
    lea eax,[eax+eax*2]
    add esi,eax
    movzx eax,byte ptr [esi]
    inc esi
    mov tree,esi
    add esi,eax
    xor ebx,ebx
    xor edx,edx
    xor edi,edi
nextSymbol:
    xor eax,eax
nextBit:
    test edx,edx
    jnz haveBits
    movzx edx,byte ptr [esi]
    inc esi
    or edx,100h
haveBits:
    mov ecx,tree
    shr edx,1
    adc eax,ecx
    movzx eax,byte ptr [eax]
    cmp edx,1
    jne stillBits
    xor edx,edx
stillBits:
    test eax,80h
    jz nextBit
    .if edi > rowWidth
        ; Clamp left + above - upper left to the interval between
        ; the two known neighbours. EBX holds the preceding colour.
        push edx
        mov ecx,edi
        sub ecx,rowWidth
        movzx edx,printIndex[ecx-1]
        movzx ecx,printIndex[ecx]
        .if ebx > ecx
            xchg ebx,ecx
        .endif
        cmp edx,ebx
        cmovb edx,ebx
        cmp edx,ecx
        cmova edx,ecx
        add ebx,ecx
        sub ebx,edx
        pop edx
    .endif
    add ebx,eax
    and ebx,31
    mov printIndex[edi],bl
    mov ecx,pSource
    lea eax,[ebx+ebx*2]
    mov eax,[ecx+eax]
    and eax,0ffffffh
    mov ecx,pDest
    mov [ecx+edi*4],eax
    inc edi
    cmp edi,pixelCount
    jb nextSymbol
    mov eax,esi
    ret
ReadPrint endp

MakePrints proc uses ebx esi edi
    local src:dword
    mov src,offset printSource
    xor ebx,ebx
    .repeat
        imul esi,ebx,PLATE_SIZE*4
        add esi,offset sheetPixels
        invoke ReadPrint,src,esi,PLATE_W,PLATE_SIZE
        mov src,eax
        imul edi,ebx,PAGEBYTES
        add edi,offset pages+T_PRINT*PAGEBYTES+255*1024
        mov edx,PLATE_H/2
        pxor xmm7,xmm7
        .repeat
            mov ecx,PLATE_W/2
            .repeat
                movq xmm0,qword ptr [esi]
                movq xmm1,qword ptr [esi+PLATE_W*4]
                punpcklbw xmm0,xmm7
                punpcklbw xmm1,xmm7
                paddw xmm0,xmm1
                movhlps xmm2,xmm0
                paddw xmm0,xmm2
                psrlw xmm0,2
                packuswb xmm0,xmm7
                movd dword ptr [edi],xmm0
                add edi,4
                add esi,8
                dec ecx
            .until zero?
            add esi,PLATE_W*4
            sub edi,1024+PLATE_W*2
            dec edx
        .until zero?
        inc ebx
    .until ebx >= PRINT_COUNT
    cmp src,offset printLimit
    jne Fatal
    mov esi,offset skinSource
    mov edi,offset pages+PAGEBYTES*T_SKIN
    mov ebx,SKIN_COUNT
    .repeat
        invoke ReadPrint,esi,edi,256,65536
        mov esi,eax
        add edi,PAGEBYTES
        dec ebx
    .until zero?
    cmp esi,offset skinLimit
    jne Fatal
    ret
MakePrints endp

; Draw an aligned plate or a single shifted strip. The only copy of the
; source image is the same plate that supplies the in-world light box.
PlateSection proc uses esi edi ebx,src:dword,xStart:dword,span:dword,shiftY:dword
    mov edi,offset frame+(14*SWIDTH+96)*4
    mov eax,xStart
    lea edi,[edi+eax*8]
    shl eax,2
    add src,eax
    xor ebx,ebx
    .repeat
        mov eax,ebx
        sub eax,shiftY
        and eax,255
        imul eax,PLATE_W*4
        add eax,src
        mov esi,eax
        mov ecx,span
        shr ecx,1
        .repeat
            movq xmm0,qword ptr [esi]
            punpckldq xmm0,xmm0
            movdqu [edi],xmm0
            movdqu [edi+SWIDTH*4],xmm0
            add esi,8
            add edi,16
            dec ecx
        .until zero?
        mov eax,SWIDTH
        sub eax,span
        lea edi,[edi+eax*8]
        inc ebx
    .until ebx >= PLATE_H
    ret
PlateSection endp

ViewPrint proc idx:dword
    imul eax,idx,PLATE_SIZE*4
    add eax,offset sheetPixels
    invoke PlateSection,eax,0,PLATE_W,0
    ret
ViewPrint endp

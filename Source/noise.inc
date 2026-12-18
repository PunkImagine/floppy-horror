; Tiling value noise. Each octave interpolates the corners of a power-of-two
; cell. The horizontal and vertical periods need not be equal (rust, grain).
.data?
noiseSeed dd ?
whiteNoise db 65536 dup(?)
clouds db 65536 dup(?)
crust db 65536 dup(?)
streaks db 65536 dup(?)
grain db 65536 dup(?)
water db 65536 dup(?)
pits db 65536 dup(?)
.code
LayerNoise proc uses esi edi ebx,pOut:dword,bitsX:dword,bitsY:dword,amount:dword
    local xMask:dword,yMask:dword,invX:dword,invY:dword
    local fracY:dword,prevRow:dword,nextRow:dword,shiftXY:dword,key:dword
    mov eax,noiseSeed
    call Rand32
    mov noiseSeed,eax
    and eax,65535
    mov key,eax
    mov ecx,bitsX
    add ecx,bitsY
    add ecx,amount
    mov shiftXY,ecx
    mov ecx,bitsX
    mov eax,1
    shl eax,cl
    mov invX,eax
    dec eax
    mov xMask,eax
    mov ecx,bitsY
    mov eax,1
    shl eax,cl
    mov invY,eax
    dec eax
    mov yMask,eax
    mov edi,pOut
    xor esi,esi
    .repeat
        mov eax,esi
        shr eax,8
        mov ebx,eax
        and eax,yMask
        mov fracY,eax
        sub ebx,eax
        shl ebx,8
        mov prevRow,ebx
        mov eax,invY
        shl eax,8
        add ebx,eax
        and ebx,65535
        mov nextRow,ebx
        .repeat
            mov ebx,esi
            and ebx,255
            mov ecx,ebx
            and ecx,xMask
            sub ebx,ecx
            push ecx
            mov edx,ebx
            add edx,invX
            and edx,255
            add ebx,prevRow
            add edx,prevRow
            xor ebx,key
            xor edx,key
            movzx eax,whiteNoise[ebx]
            movzx edx,whiteNoise[edx]
            sub edx,eax
            imul edx,ecx
            imul eax,invX
            add edx,eax
            push edx
            xor ebx,key
            sub ebx,prevRow
            mov edx,ebx
            add edx,invX
            and edx,255
            add ebx,nextRow
            add edx,nextRow
            xor ebx,key
            xor edx,key
            movzx eax,whiteNoise[ebx]
            movzx edx,whiteNoise[edx]
            pop ebx
            pop ecx
            sub edx,eax
            imul edx,ecx
            imul eax,invX
            add edx,eax
            sub edx,ebx
            imul edx,fracY
            imul ebx,invY
            add edx,ebx
            mov ecx,shiftXY
            shr edx,cl
            add byte ptr [edi+esi],dl
            inc esi
            test esi,255
        .until zero?
    .until esi >= 65536
    ret
LayerNoise endp

NoiseFields proc uses edi
    mov edi,offset whiteNoise
    mov eax,02def0327h
    mov ecx,65536
    .repeat
        call Rand32
        stosb
        dec ecx
    .until zero?
    mov noiseSeed,eax
    invoke LayerNoise,offset clouds,6,6,1
    invoke LayerNoise,offset clouds,5,5,2
    invoke LayerNoise,offset clouds,3,3,3
    invoke LayerNoise,offset clouds,2,2,4
    invoke LayerNoise,offset clouds,0,0,4
    invoke LayerNoise,offset crust,4,4,1
    invoke LayerNoise,offset crust,2,2,2
    invoke LayerNoise,offset crust,1,1,3
    invoke LayerNoise,offset crust,0,0,3
    invoke LayerNoise,offset streaks,3,6,1
    invoke LayerNoise,offset streaks,1,5,2
    invoke LayerNoise,offset streaks,0,4,3
    invoke LayerNoise,offset streaks,2,3,3
    invoke LayerNoise,offset grain,6,1,1
    invoke LayerNoise,offset grain,5,0,2
    invoke LayerNoise,offset grain,4,3,2
    invoke LayerNoise,offset water,5,3,1
    invoke LayerNoise,offset water,3,1,2
    invoke LayerNoise,offset water,2,2,2
    invoke LayerNoise,offset pits,5,6,1
    invoke LayerNoise,offset pits,4,3,2
    invoke LayerNoise,offset pits,1,0,2
    ret
NoiseFields endp

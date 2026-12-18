; Title lettering has its own nine-row cut, wider strokes and eroded ink.
.data
cream equ 0faeecfh
vermilion equ 0f15338h
accent equ 0f4bd57h
muted equ 9eb4afh
darkInk equ 0a1719h
blueInk equ 19363bh
ice equ 81dcd5h
logoF db 127,127,96,96,126,126,96,96,96
logoL db 96,96,96,96,96,96,96,127,127
logoO db 62,127,99,99,99,99,99,127,62
logoP db 126,127,99,99,127,126,96,96,96
logoY db 99,99,99,99,62,28,28,28,28
logoH db 99,99,99,99,127,127,99,99,99
logoR db 126,127,99,99,126,124,110,103,99
lineTop dd offset logoF,offset logoL,offset logoO,offset logoP,offset logoP,offset logoY
lineBase dd offset logoH,offset logoO,offset logoR,offset logoR,offset logoO,offset logoR
.data?
inkSeed dd ?
.code

; All screen space paint is done here, never by Windows text APIs.
LogoLine proc uses esi ebx edi,letters:dword,rowY:dword,color:dword
    local xPos:dword,yPos:dword,cellX:dword,rowCode:dword,count:dword
    mov xPos,60
    mov count,6
    .repeat
        mov eax,letters
        mov esi,[eax]
        add letters,4
        mov eax,rowY
        mov yPos,eax
        mov edi,9
        .repeat
            movzx ebx,byte ptr [esi]
            inc esi
            shl ebx,25
            mov eax,xPos
            mov cellX,eax
            .while ebx
                shl ebx,1
                jnc logoGap
                invoke RectFill,cellX,yPos,10,10,color
            logoGap:
                add cellX,10
            .endw
            add yPos,10
            dec edi
        .until zero?
        add xPos,78
        dec count
    .until zero?
    ret
LogoLine endp

Distress proc uses edi ebx esi
    mov edi,offset frame+(SWIDTH*109+60)*4
    xor ebx,ebx
    mov eax,7adcf17h
    .repeat
        mov ecx,460
        .repeat
            call Rand32
            mov edx,eax
            shr edx,16
            .if edx < 3021
                movd xmm0,dword ptr [edi]
                pxor xmm1,xmm1
                punpcklbw xmm0,xmm1
                psrlw xmm0,1
                packuswb xmm0,xmm1
                movd dword ptr [edi],xmm0
            .endif
            add edi,4
            dec ecx
        .until zero?
        add edi,(SWIDTH-460)*4
        inc ebx
    .until ebx >= 190
    mov esi,98
    .repeat
        call Rand32
        push eax
        mov ecx,eax
        and eax,127
        add eax,154
        shr ecx,8
        and ecx,511
        mov edx,ecx
        and edx,15
        inc edx
        add ecx,32
        invoke RectFill,ecx,eax,edx,1,darkInk
        pop eax
        dec esi
    .until zero?
    ret
Distress endp

; Left-to-right wash keeps high-contrast architecture behind the letters.
TitleWash proc uses edi ebx
    mov edi,offset frame
    mov ebx,SHEIGHT
    pxor xmm7,xmm7
    .repeat
        xor ecx,ecx
        .repeat
            mov eax,ecx
            imul eax,eax
            shr eax,12
            add eax,27
            movd xmm1,eax
            pshuflw xmm1,xmm1,0
            punpcklqdq xmm1,xmm1
            movdqa xmm0,[edi]
            movdqa xmm2,xmm0
            punpcklbw xmm0,xmm7
            punpckhbw xmm2,xmm7
            pmullw xmm0,xmm1
            pmullw xmm2,xmm1
            psrlw xmm0,7
            psrlw xmm2,7
            packuswb xmm0,xmm2
            movdqa [edi],xmm0
            add edi,16
            add ecx,4
        .until ecx >= 644
        add edi,(SWIDTH-644)*4
        dec ebx
    .until zero?
    ret
TitleWash endp

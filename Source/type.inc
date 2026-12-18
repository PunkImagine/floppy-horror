; Draw our 5 by 7 capitals directly to a material page or the framebuffer.
.data
glyphs label byte
db 0,0,0,0,0,0,0          ; space
db 4,4,4,4,4,0,4          ; !
db 10,10,10,0,0,0,0
db 10,31,10,10,31,10,0
db 4,15,20,14,5,30,4
db 25,25,2,4,8,19,19
db 12,18,20,8,21,18,13
db 4,4,8,0,0,0,0
db 2,4,8,8,8,4,2
db 8,4,2,2,2,4,8
db 0,21,14,31,14,21,0
db 0,4,4,31,4,4,0
db 0,0,0,0,0,4,8
db 0,0,0,31,0,0,0
db 0,0,0,0,0,0,4
db 1,1,2,4,8,16,16
db 14,17,19,21,25,17,14   ; 0
db 4,12,4,4,4,4,14
db 14,17,1,2,4,8,31
db 30,1,1,14,1,1,30
db 2,6,10,18,31,2,2
db 31,16,16,30,1,1,30
db 14,16,16,30,17,17,14
db 31,1,2,4,8,8,8
db 14,17,17,14,17,17,14
db 14,17,17,15,1,1,14
db 0,4,4,0,4,4,0
db 0,4,4,0,4,4,8
db 0,4,8,31,8,4,0
db 0,0,31,0,31,0,0
db 0,4,2,31,2,4,0
db 14,17,1,2,4,0,4
db 14,17,23,21,23,16,15
db 14,17,17,31,17,17,17   ; A
db 30,17,17,30,17,17,30
db 15,16,16,16,16,16,15
db 30,17,17,17,17,17,30
db 31,16,16,30,16,16,31
db 31,16,16,30,16,16,16
db 15,16,16,23,17,17,15
db 17,17,17,31,17,17,17
db 14,4,4,4,4,4,14
db 7,2,2,2,2,18,12
db 17,18,20,24,20,18,17
db 16,16,16,16,16,16,31
db 17,27,21,21,17,17,17
db 17,17,25,21,19,17,17
db 14,17,17,17,17,17,14
db 30,17,17,30,16,16,16
db 14,17,17,17,21,18,13
db 30,17,17,30,20,18,17
db 15,16,16,14,1,1,30
db 31,4,4,4,4,4,4
db 17,17,17,17,17,17,14
db 17,17,17,17,17,10,4
db 17,17,17,21,21,21,10
db 17,17,10,4,10,17,17
db 17,17,10,4,4,4,4
db 31,1,2,4,8,16,31
db 10,0,14,17,31,17,17   ; A with diaeresis
db 10,0,14,17,17,17,14   ; O with diaeresis
db 10,0,17,17,17,17,14   ; U with diaeresis
db 4,14,21,4,4,4,4
db 0,0,0,0,0,0,31
.data?
paper dd ?
rowBytes dd ?
.code
ScreenPaper proc
    mov paper,offset frame
    mov rowBytes,SWIDTH*4
    ret
ScreenPaper endp

PagePaper proc mat:dword
    imul eax,mat,PAGEBYTES
    add eax,offset pages+255*1024
    mov paper,eax
    mov rowBytes,-1024
    ret
PagePaper endp

; Calls must put the rectangle inside the chosen surface.
RectFill proc uses edi ebx,px:dword,py:dword,wide:dword,rectH:dword,ink:dword
    mov edi,py
    imul edi,rowBytes
    add edi,paper
    mov eax,px
    lea edi,[edi+eax*4]
    mov edx,rectH
    mov ebx,wide
    shl ebx,2
    neg ebx
    add ebx,rowBytes
    mov eax,ink
    .while edx
        mov ecx,wide
        rep stosd
        add edi,ebx
        dec edx
    .endw
    ret
RectFill endp

PrintText proc uses esi ebx edi,sz:dword,px:dword,py:dword,sx:dword,sy:dword,tracking:dword,ink:dword
    local xPos:dword,yPos:dword,bits:dword
    mov esi,sz
    .while byte ptr [esi]
        movzx eax,byte ptr [esi]
        inc esi
        sub eax,32
        cmp eax,63
        ja Fatal
        imul edi,eax,7
        add edi,offset glyphs
        mov eax,py
        mov yPos,eax
        mov ebx,7
        .repeat
            movzx eax,byte ptr [edi]
            inc edi
            shl eax,27
            mov bits,eax
            mov eax,px
            mov xPos,eax
            .while bits
                shl bits,1
                jnc blankBit
                invoke RectFill,xPos,yPos,sx,sy,ink
            blankBit:
                mov eax,sx
                add xPos,eax
            .endw
            mov eax,sy
            add yPos,eax
            dec ebx
        .until zero?
        imul eax,sx,5
        add eax,tracking
        add px,eax
    .endw
    ret
PrintText endp

DiskFill proc uses ebx edi,px:dword,py:dword,r:dword,ink:dword
    mov ebx,r
    neg ebx
    .repeat
        mov eax,ebx
        imul eax,eax
        mov edx,r
        imul edx,edx
        sub edx,eax
        cvtsi2ss xmm0,edx
        sqrtss xmm0,xmm0
        cvttss2si edi,xmm0
        mov eax,px
        sub eax,edi
        lea ecx,[edi*2+1]
        mov edx,py
        add edx,ebx
        invoke RectFill,eax,edx,ecx,1,ink
        inc ebx
    .until sdword ptr ebx > r
    ret
DiskFill endp

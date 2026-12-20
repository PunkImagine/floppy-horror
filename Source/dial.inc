; A single clock face painted on arrival. The two moving hands are
; projected geometry in front of this enamel dial.
.data
dialUnit db "MINUTEN",0
cashNumber db "17",0
tickAngle real4 0.10471975512
.data?
dialDigits db 3 dup(?)
.code

DialPosition proc idx:dword,hand:dword
    local tickX:sdword,tickY:sdword
    fild idx
    fmul tickAngle
    fsincos
    fimul hand
    fistp tickY
    fimul hand
    fistp tickX
    mov eax,tickX
    mov edx,tickY
    ret
DialPosition endp

MakeDial proc uses ebx esi edi
    local tone:dword,weight:dword
    invoke PagePaper,T_DIAL
    invoke RectFill,0,0,256,256,142025h
    invoke DiskFill,128,128,126,995c34h
    invoke DiskFill,128,128,122,0ecbd70h
    invoke DiskFill,128,128,119,1c292eh
    invoke DiskFill,128,128,113,0d6d1b3h
    invoke DiskFill,128,128,100,263d39h
    invoke DiskFill,128,128,98,0ddd4b0h
    invoke DiskFill,128,128,66,9f9e80h
    invoke DiskFill,128,128,63,0ded9bdh
    invoke PrintText,offset dialUnit,101,83,1,1,2,294345h
    invoke PrintText,offset cashNumber,114,156,2,3,2,89352ch
    xor ebx,ebx
    .repeat
        mov tone,162c29h
        mov weight,2
        mov eax,ebx
        xor edx,edx
        mov ecx,5
        div ecx
        .if !edx
            mov tone,7e201dh
            mov weight,4
            mov eax,ebx
            xor edx,edx
            mov ecx,10
            div ecx
            add al,48
            add dl,48
            mov dialDigits,al
            mov dialDigits[1],dl
            invoke DialPosition,ebx,82
            add eax,117
            neg edx
            add edx,121
            invoke PrintText,offset dialDigits,eax,edx,2,2,2,141f29h
        .endif
        invoke DialPosition,ebx,106
        add eax,128
        neg edx
        add edx,128
        invoke DiskFill,eax,edx,weight,tone
        inc ebx
    .until ebx == 60
    ret
MakeDial endp

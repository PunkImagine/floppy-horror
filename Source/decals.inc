; Enamel wayfinding, public health poster and damaged clock.
.data
stationA db "A VENTIL",0
stationB db "B VENTIL",0
stationC db "C VENTIL",0
hallText db "SCHWIMMHALLE",0
exitText db "< AUSGANG >",0
westText db "A  UMKLEIDE",0
eastText db "B  DUSCHEN",0
pumpText db "C  FILTER",0
nightText db "STADTBAD   OST",0
cashText db "KASSE",0
poolText db "3.80 M",0
eyesText db "NICHT",0
aloneText db "ALLEIN",0
batheText db "BADEN",0
lowerText db "BADEREGEL  04",0
unitText db "01",0
dialStep real4 0.523598776
.code
MakeSigns proc uses ebx esi edi
    invoke PagePaper,T_VALVE
    invoke RectFill,0,0,256,256,182424h
    invoke PrintText,offset stationA,5,7,2,4,6,0ffd053h
    invoke PrintText,offset stationB,5,55,2,4,6,0ffd053h
    invoke PrintText,offset stationC,5,103,2,4,6,0ffd053h
    invoke PagePaper,T_SIGNS
    invoke RectFill,0,0,256,256,10363bh
    xor ebx,ebx
    .repeat
        invoke RectFill,0,ebx,256,2,0e7d6a6h
        add ebx,34
    .until ebx >= 238
    invoke PrintText,offset hallText,8,7,3,3,5,0ffead0h
    invoke RectFill,0,36,207,32,8e210eh
    invoke PrintText,offset exitText,6,41,3,3,3,0fff1c8h
    invoke PrintText,offset westText,7,75,3,3,3,0fdf3d3h
    invoke PrintText,offset eastText,8,109,3,3,3,0fdf3d3h
    invoke PrintText,offset pumpText,6,143,3,3,4,0fdf3d3h
    invoke PrintText,offset nightText,8,178,2,3,7,0f1b541h
    invoke PrintText,offset cashText,5,211,3,3,4,0fbdd8bh
    invoke PrintText,offset poolText,116,211,2,3,3,0fbdd8bh
    invoke PagePaper,T_MARKS
    invoke RectFill,0,0,256,256,0e1ce94h
    xor ebx,ebx
    .repeat
        mov eax,ebx
        inc eax
        mov ecx,10
        xor edx,edx
        div ecx
        add al,'0'
        add dl,'0'
        mov unitText,al
        mov unitText[1],dl
        mov eax,ebx
        mov edx,ebx
        and eax,7
        shl eax,5
        add eax,5
        shr edx,3
        shl edx,5
        add edx,3
        invoke PrintText,offset unitText,eax,edx,2,2,2,223938h
        inc ebx
    .until ebx >= 64
    invoke PagePaper,T_POSTER
    invoke RectFill,0,0,100,142,0ebd5a5h
    invoke RectFill,4,4,92,134,14737eh
    invoke PrintText,offset eyesText,9,10,2,3,3,0ffeacaH
    invoke PrintText,offset aloneText,9,35,2,3,3,0ffeacaH
    invoke DiskFill,68,76,19,0e8a84bh
    invoke RectFill,4,76,92,62,123943h
    invoke DiskFill,38,77,14,0e54c2eh
    invoke RectFill,24,77,29,13,0fee5b2h
    invoke RectFill,36,79,6,3,123943h
    invoke RectFill,4,87,92,9,14737eh
    invoke RectFill,30,91,36,1,0e8a84bh
    invoke RectFill,13,86,44,1,0ebd5a5h
    invoke RectFill,47,83,42,1,0ebd5a5h
    invoke RectFill,5,80,22,1,0ebd5a5h
    invoke PrintText,offset batheText,10,101,2,3,4,0ffeacah
    invoke PrintText,offset lowerText,10,127,1,1,1,0f8b263h
    invoke PagePaper,T_CLOCK
    invoke RectFill,0,0,110,110,182928h
    invoke DiskFill,55,55,52,657c75h
    invoke DiskFill,55,55,50,203331h
    invoke DiskFill,55,55,47,0ebe3c0h
    xor ebx,ebx
    .repeat
        cvtsi2ss xmm1,ebx
        movss tubeCos,xmm1
        fld tubeCos
        fmul dialStep
        fsincos
        fstp tubeCos
        fstp tubeSin
        loadi xmm0,41
        movaps xmm1,xmm0
        mulss xmm0,tubeCos
        mulss xmm1,tubeSin
        cvtss2si eax,xmm0
        cvtss2si edx,xmm1
        add eax,53
        add edx,53
        invoke RectFill,eax,edx,4,4,142321h
        inc ebx
    .until ebx >= 12
    invoke RectFill,51,53,35,5,142321h
    invoke RectFill,53,54,4,37,142321h
    invoke DiskFill,55,55,4,942e1ah
    ; A hand dragged down the clock face, still bleeding at the fingertips.
    invoke DiskFill,37,44,7,732a1bh
    invoke RectFill,32,28,2,14,882c17h
    invoke RectFill,36,26,2,16,600f09h
    invoke RectFill,40,28,2,14,720f0ah
    invoke RectFill,44,33,2,10,791c11h
    invoke RectFill,30,39,2,6,6e170dh
    invoke RectFill,28,37,2,5,6e170dh
    invoke RectFill,34,48,3,33,842719h
    invoke RectFill,39,47,2,22,66160dh
    invoke RectFill,43,48,1,39,772012h
    ; Desaturate and erode the painted lettering in the same noise field as the walls.
    mov edi,offset pages+T_SIGNS*PAGEBYTES
    mov esi,T_SIGNS
    pxor xmm7,xmm7
    .repeat
        xor ebx,ebx
        .repeat
            movzx eax,streaks[ebx]
            movzx edx,crust[ebx]
            add eax,edx
            sub eax,258
            sar eax,1
            cmp eax,-63
            jg paintHere
            mov dword ptr [edi+ebx*4],9e7a59h
        paintHere:
            movd xmm0,dword ptr [edi+ebx*4]
            punpcklbw xmm0,xmm7
            movd xmm1,eax
            pshuflw xmm1,xmm1,0
            paddw xmm0,xmm1
            packuswb xmm0,xmm7
            movd dword ptr [edi+ebx*4],xmm0
            inc ebx
        .until ebx >= 65536
        add edi,PAGEBYTES
        inc esi
    .until esi >= T_STEPS
    ret
MakeSigns endp

; A single, broken trail of bare prints leading away from the pool.
; Sole impression. Signed offsets describe the left foot. The right
; impression uses the same nibs mirrored across its local centre.
.data
sole db  0,0,5,0bh,0fh,33h,   1,5,4,11h,15h,45h
     db  2,10,4,0bh,12h,35h, 1,15,6,09h,16h,40h
     db -4,23,2,0ah,11h,35h, 1,23,1,10h,1bh,4ah
     db  4,21,1,07h,10h,37h, 7,19,1,00h,11h,55h
.code
Footprint proc uses ebx esi edi,px:sdword,py:sdword,side:sdword
    mov esi,offset sole
    .repeat
        movsx eax,byte ptr [esi]
        imul eax,side
        add eax,px
        movzx edx,byte ptr [esi+1]
        add edx,py
        movzx edi,byte ptr [esi+2]
        mov ebx,[esi+2]
        shr ebx,8
        invoke DiskFill,eax,edx,edi,ebx
        add esi,6
    .until esi >= offset sole+48
    ret
Footprint endp
MakeTrail proc uses ebx esi edi
    mov esi,offset pages+T_CHECK*PAGEBYTES
    mov edi,offset pages+T_STEPS*PAGEBYTES
    mov ecx,65536
    rep movsd
    invoke PagePaper,T_STEPS
    invoke Footprint,96,9,-1
    invoke Footprint,133,76,1
    invoke Footprint,113,152,-1
    invoke Footprint,130,223,1
    invoke RectFill,120,125,2,47,3a1611h
    invoke RectFill,122,107,1,59,3b1814h
    invoke DiskFill,151,108,3,460912h
    invoke DiskFill,155,100,2,53100ah
    invoke DiskFill,108,246,2,35120ch
    mov esi,offset pages+T_CHECK*PAGEBYTES
    mov edi,offset pages+T_STEPS*PAGEBYTES
    xor ebx,ebx
    .repeat
        mov eax,[edi+ebx*4]
        cmp eax,[esi+ebx*4]
        je pristine
        cmp whiteNoise[ebx],29
        jb erode
        or dword ptr [edi+ebx*4],1f000000h
        jmp pristine
    erode:
        mov eax,[esi+ebx*4]
        mov [edi+ebx*4],eax
    pristine:
        inc ebx
    .until ebx >= 65536
    ret
MakeTrail endp

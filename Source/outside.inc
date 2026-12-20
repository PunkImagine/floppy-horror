; Final shot across the wet street. It lies beyond the entire playable
; building, outside the far plane and the navigation grid.
.data
rainTint dd 0e171ah
streetLean real4 -0.164
streetTilt real4 0.114
.data?
streetDrop dd ?
.code

Street proc uses ebx
    invoke Quad,-2100,-5150,0,4200,0,0,0,2060,0,T_POOL
    brick -2100,-3100,0,2100,-3060,1260,T_BLACK
    brick -1330,-3753,0,1810,-3540,713,T_CONCRETE,2
    brick -1351,-3790,700,1830,-3520,731,T_INK,2
    brick -1410,-3767,0,1850,-3753,81,T_AQUA
    brick -1400,-3788,307,1660,-3754,330,T_BLACK,2
    brick -390,-3870,300,390,-3762,333,T_ENAMEL,2
    brick -383,-3873,301,383,-3870,309,T_GOLD
    brick -180,-3765,335,180,-3752,414,T_ENAMEL
    plate -122,-3766,355,244,0,35,T_SIGNS,0,170
    brick -179,-3771,413,179,-3762,419,T_STEEL
    brick -96,-3779,412,96,-3771,416,T_FLUOR
    lamp 0,-3888,388,402,161,219,207
    ; Transom windows and wet iron facade.
    mov ebx,-1135
    .repeat
        lea eax,[ebx+183]
        brick ebx,-3759,457,eax,-3753,645,T_PANE
        lea eax,[ebx+85]
        lea edx,[ebx+96]
        brick eax,-3768,455,edx,-3758,648,T_BLACK
        lea eax,[ebx+183]
        brick ebx,-3771,551,eax,-3758,562,T_INK
        add ebx,207
    .until sdword ptr ebx >= 1142
    mov ebx,-768
    .repeat
        lea eax,[ebx+175]
        brick ebx,-3779,45,eax,-3765,285,T_PANE
        lea eax,[ebx-15]
        brick eax,-3784,45,ebx,-3762,298,T_ENAMEL
        lea eax,[ebx+174]
        brick ebx,-3786,201,eax,-3779,214,T_BLACK
        add ebx,192
    .until sdword ptr ebx > 768
    brick -376,-3917,0,376,-3770,15,T_CONCRETE,2
    brick -337,-3884,15,337,-3770,30,T_CONCRETE,2
    brick -306,-3848,30,306,-3770,45,T_CONCRETE,2
    brick -206,-3790,45,206,-3766,291,T_STEEL,2
    brick -196,-3797,51,-4,-3789,282,T_INK
    brick 4,-3797,51,196,-3789,282,T_INK
    brick -184,-3799,105,-16,-3797,265,T_PANE
    brick 16,-3799,105,184,-3797,265,T_PANE
    brick -179,-3804,121,179,-3799,127,T_GOLD
    brick -193,-3799,68,193,-3797,80,T_STEEL
    alarm 0,-3832,277
    lamp -381,-4026,266,732,56,128,152
    lamp 383,-3945,273,639,84,134,170
    lamp 634,-4025,530,806,52,109,184
    lamp -738,-4081,531,705,42,82,141
    brick -355,-3878,0,-328,-3850,302,T_TILE,2
    brick 328,-3878,0,355,-3850,302,T_TILE,2
    lamp 262,-4143,152,352,166,130,84
    pipe 265,-4143,0,265,-4143,391,6,T_RUST
    pipe 265,-4143,384,183,-4143,384,5,T_RUST
    invoke Tube,183,-4143,386,183,-4143,366,7,30,12,T_BLACK
    invoke Tube,183,-4143,366,183,-4143,354,24,1,12,T_LAMP
    lamp 183,-4143,348,701,325,246,155,64
    ; Empty safety rail, street lane markings.
    mov ebx,-735
    .repeat
        pipe ebx,-4150,0,ebx,-4150,94,5,T_STEEL
        add ebx,120
    .until sdword ptr ebx > -135
    pipe -735,-4150,94,-135,-4150,94,5,T_STEEL
    pipe -735,-4150,52,-135,-4150,52,3,T_STEEL
    mov ebx,-1460
    .repeat
        lea eax,[ebx+141]
        brick ebx,-4420,1,eax,-4410,2,T_PAINT
        add ebx,220
    .until sdword ptr ebx > 1400
    brick -1540,-4270,0,1470,-4252,3,T_GRATE
    ret
Street endp

StreetCamera proc
    .if nightShift
        loadi xmm0,-237
        movss player,xmm0
        loadi xmm0,1007
        movss player[4],xmm0
        mov yaw,0
        mov pitch,0
        mov bob,0
        mov eyeShift,0
        call UpdateYaw
        ret
    .endif
    loadi xmm0,-229
    movss player,xmm0
    loadi xmm0,-4760
    movss player[4],xmm0
    mov eax,streetLean
    mov yaw,eax
    mov eax,streetTilt
    mov pitch,eax
    mov bob,0
    mov eyeShift,0
    call UpdateYaw
    ret
StreetCamera endp

; Rain in the epilogue catches the street light.
StreetRain proc uses esi ebx edi
    mov esi,725
    mov eax,15747811
    movd xmm3,dword ptr rainTint
    .repeat
        call Rand32
        push eax
        mov edi,eax
        and eax,1023
        mov ebx,edi
        shr ebx,11
        and ebx,1023
        shr edi,23
        and edi,15
        add edi,9
        imul edi,sceneTicks
        add ebx,edi
        shr edi,3
        sub eax,edi
        and eax,1023
        and ebx,1023
        .if eax < SWIDTH-2 && ebx < SHEIGHT-12
            imul ebx,SWIDTH
            add ebx,eax
            mov ecx,8
            .repeat
                movd xmm0,frame[ebx*4]
                paddusb xmm0,xmm3
                movd frame[ebx*4],xmm0
                add ebx,SWIDTH
                .if ecx == 5
                    dec ebx
                .endif
                dec ecx
            .until zero?
        .endif
        pop eax
        dec esi
    .until zero?
    ret
StreetRain endp

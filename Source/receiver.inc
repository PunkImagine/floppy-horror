; Relay hall. Three independently wired listening trumpets face the
; cross-over gantry, the bass traps and the operator's linen diagram.
T_CALL equ T_DIRECTORY+1
.data
hornMetal dd T_GOLD,T_AQUA,T_WHITE
receiverHides dd -1158,4345, 725,2390, -1842,3042
receiverPatrol dd -1610,3940, 318,3830, 1650,2750, 636,1700, 1762,544, 652,1718, 1510,3630, -1440,3830, -1644,1691
.code

; Local coordinates point to the rear of the horn. Make the inner skin
; separately, so the mouth can be read from either side of the hall.
CallHorn proc uses ebx esi edi,px:sdword,py:sdword,side:sdword,rowID:dword
    local x0:sdword,x1:sdword,y0:sdword,y1:sdword
    mov ebx,px
    mov esi,py
    lea eax,[ebx-162]
    mov x0,eax
    lea eax,[ebx+162]
    mov x1,eax
    lea eax,[esi-110]
    mov y0,eax
    lea eax,[esi+110]
    mov y1,eax
    brick x0,y0,0,x1,y1,81,T_VITREOUS,3
    mov edi,numFaces
    brick -155,-99,77,155,100,92,T_GOLD
    brick -124,46,87,124,94,312,T_BAFFLE
    pipe -99,24,268,-99,-85,268,4,T_STEEL
    pipe 99,24,268,99,-85,268,4,T_STEEL
    brick -120,-86,242,120,-67,286,T_WOOD
    invoke Notice,0,-87,248,1,T_CALL,rowID
    pipe -95,0,80,-95,0,189,6,T_RUST
    pipe 95,0,80,95,0,189,6,T_RUST
    pipe -99,0,171,99,0,171,9,T_ENAMEL
    pipe 0,48,171,0,8,171,33,T_GRATE,20
    invoke Tube,0,9,171,0,-38,171,28,39,24,T_RED
    invoke Tube,0,-38,171,0,-98,171,39,77,24,T_RED
    mov ecx,rowID
    invoke Tube,0,-98,171,0,-101,171,77,69,24,hornMetal[ecx*4-8]
    mov ebx,numFaces
    invoke Tube,0,-101,171,0,-36,171,69,31,24,T_STAIN
    invoke Tube,0,-36,171,0,7,171,31,22,24,T_DARKRED
    .while ebx < numFaces
        mov eax,ebx
        shl eax,7
        or dword ptr faces[eax+F_FLAGS],TWOSIDE
        inc ebx
    .endw
    invoke Tube,0,7,171,0,6,171,24,0,22,T_INK
    invoke Tube,0,6,171,0,-22,171,7,2,12,T_PIPE
    invoke Tube,0,-24,171,0,-26,171,8,0,14,T_EMBER
    pipe 112,-54,90,112,-54,159,4,T_PIPE
    pipe 112,-58,159,112,-79,159,14,T_BLACK,12
    invoke Tube,112,-80,159,112,-81,159,13,0,12,T_GRATE
    pipe 112,-57,162,112,-57,178,4,T_RUST
    pipe 112,-57,178,112,-57,185,7,T_INK
    pipe -112,-46,90,-112,-46,146,9,T_GRATE
    pipe -112,-46,145,-112,-46,156,15,T_GOLD,10
    pipe -112,-46,157,-112,-46,168,12,T_BLACK,10
    cvtsi2ss xmm0,side
    movss rotCos,xmm0
    mov rotSin,0
    call SetBasis
    cvtsi2ss xmm0,px
    cvtsi2ss xmm1,py
    unpcklps xmm0,xmm1
    movq qword ptr basisO,xmm0
    mov basisO[8],0
    invoke TransformBatch,edi
    imul eax,side,-207
    add eax,esi
    lamp px,eax,241,582,311,192,103,10
    imul eax,side,-38
    add eax,esi
    lamp px,eax,177,150,482,47,18,16
    ret
CallHorn endp

BassTrap proc uses esi ebx,px:sdword,py:sdword,n:dword
    local back:sdword,opposite:sdword,height:sdword
    mov ebx,px
    mov esi,py
    imul eax,n,104
    add eax,esi
    mov back,eax
    lea edx,[ebx+238]
    mov opposite,edx
    brick ebx,esi,0,edx,eax,105,T_RUST,3
    brick ebx,esi,105,opposite,back,270,T_BAFFLE,3
    brick ebx,esi,270,opposite,back,286,T_INK
    add ebx,119
    add esi,52
    mov height,327
    .repeat
        pipe ebx,esi,286,ebx,esi,height,44,T_PIPE,12
        mov eax,height
        add eax,7
        pipe ebx,esi,height,ebx,esi,eax,47,T_RUST,12
        sub ebx,126
        pipe ebx,esi,8,ebx,esi,268,11,T_GOLD,6
        add ebx,252
        pipe ebx,esi,8,ebx,esi,268,9,T_ENAMEL,6
        sub ebx,126
        add esi,104
        add height,12
    .until esi >= back
    ret
BassTrap endp

MakeReceiver proc uses ebx
    invoke Hull,462,T_TILE,T_FLOOR
    invoke Partition,254,0,322,2930
    invoke Partition,-2200,1100,-875,1180
    invoke Partition,-370,1100,254,1180
    invoke Partition,-2200,3220,-1650,3280
    invoke Partition,-1190,3220,254,3280
    invoke Partition,322,2520,1400,2610
    invoke Partition,1900,2520,2200,2610
    invoke Partition,985,1090,2200,1150
    ; A long service bridge spans the two acoustic chambers.
    girder -2200,3601,4400,342
    girder -2200,3940,4400,342
    pipe -2200,3671,371,2200,3671,371,22,T_RUST
    pipe -2200,3816,366,2200,3816,366,11,T_STEEL
    mov ebx,-2134
    .repeat
        pipe ebx,3601,415,ebx,3940,415,5,T_ENAMEL,5
        add ebx,160
    .until sdword ptr ebx >= 2200
    ; Relay cabinet and switchboard.
    invoke LightBox,-1610,993,T_PRINT+1,T_CALL,1
    invoke Notice,-612,1098,264,1,T_CALL,0
    brick -875,1100,254,-367,1180,462,T_ENAMEL,2
    invoke Notice,-96,1098,159,1,T_CALL,6
    plate -349,1098,97,110,0,110,T_CLOCK,0,0
    brick -2100,230,0,-2001,810,217,T_BAFFLE,3
    pipe -2051,476,215,-2051,476,461,18,T_PIPE
    lightBar -285,521,380
    lamp -1267,413,197,712,114,153,196
    lamp -651,1008,224,475,167,197,187
    ; The air locks keep the real whistle audible across walls.
    invoke BassTrap,-1340,1710,10
    invoke BassTrap,-862,2310,7
    invoke BassTrap,1104,1340,8
    invoke BassTrap,1502,1742,5
    invoke Hatch,-406,3158,T_CALL,5
    invoke PlaceLockers,offset receiverHides,3
    invoke Notice,-1811,1183,156,-1,T_CALL,2
    invoke Notice,-97,1183,168,-1,T_CALL,5
    invoke Notice,-1976,3218,151,1,T_CALL,2
    invoke Notice,1840,1152,158,-1,T_CALL,3
    invoke Notice,1217,2519,166,1,T_CALL,7
    invoke Notice,748,2612,148,-1,T_CALL,7
    invoke Notice,-678,3283,213,-1,T_CALL,5
    invoke Notice,902,4497,201,1,T_CALL,4
    pipe -2009,1180,339,-2009,3222,339,25,T_PIPE
    pipe -1920,1180,331,-1920,3222,331,11,T_RUST
    pipe -1860,1180,320,-1860,3222,320,7,T_GOLD
    ring -1000,3207,136
    plate -712,4496,109,100,0,142,T_POSTER,0,0
    lightBar -1315,1575,324
    lamp -1825,1371,208,526,257,131,43
    lightBar -1538,2882,368
    lamp -417,1972,185,675,114,156,159
    lamp -1475,2281,223,686,181,96,59
    lamp -1562,3406,212,655,171,90,29,25
    lightBar -1034,3673,311
    lightBar 1080,3667,312
    lamp 1736,2872,151,774,124,159,161
    lamp 1899,1959,224,659,90,76,151
    lamp 658,2107,264,705,178,110,61
    lightBar 721,1307,303
    lamp 1229,717,186,697,139,92,42
    pipe 420,224,387,2181,224,387,9,T_GOLD
    cable 911,226,386,87
    cable 1436,226,386,106
    alarm 517,429,273
    invoke CallHorn,-1775,4384,1,2
    invoke CallHorn,1703,115,-1,3
    invoke CallHorn,180,4384,1,4
    ret
MakeReceiver endp

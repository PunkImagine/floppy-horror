; Two switchboards and two insulated carriers. The central corridor
; can be traversed only after a fuse powers the shutter motor.
T_CURRENT equ T_DIRECTORY+3
.data
electricJobs dd 0,874,265,0, -1600,1930,248,1, 1530,1480,248,2
             dd -1640,4370,253,3, 1510,4370,253,4, -477,3479,228,5
electricHides dd -1988,820, 473,2492, -1251,3125
electricPatrol dd 1562,3734, 1954,2530, 1920,970, 18,537, -1936,1302, -2034,2780
               dd -1554,3862, 205,4340, 1399,3928
pulleyRate real4 0.083
.data?
gateOpen dd ?
leverTime dd ?
.code

; All cabinets face south. The ceramic bobbin sits between brass jaws.
Cabinet proc uses ebx esi edi,slot:dword
    local left:sdword,right:sdword,back:sdword,tip:sdword,hue:dword
    mov edi,slot
    shl edi,4
    mov ebx,electricJobs[edi]
    mov esi,electricJobs[edi+4]
    mov hue,T_RED
    .if slot >= 3
        mov hue,T_WHITE
    .endif
    lea eax,[ebx-145]
    mov left,eax
    lea eax,[ebx+145]
    mov right,eax
    lea eax,[esi+107]
    mov back,eax
    brick left,esi,0,right,back,329,T_FERRIC,3
    add left,12
    sub right,12
    sub esi,2
    brick left,esi,61,right,back,274,hue
    sub esi,3
    add left,5
    sub right,5
    brick left,esi,66,right,back,269,T_INK
    dec esi
    invoke Notice,ebx,esi,226,1,T_CURRENT,slot
    add left,45
    sub right,45
    sub esi,2
    brick left,esi,82,right,back,218,T_FERRIC
    sub esi,2
    add left,52
    sub right,52
    brick left,esi,86,right,back,213,T_PIPE
    lea eax,[esi-41]
    mov tip,eax
    mov edi,104
    .repeat
        lea eax,[ebx-19]
        lea edx,[ebx+19]
        lea ecx,[edi+8]
        brick eax,tip,edi,edx,esi,ecx,T_GOLD
        add edi,85
    .until edi > 200
    lea edx,[esi-6]
    pipe ebx,esi,297,ebx,edx,297,18,T_INK,14
    lea eax,[ebx+58]
    lea edx,[esi-6]
    pipe eax,esi,197,eax,edx,197,17,T_WOOD,13
    lea eax,[ebx+58]
    lea edx,[esi-10]
    invoke Tube,eax,esi,197,eax,edx,197,16,0,13,T_WHITE
    lea eax,[ebx+58]
    lea edx,[esi-11]
    pipe eax,edx,209,eax,edx,212,1,T_INK,4
    lea eax,[ebx+67]
    lea edx,[esi-11]
    pipe eax,edx,202,eax,edx,205,1,T_RED,4
    lea eax,[ebx-62]
    lea edx,[esi-10]
    pipe eax,esi,138,eax,edx,138,9,T_ENAMEL
    sub esi,114
    lamp ebx,esi,272,597,211,172,111,12
    add esi,172
    pipe ebx,esi,328,ebx,esi,483,12,hue
    ret
Cabinet endp

; Vertical pressure vessels with flanges, bolts, a steam manifold and
; a service ladder. Collide with the plinth, not with a bounding cylinder.
Boiler proc uses ebx esi edi,px:sdword,py:sdword
    local left:sdword,right:sdword,frontY:sdword,back:sdword
    mov ebx,px
    mov esi,py
    lea eax,[ebx-165]
    mov left,eax
    lea eax,[ebx+165]
    mov right,eax
    lea eax,[esi-166]
    mov frontY,eax
    lea eax,[esi+166]
    mov back,eax
    brick left,frontY,0,right,back,62,T_PIPE,3
    brick left,frontY,61,right,back,73,T_BORDER
    pipe ebx,esi,72,ebx,esi,380,142,T_FERRIC,20
    invoke Tube,ebx,esi,380,ebx,esi,421,142,107,20,T_PIPE
    invoke Tube,ebx,esi,421,ebx,esi,439,107,42,20,T_RUST
    pipe ebx,esi,437,ebx,esi,604,42,T_FERRIC,14
    mov edi,95
    .repeat
        lea eax,[edi+12]
        pipe ebx,esi,edi,ebx,esi,eax,148,T_GOLD,20
        add edi,129
    .until edi >= 360
    add left,67
    add right,-67
    pipe left,frontY,62,left,frontY,399,4,T_STEEL
    add left,49
    pipe left,frontY,62,left,frontY,399,4,T_STEEL
    mov edi,81
    .repeat
        lea eax,[ebx-98]
        pipe eax,frontY,edi,left,frontY,edi,3,T_STEEL,6
        add edi,32
    .until edi > 382
    pipe ebx,esi,177,ebx,frontY,177,39,T_PIPE,14
    mov edi,frontY
    sub frontY,4
    invoke Tube,ebx,edi,177,ebx,frontY,177,42,38,16,T_RUST
    dec frontY
    invoke Tube,ebx,edi,177,ebx,frontY,177,36,0,16,T_GAUZE
    sub frontY,2
    lea eax,[ebx+19]
    pipe ebx,frontY,172,eax,frontY,193,2,T_RED,6
    mov edi,-2
    .repeat
        imul eax,edi,12
        add eax,ebx
        mov edx,edi
        imul edx,edx
        shl edx,2
        neg edx
        add edx,207
        lea ecx,[edx-5]
        pipe eax,frontY,edx,eax,frontY,ecx,1,T_INK,5
        inc edi
    .until sdword ptr edi > 2
    pipe right,frontY,95,right,frontY,399,7,T_RUST
    pipe right,frontY,378,right,esi,378,9,T_ENAMEL
    sub frontY,56
    lamp ebx,frontY,274,471,240,82,27,6
    ret
Boiler endp

MakeEngine proc uses ebx
    invoke Hull,608,T_FERRIC,T_CONCRETE
    invoke Partition,-960,875,960,960
    invoke Partition,-960,3540,960,3620
    invoke Partition,-960,960,-880,1870
    invoke Partition,880,960,960,1870
    invoke Partition,-960,2600,-880,3540
    invoke Partition,880,2600,960,3540
    invoke Partition,-80,960,80,2100
    invoke Partition,-80,2510,80,3540
    invoke LightBox,0,874,T_PRINT+3,T_CURRENT,0
    invoke Notice,-620,874,184,1,T_CURRENT,1
    invoke Notice,614,874,184,1,T_CURRENT,2
    invoke Notice,-480,3621,173,-1,T_CURRENT,3
    invoke Notice,480,3621,173,-1,T_CURRENT,4
    invoke Hatch,-477,3479,T_CURRENT,5
    invoke PlaceLockers,offset electricHides,3
    invoke Boiler,-479,1470
    invoke Boiler,464,1470
    invoke Boiler,462,3160
    invoke Boiler,-1791,2750
    invoke Boiler,1712,3020
    invoke Boiler,-761,4150
    invoke Boiler,694,4150
    mov ebx,1
    .repeat
        invoke Cabinet,ebx
        inc ebx
    .until ebx > 4
    ; A red overhead bus runs directly from the carrier to the motor.
    ; The red feeder terminates at the west junction box. Its warning
    ; lamp gives the swimmer a landmark through the first locker door.
    pipe -1600,1978,478,-1600,25,478,12,T_RED
    pipe -1600,25,478,-1830,25,478,12,T_RED
    pipe -1830,25,478,-1830,25,250,12,T_RED
    brick -1954,1,59,-1706,19,252,T_PIPE
    brick -1945,19,68,-1715,21,241,T_RED
    invoke Notice,-1830,22,82,-1,T_CURRENT,1
    alarm -1830,44,199
    lamp -1737,169,215,532,220,154,93
    pipe -1600,624,478,1530,624,478,12,T_RED
    pipe 1530,624,478,1530,1528,478,12,T_RED
    pipe -1640,4418,478,1510,4418,478,12,T_WHITE
    pipe -1214,196,370,-1214,4492,370,19,T_RUST
    pipe 1202,13,408,1202,4492,408,27,T_PIPE
    pipe -2178,2235,412,2178,2235,412,26,T_FERRIC
    pipe -2178,2269,458,2178,2269,458,18,T_RUST
    pipe -2178,2486,405,2178,2486,405,8,T_GOLD
    brick -83,2099,313,83,2512,608,T_GRATE
    pipe 0,2080,328,0,2520,328,53,T_FERRIC,16
    brick -80,2098,297,80,2512,304,T_EMBER
    pipe -252,2304,305,-252,2304,608,8,T_PIPE
    pipe 252,2304,305,252,2304,608,8,T_PIPE
    ; Deep steel trusses and two suspended ducts.
    mov ebx,388
    .repeat
        lea eax,[ebx+18]
        brick -2200,ebx,521,2200,eax,572,T_PIPE
        pipe -2200,ebx,512,-1200,ebx,602,8,T_RUST
        pipe 1200,ebx,602,2200,ebx,512,8,T_RUST
        add ebx,742
    .until ebx > 4450
    lightBar -973,604,395
    lightBar 487,548,331
    lamp -1768,1108,323,710,162,94,63
    lamp -1487,2311,312,866,167,134,74
    lamp -1439,3247,307,741,82,175,176
    lamp -53,4058,259,780,216,119,37
    lamp 1115,3788,397,695,162,121,94
    lamp 2091,2770,351,640,154,87,68
    lamp 2012,1865,219,677,193,148,69
    lamp 1633,685,358,770,123,136,188
    lightBar -387,2191,359
    lightBar 555,2171,349
    lamp 231,1785,198,469,220,87,36
    alarm -855,2690,236
    alarm 814,2587,223
    alarm 1179,3277,293
    alarm -1324,4016,272
    invoke Notice,0,4498,149,1,T_CURRENT,7
    invoke Notice,0,1,172,-1,T_CURRENT,6
    ret
MakeEngine endp

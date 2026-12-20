; At the end of the flood galleries, the original training lane is still
; occupied. A low kerb is solid, but the throw passes over it.
T_LANE equ T_DIRECTORY+5
.data
rescueJobs dd -1060,860,248,0, -1680,3560,235,1, 1690,3170,237,2
           dd 0,1900,267,3, 1250,4382,232,4
floatRate real4 0.073
lookNorth real4 0.80
.data?
towLength dd ?
floatClock dd ?
.code

; Alternating rails carry the stained screens in the bandage room.
Curtain proc uses ebx esi edi,xl:sdword,py:sdword,xr:sdword
    mov ebx,xl
    mov esi,py
    mov edi,xr
    lea eax,[esi+11]
    brick ebx,esi,24,edi,eax,241,T_DRESSING,3
    lea eax,[esi+5]
    pipe ebx,eax,243,edi,eax,243,4,T_STEEL
    lea eax,[esi+5]
    pipe ebx,eax,1,ebx,eax,255,4,T_PIPE
    lea eax,[esi+5]
    pipe edi,eax,1,edi,eax,255,4,T_PIPE
    add ebx,20
    .while sdword ptr ebx < edi
        lea eax,[esi+4]
        pipe ebx,eax,234,ebx,eax,250,6,T_GOLD,6
        add ebx,67
    .endw
    ret
Curtain endp

MakeRescue proc uses ebx esi edi
    invoke Hull,550,T_MOSAIC,T_MATTING
    invoke Partition,-1160,860,-1110,4040
    invoke Partition,-2200,4040,-1110,4100
    invoke Partition,-1110,3620,1050,3690
    invoke Partition,1950,3620,2200,3690
    invoke LightBox,-1060,860,T_PRINT+5,T_LANE,0
    invoke Hatch,1250,4382,T_LANE,4
    invoke Curtain,-2200,1430,-1570
    invoke Curtain,-1780,2420,-1160
    invoke Notice,-1794,1428,163,1,T_LANE,5
    invoke Notice,-1525,2419,184,1,T_LANE,1
    ; A supply shelf. Only the removable sling is built per frame.
    brick -1870,3560,0,-1490,3860,233,T_LOCKER,3
    brick -1832,3552,78,-1528,3560,197,T_INK
    brick -1860,3503,66,-1500,3560,80,T_STEEL
    invoke Notice,-1680,3550,199,1,T_LANE,1
    pipe -1680,3554,173,-1680,3498,173,6,T_PIPE
    invoke Tube,-1680,3498,173,-1680,3495,173,8,0,10,T_FERRIC
    brick -1821,3547,90,-1760,3551,170,T_DRESSING
    brick -1600,3547,90,-1541,3551,170,T_DRESSING
    lamp -1680,3375,235,527,255,192,132,9
    lamp -1817,1578,290,592,114,152,117
    alarm -1340,2339,211
    ; Concrete coping and a raised service apron around the still water.
    brick -919,1900,0,919,3440,13,T_POOL,SOLID
    mov edi,numFaces
    invoke Quad,-899,1919,14,1798,0,0,0,1500,0,T_POOL
    invoke LightWaves,edi,0
    brick -919,1900,12,919,1920,21,T_WHITE
    brick -919,3420,12,919,3440,21,T_WHITE
    mov ebx,-918
    .repeat
        lea eax,[ebx+18]
        brick ebx,1920,12,eax,3420,21,T_WHITE
        add ebx,1818
    .until sdword ptr ebx >= 915
    ; Two floats mark the line of sight to the missing swimmer.
    mov ebx,-246
    .repeat
        pipe ebx,1920,20,ebx,3421,20,2,T_GOLD,6
        mov esi,1940
        .repeat
            lea eax,[esi+35]
            pipe ebx,esi,20,ebx,eax,20,7,T_RED
            lea eax,[esi+39]
            lea edx,[esi+76]
            pipe ebx,eax,20,ebx,edx,20,7,T_WHITE
            add esi,137
        .until esi > 3338
        add ebx,492
    .until sdword ptr ebx > 246
    ; Towing lane: the end line is a physical mark on the deck.
    brick -202,674,1,202,694,2,T_STRIPE
    brick -202,694,1,-193,1898,2,T_GOLD
    brick 193,694,1,202,1898,2,T_GOLD
    invoke Notice,0,8,157,-1,T_LANE,7
    brick -336,1894,0,-250,1955,62,T_PIPE,3
    brick 250,1894,0,336,1955,62,T_PIPE,3
    pipe -302,1927,62,-302,1927,158,7,T_STEEL
    pipe 302,1927,62,302,1927,158,7,T_STEEL
    brick -428,1905,113,-181,1918,165,T_INK
    brick 181,1905,113,428,1918,165,T_INK
    invoke Notice,-303,1903,124,1,T_LANE,3
    invoke Notice,303,1903,124,1,T_LANE,6
    invoke Notice,0,3617,203,1,T_LANE,0
    lamp -300,1792,180,329,197,185,142
    lamp 300,1792,180,329,197,185,142
    lamp 0,3516,244,385,141,182,206
    ; Drum over two bearings, secured on the east deck.
    brick 1504,3170,0,1876,3440,73,T_FERRIC,3
    brick 1515,3194,72,1551,3390,215,T_STEEL
    brick 1829,3194,72,1865,3390,215,T_STEEL
    pipe 1475,3280,154,1905,3280,154,18,T_PIPE
    pipe 1555,3280,154,1575,3280,154,80,T_FERRIC,18
    pipe 1805,3280,154,1825,3280,154,80,T_FERRIC,18
    pipe 1575,3280,154,1805,3280,154,48,T_INK,14
    invoke Notice,1690,3168,26,1,T_LANE,2
    lamp 1690,3083,230,488,218,156,97
    ring 2069,3609,237
    ring -621,3609,181
    lightBar -456,371,355
    lightBar 1336,892,392
    lightBar 134,1819,376
    lightBar 0,2990,375
    lightBar -1684,2900,349
    lamp 0,2686,276,1063,37,136,188
    lamp -130,3329,141,720,54,213,183
    lamp 1867,1744,263,908,148,116,94
    lamp 363,3843,281,688,140,68,59
    ; Sloping spine of the rescue crane runs from the drum to the pool.
    pipe 1720,3280,461,100,3280,461,14,T_PIPE,10
    pipe 1720,3330,180,1720,3280,478,12,T_PIPE
    pipe 1720,3330,264,1146,3280,461,8,T_STEEL
    pipe 100,3280,461,100,3280,114,3,T_GOLD
    pipe 99,3280,127,81,3280,104,4,T_STEEL
    pipe 81,3280,104,66,3280,116,4,T_STEEL
    ret
MakeRescue endp

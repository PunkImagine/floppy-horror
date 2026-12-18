; West changing rooms. A double row of numbered lockers forms each island.
lockerRow macro px,py,firstID
    brick px,py,0,px+588,py+105,198,T_BLACK,3
    brick px-4,py-6,198,px+592,py+112,203,T_ENAMEL
    lockerX = px
    lockerID = firstID
    repeat 12
        if (lockerID EQ 5) or (lockerID EQ 29)
            ; Bent-open door.
            brick lockerX+4,py-4,8,lockerX+7,py,192,T_RUST
            brick lockerX+4,py-4,135,lockerX+46,py,138,T_STEEL
            invoke Quad,lockerX+1,py-5,8,32,-35,0,0,0,185,T_LOCKER
            or dword ptr [eax+F_FLAGS],TWOSIDE
            brick lockerX,py-37,0,lockerX+34,py,190,-1,SOLID
        else
            brick lockerX+1,py-3,8,lockerX+48,py,194,T_LOCKER
            mov edx,numFaces
            shl edx,7
            mov dword ptr faces[edx-6*F_SIZE+F_S],(lockerID MOD 4)*64
            brick lockerX+37,py-7,87,lockerX+42,py-3,105,T_BLACK
            plate lockerX+9,py-4,117,32,0,21,T_MARKS,(lockerID MOD 8)*32,(lockerID/8)*32
        endif
        brick lockerX+1,py+105,8,lockerX+48,py+109,194,T_LOCKER
        mov edx,numFaces
        shl edx,7
        mov dword ptr faces[edx-5*F_SIZE+F_S],((lockerID+1) MOD 4)*64
        brick lockerX+7,py+109,87,lockerX+12,py+113,105,T_BLACK
        plate lockerX+40,py+110,117,-32,0,21,T_MARKS,((lockerID+12) MOD 8)*32,((lockerID+12)/8)*32
        lockerX = lockerX+49
        lockerID = lockerID+1
    endm
endm

.code
Lockers proc
    slab -2330,840,-940,3040,368,T_CHECK
    wall -2370,800,-2330,3080
    wall -2330,800,-940,840
    wall -2330,3040,-940,3080
    wall -1472,840,-1434,1270
    wall -1472,2594,-1434,3040
    brick -1491,1247,0,-1415,1286,245,T_ENAMEL,3
    brick -1491,2577,0,-1415,2616,245,T_ENAMEL,3
    lockerRow -1993,1510,0
    lockerRow -1993,2234,24
    bench -1900,1794
    brick -1842,1789,48,-1780,1844,53,T_GAUZE
    brick -1842,1788,11,-1780,1793,48,T_GAUZE
    brick -1568,1820,0,-1499,1897,38,T_WOOD,3
    ; A short screen in front of the benches leaves a second way around.
    brick -1197,1487,0,-1168,2299,259,T_ENAMEL,3
    brick -1235,1483,259,-1127,2310,276,T_RUST,2
    plate -1167,2000,111,0,-100,142,T_POSTER,0,0
    brick -1133,1480,0,-1126,2288,4,T_GRATE
    ; Private cubicles on the far wall, the last curtain is torn open.
    cabinY = 1037
    repeat 5
        brick -2330,cabinY,0,-2114,cabinY+11,239,T_ENAMEL,3
        pipe -2119,cabinY,229,-2119,cabinY+361,229,3,T_STEEL
        brick -2330,cabinY+42,0,-2273,cabinY+305,44,T_WOOD,3
        brick -2128,cabinY+14,21,-2118,cabinY+146,224,T_GAUZE,3
        brick -2128,cabinY+298,21,-2118,cabinY+357,224,T_GAUZE,3
        cabinY = cabinY+361
    endm
    brick -2330,2842,0,-2114,2855,239,T_ENAMEL,3
    girder -2330,1467,1390,314
    girder -2330,2440,1390,314
    pipe -2036,840,290,-2036,3040,290,8,T_RUST
    pipe -1274,840,286,-1274,3040,286,13,T_RUST
    brick -2063,981,274,-2010,1007,304,T_STEEL
    plate -1407,3039,119,100,0,142,T_POSTER,0,0
    plate -1351,843,120,-100,0,142,T_POSTER,0,0
    lightBar -1677,1280,302
    lightBar -1608,1993,321
    lightBar -1025,2445,302
    alarm -2014,1870,257
    alarm -1180,1015,259
    lamp -1280,1138,150,391,125,104,75
    lamp -1840,2541,153,486,171,103,43
    lamp -2177,2573,204,367,50,118,121
    lamp -1097,1772,141,465,202,116,72
    lamp -1257,2775,258,437,164,159,93
    ret
Lockers endp

; East showers. Two ranks of cold taps, broken drains and shattered partitions.
ShowerRoom proc
    slab 940,840,2330,3040,394,T_FLOOR
    wall 940,800,2330,840,394
    wall 2330,800,2370,3080,394
    wall 940,3040,2330,3080,394
    wall 940,1240,1263,1278,394
    wall 940,2526,1263,2564,394
    brick 1536,840,0,1587,1084,259,T_AQUA,3
    brick 1536,2791,0,1587,3040,259,T_AQUA,3
    brick 1544,1427,0,1647,2421,272,T_TILE,3
    brick 1537,1424,272,1654,2429,281,T_ENAMEL,2
    brick 1654,1427,0,1684,2421,2,T_GRATE
    brick 1504,1427,0,1534,2421,2,T_GRATE
    girder 940,1356,1390,340
    girder 940,2412,1390,340
    pipe 1592,845,312,1592,3039,312,13,T_ENAMEL
    pipe 1522,845,314,1522,3039,314,8,T_RUST
    pipe 2131,845,315,2131,3039,315,10,T_STEEL
    pipe 1373,845,305,1373,3039,305,12,T_RUST
    tapY = 1510
    repeat 6
        pipe 1656,tapY,78,1656,tapY,229,3,T_STEEL
        pipe 1535,tapY,78,1535,tapY,229,3,T_STEEL
        pipe 1656,tapY,224,1703,tapY,218,3,T_RUST
        pipe 1535,tapY,224,1488,tapY,218,3,T_RUST
        invoke Tube,1703,tapY,218,1708,tapY,205,4,13,8,T_STEEL
        invoke Tube,1488,tapY,218,1483,tapY,205,4,13,8,T_STEEL
        brick 1647,tapY-14,99,1665,tapY+14,113,T_STEEL
        brick 1526,tapY-14,99,1544,tapY+14,113,T_STEEL
        brick 1665,tapY-11,102,1673,tapY-4,110,T_RED
        brick 1518,tapY+4,102,1526,tapY+11,110,T_AQUA
        tapY = tapY+163
    endm
    brick 1935,1168,0,1967,1492,247,T_TILE,3
    brick 1935,1897,0,1967,2352,247,T_TILE,3
    brick 1933,1164,247,1969,1496,252,T_RED
    brick 1933,1893,247,1969,2356,252,T_RED
    brick 1933,2355,0,2207,2394,215,T_PANE,3
    brick 1967,1169,0,2157,1200,201,T_PANE,3
    brick 1967,1203,0,1974,1209,247,T_STEEL
    brick 2100,840,0,2116,3039,2,T_GRATE
    ; Small tiled sluice behind a blind corner.
    brick 940,1570,0,1116,1618,239,T_AQUA,3
    brick 940,2197,0,1116,2244,239,T_AQUA,3
    bench 985,2020
    plate 942,1802,122,0,100,142,T_POSTER,0,0
    plate 1403,3039,133,110,0,110,T_CLOCK,0,0
    ring 1802,3018,153
    brick 1766,3012,0,1838,3040,189,-1,SOLID
    lightBar 1310,1485,324
    lightBar 1819,2273,313
    lightBar 1959,978,321
    alarm 2075,1732,270
    lamp 1188,1032,208,395,73,137,176
    lamp 1060,1957,127,344,60,101,135
    lamp 1432,2729,174,606,116,194,225
    lamp 1762,1684,153,510,76,151,192
    lamp 2182,2614,200,478,54,102,99
    ret
ShowerRoom endp

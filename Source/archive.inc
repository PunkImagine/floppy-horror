; Below the turnstile. Wet paper, brass token drawers, an enlarger
; and red safety glass in place of the public pool's blue strip lights.
.data
nightBoards db "FUNDB",93,"RO",0,"DUNKELKAMMER",0,"AUSGABE",0,"DIENSTGANG",0
            db "FACH  07",0,"FACH  17",0,"FACH  71",0,"NOCH  1  IM BAD",0
.code

ArchiveType proc uses esi ebx edi
    invoke PagePaper,T_DIRECTORY
    invoke RectFill,0,0,256,256,0e2225h
    mov esi,offset nightBoards
    xor ebx,ebx
    .repeat
        lea eax,[ebx+1]
        invoke RectFill,0,eax,224,29,854331h
        lea eax,[ebx+2]
        invoke RectFill,1,eax,222,27,281e1bh
        lea eax,[ebx+4]
        invoke RectFill,4,eax,4,23,0cd482eh
        xor edi,edi
        .while byte ptr [esi+edi]
            inc edi
        .endw
        imul eax,edi,-7
        add eax,113
        lea edx,[ebx+8]
        invoke PrintText,esi,eax,edx,2,2,4,0f9de9fh
        lea esi,[esi+edi+1]
        add ebx,32
    .until ebx >= 256
    ret
ArchiveType endp

SafetyLight proc uses ebx,posX:sdword,posY:sdword
    local x0:sdword,x1:sdword
    mov ebx,posX
    lea eax,[ebx-55]
    mov x0,eax
    lea eax,[ebx+55]
    mov x1,eax
    pipe posX,posY,310,posX,posY,361,3,T_STEEL
    pipe x0,posY,310,x1,posY,310,13,T_RUST
    pipe x0,posY,297,x1,posY,297,7,T_EMBER,9
    lamp posX,posY,282,717,342,59,27,33
    ret
SafetyLight endp

; One row of boxes with slightly uneven card handles.
Stalls proc uses esi edi ebx,px:sdword,py:sdword,count:dword
    local rightX:sdword,backY:sdword,frontY:sdword,topZ:sdword,cardX:sdword,cardEnd:sdword
    mov ebx,px
    imul eax,count,85
    add eax,ebx
    mov rightX,eax
    mov eax,py
    add eax,55
    mov backY,eax
    brick px,py,0,rightX,backY,227,T_WOOD,3
    xor esi,esi
    .repeat
        mov edi,20
        .repeat
            lea eax,[ebx+79]
            mov rightX,eax
            lea eax,[edi+44]
            mov topZ,eax
            mov eax,py
            sub eax,4
            test edi,32
            jz shut
            sub eax,6
        shut:
            mov frontY,eax
            brick ebx,frontY,edi,rightX,py,topZ,T_LOCKER
            sub frontY,4
            lea eax,[ebx+23]
            mov cardX,eax
            add eax,32
            mov cardEnd,eax
            lea eax,[edi+16]
            lea edx,[edi+26]
            brick cardX,frontY,eax,cardEnd,py,edx,T_GOLD
            add edi,50
        .until edi >= 220
        add ebx,85
        inc esi
    .until esi >= count
    ret
Stalls endp

TokenDesk proc uses ebx esi,px:sdword,markY:dword
    local x0:sdword,x1:sdword,leftX:sdword,endX:sdword
    mov ebx,px
    lea eax,[ebx-141]
    mov x0,eax
    lea eax,[ebx+141]
    mov x1,eax
    brick x0,4334,0,x1,4500,274,T_ENAMEL,3
    brick x0,4330,247,x1,4341,270,T_RUST
    lea eax,[ebx-112]
    mov leftX,eax
    add eax,224
    mov endX,eax
    brick leftX,4280,105,endX,4334,122,T_WOOD,1
    brick leftX,4331,124,endX,4334,184,T_INK
    brick leftX,4330,183,endX,4334,190,T_LAMP
    plate leftX,4328,203,224,0,32,T_DIRECTORY,0,0
    mov edx,markY
    sub [eax+F_T],edx
    lea eax,[ebx-40]
    lea edx,[ebx+40]
    brick eax,4309,123,edx,4332,153,T_STEEL
    lea eax,[ebx-16]
    lea edx,[ebx+16]
    brick eax,4304,136,edx,4310,141,T_GOLD
    pipe px,4319,270,px,4319,349,3,T_PIPE
    lamp px,4233,181,412,252,159,85,11
    ret
TokenDesk endp

; The clerk hung up the bathing caps and robes as if someone might
; still collect them. No two hang to exactly the same height.
CloakRail proc uses esi ebx edi,px:sdword,py:sdword,count:dword,cloth:dword
    local leftX:sdword,rightX:sdword,hem:sdword,behind:sdword,fore:sdword
    mov ebx,px
    mov esi,py
    lea eax,[esi+18]
    mov behind,eax
    lea eax,[esi-18]
    mov fore,eax
    imul eax,count,94
    add eax,ebx
    pipe ebx,esi,271,eax,esi,271,4,T_STEEL
    xor edi,edi
    .repeat
        add ebx,47
        lea eax,[ebx-31]
        mov leftX,eax
        lea eax,[ebx+31]
        mov rightX,eax
        pipe ebx,esi,271,ebx,esi,235,2,T_PIPE,5
        pipe leftX,esi,210,ebx,esi,235,3,T_GOLD,5
        pipe rightX,esi,210,ebx,esi,235,3,T_GOLD,5
        .if edi != 3
            imul eax,edi,43
            and eax,63
            add eax,74
            mov hem,eax
            invoke Tube,ebx,esi,225,ebx,esi,192,10,31,9,cloth
            invoke Tube,ebx,esi,192,ebx,esi,hem,31,26,9,cloth
            invoke Tube,leftX,esi,208,leftX,fore,135,8,11,6,cloth
            invoke Tube,rightX,esi,208,rightX,behind,141,8,12,6,cloth
            mov eax,hem
            sub eax,4
            pipe ebx,esi,eax,ebx,esi,hem,27,T_BORDER,9
            .if edi & 1
                mov cloth,T_ENAMEL
            .else
                mov cloth,T_DARKRED
            .endif
        .endif
        add ebx,47
        inc edi
    .until edi >= count
    ret
CloakRail endp

OfficeTrim proc uses ebx
    ; A card index and punched brass tokens under the last red number.
    brick -256,980,16,256,988,96,T_INK
    mov ebx,-234
    .repeat
        pipe ebx,976,83,ebx,963,83,3,T_GOLD
        pipe ebx,963,72,ebx,958,72,13,T_GOLD,12
        pipe ebx,965,78,ebx,957,78,2,T_BLACK,5
        lea eax,[ebx-13]
        lea edx,[ebx+13]
        brick eax,978,27,edx,981,49,T_GAUZE
        add ebx,52
    .until sdword ptr ebx >= 250
    pipe -257,980,151,-257,941,151,31,T_PIPE,20
    pipe -257,942,151,-257,937,151,27,T_GOLD,20
    pipe -257,936,151,-300,925,193,5,T_ENAMEL
    pipe -257,936,151,-200,925,170,5,T_ENAMEL
    pipe -257,936,151,-271,925,94,5,T_ENAMEL
    brick -277,948,124,-232,989,176,-1,1
    brick 164,976,123,271,1080,152,T_ENAMEL
    brick 172,978,152,262,1033,156,T_GAUZE
    brick 174,962,157,255,1004,164,T_WOOD
    brick 190,968,164,252,1003,171,T_GAUZE
    pipe 201,981,174,249,994,174,2,T_RED
    ; An empty hook exactly where the line of uniforms breaks.
    invoke CloakRail,-628,2297,11,T_GAUZE
    brick -667,2238,0,426,2362,48,T_WOOD,3
    pipe -640,2297,271,-640,2297,358,5,T_PIPE
    pipe 402,2297,271,402,2297,358,5,T_PIPE
    lamp -221,2116,193,605,196,57,38,12
    invoke CloakRail,151,4388,3,T_WHITE
    brick 138,4332,0,444,4441,39,T_ENAMEL,3
    pipe 291,4388,271,291,4388,360,4,T_STEEL
    ; The darkroom's work board, clock, sink drains and overhead ducts.
    brick -2189,399,58,-2170,904,269,T_WOOD,3
    brick -2170,425,66,-2163,877,251,T_ENAMEL
    plate -2161,596,142,0,110,110,T_CLOCK,0,0
    plate -2160,539,92,0,224,32,T_DIRECTORY,0,32
    lamp -1980,573,206,541,356,71,41,16
    pipe -1170,35,300,-1170,2340,300,9,T_RUST
    pipe -1214,35,288,-1214,2340,288,7,T_STEEL
    pipe -1951,2400,43,-1951,2250,43,9,T_PIPE
    pipe -1951,2250,43,-1738,2250,43,9,T_PIPE
    pipe -2020,2400,203,-2020,2371,203,18,T_ENAMEL
    ring -1162,2386,181
    ; Old marked towels and the wire cage above the desk.
    brick 603,2884,121,814,3014,143,T_GAUZE
    brick 624,2891,143,803,3014,152,T_DARKRED
    brick 626,2888,152,798,3017,161,T_GAUZE
    pipe 678,2981,162,678,2981,177,20,T_RED,11
    pipe 647,2931,220,647,2931,359,3,T_PIPE
    pipe 1421,2931,220,1421,2931,359,3,T_PIPE
    pipe 647,2931,220,1421,2931,220,5,T_PIPE
    pipe 647,2931,305,1421,2931,305,5,T_PIPE
    mov ebx,657
    .repeat
        pipe ebx,2931,220,ebx,2931,305,2,T_STEEL,4
        add ebx,31
    .until ebx >= 1421
    lamp 1361,2670,255,556,150,183,181,9
    ; Throat of the service corridor and the die-cut frame around the lock.
    pipe -1349,4458,91,-1349,4458,360,9,T_RUST
    pipe -1349,4458,91,-1161,4458,91,9,T_RUST
    pipe -1887,4470,114,-1887,4470,360,14,T_STEEL
    pipe -1887,4470,114,-2120,4470,114,14,T_STEEL
    plate -1257,4497,151,110,0,110,T_CLOCK,0,0
    brick -1536,4427,86,-1504,4433,144,T_STEEL
    pipe -1520,4428,102,-1520,4422,102,6,T_GOLD
    brick -1522,4420,96,-1518,4423,104,T_INK
    ret
OfficeTrim endp

MakeArchive proc uses ebx
    slab -2200,0,2200,4500,360,T_FLOOR
    wall -2240,-40,-2200,4540
    wall 2200,-40,2240,4540
    wall -2200,-40,2200,0
    wall -2200,4500,2200,4540
    wall -745,0,-685,440
    wall -745,930,-685,2420
    wall 665,0,725,1390
    wall 665,1870,725,2440
    wall -2200,2400,-685,2460
    wall -685,2400,1520,2460
    wall 2050,2400,2200,2460
    wall -5,2460,54,3000
    wall -5,3460,54,4500
    ; A waist-high turnstile with one number remaining.
    brick -340,988,0,340,1080,110,T_WOOD,3
    brick -354,970,108,354,1088,123,T_GOLD,3
    brick -137,994,123,137,1048,230,T_ENAMEL,3
    brick -131,988,163,131,995,213,T_RED
    plate -112,986,172,224,0,32,T_DIRECTORY,0,224
    brick -122,983,132,121,993,145,T_GRATE
    pipe -302,1020,121,-302,1020,352,4,T_STEEL
    pipe 302,1020,121,302,1020,352,4,T_STEEL
    pipe -302,1020,264,302,1020,264,6,T_RUST
    brick -120,1009,231,124,1035,275,T_WOOD
    plate -112,1008,237,224,0,32,T_DIRECTORY,0,0
    brick -813,540,238,-796,847,283,T_WOOD
    pipe -806,585,283,-806,585,360,3,T_STEEL
    pipe -806,798,283,-806,798,360,3,T_STEEL
    plate -794,575,244,0,224,32,T_DIRECTORY,0,32
    plate -680,1127,194,0,224,32,T_DIRECTORY,0,32
    plate 661,1325,164,0,-224,32,T_DIRECTORY,0,64
    lightBar 0,527,338
    alarm 0,965,295
    alarm -181,974,165
    lamp 187,828,148,417,224,131,66
    lamp -532,623,202,600,94,152,176
    lamp 409,1401,264,700,166,156,98
    ; Darkroom. The print lies on a light box above the developer tray.
    invoke Stalls,-2120,1050,7
    brick -1748,2252,0,-1327,2400,103,T_RUST,3
    brick -1764,2242,103,-1310,2397,116,T_STEEL,1
    brick -1701,2360,116,-1358,2390,287,T_BLACK,3
    plate -1626,2357,138,192,0,128,T_PRINT,0,0
    brick -1660,2288,116,-1404,2353,123,T_PANE
    brick -1658,2284,119,-1404,2288,128,T_ENAMEL
    pipe -1724,2314,116,-1724,2314,324,6,T_STEEL
    pipe -1724,2314,321,-1547,2314,321,5,T_STEEL
    invoke Tube,-1547,2314,321,-1547,2314,287,8,31,12,T_BLACK
    pipe -1547,2314,286,-1547,2314,289,30,T_EMBER,12
    lamp -1531,2222,205,490,355,85,55,18
    invoke SafetyLight,-1095,618
    invoke SafetyLight,-1911,1530
    ; Lines of hanging test slips, a tiled wash trough and the yellow lead.
    pipe -2200,1240,274,-745,1240,274,1,T_STEEL,5
    mov ebx,-2136
    .repeat
        lea eax,[ebx+42]
        brick ebx,1238,227,eax,1241,271,T_GAUZE
        lea eax,[ebx+15]
        lea edx,[ebx+22]
        brick eax,1236,259,edx,1243,279,T_WOOD
        add ebx,124
    .until sdword ptr ebx >= -830
    brick -1031,1710,0,-745,2134,97,T_TILE,3
    brick -1042,1700,97,-745,2145,114,T_ENAMEL
    pipe -801,1814,114,-801,1814,209,6,T_RUST
    lamp -1132,1835,136,427,100,81,75
    ; Mail sacks and sorting bins divide the east aisle.
    invoke Stalls,770,795,10
    brick 1353,1355,0,1483,2163,241,T_ENAMEL,3
    brick 1347,1350,239,1491,2174,254,T_RUST
    plate 1345,1853,134,0,-224,32,T_DIRECTORY,0,64
    ring 1103,2391,162
    brick 1582,2482,255,1864,2504,304,T_WOOD
    pipe 1612,2493,302,1612,2493,360,3,T_PIPE
    pipe 1831,2493,302,1831,2493,360,3,T_PIPE
    plate 1609,2481,263,224,0,32,T_DIRECTORY,0,64
    pipe 761,88,284,761,2382,284,11,T_PIPE
    pipe 776,88,275,776,2382,275,5,T_GOLD
    lightBar 1003,1521,323
    invoke SafetyLight,1843,684
    lamp 1827,1903,249,746,133,164,183
    ; Three return slots. Each has a different number behind the counter.
    invoke TokenDesk,588,128
    invoke TokenDesk,1250,160
    invoke TokenDesk,1912,192
    brick 597,2891,0,1494,3027,106,T_RUST,3
    brick 587,2886,104,1504,3032,121,T_WOOD,1
    lamp 1762,2950,191,698,197,129,73
    lightBar 1018,3576,322
    plate 57,3646,169,0,224,32,T_DIRECTORY,0,96
    ; The closed service door looks through a grille into the return tunnel.
    invoke Stalls,-1988,3522,15
    brick -1811,4443,0,-1415,4500,283,T_ENAMEL,3
    brick -1743,4433,0,-1482,4443,261,T_INK,1
    brick -1754,4431,257,-1470,4442,273,T_STRIPE
    plate -1723,4430,169,224,0,32,T_DIRECTORY,0,96
    brick -1528,4421,115,-1497,4433,126,T_GOLD
    lightBar -1372,4142,319
    lamp -398,3160,226,634,105,159,147
    invoke SafetyLight,-1568,2958
    alarm -1608,4362,279
    call OfficeTrim
    ret
MakeArchive endp

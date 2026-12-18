; Main basin. The black water hides the lower part of the diving tower.
.code
Hall proc
    ; One continuous deck, with exactly aligned seams around the water.
    invoke Quad,-900,840,0,1800,0,0,0,456,0,T_FLOOR
    invoke Quad,-900,2584,0,1800,0,0,0,456,0,T_FLOOR
    invoke Quad,-900,1296,0,398,0,0,0,1288,0,T_FLOOR
    invoke Quad,502,1296,0,398,0,0,0,1288,0,T_FLOOR
    invoke Quad,-502,1296,0,1004,0,0,0,1288,0,T_POOL
    invoke Quad,-900,3040,688,1800,0,0,0,-2200,0,T_CEIL
    brick -520,1276,-20,520,2604,8,-1,SOLID
    brick -520,1276,0,520,1296,14,T_PAINT,CASTS
    brick -520,2584,0,520,2604,14,T_PAINT,CASTS
    brick -520,1296,0,-502,2584,14,T_PAINT,CASTS
    brick 502,1296,0,520,2584,14,T_PAINT,CASTS
    brick -540,1254,0,540,1271,2,T_GRATE
    brick -540,2610,0,540,2627,2,T_GRATE
    ; South elevation.
    wall -900,800,-320,840,688
    wall 320,800,900,840,688
    brick -320,800,368,320,840,688,T_CONCRETE,2
    brick -130,840,242,130,851,290,T_ENAMEL
    plate 94,852,248,-188,0,36,T_SIGNS,0,34
    brick -130,840,239,130,845,242,T_EMBER
    lamp 0,892,228,417,277,61,24,17
    bench -562,856
    bench 351,856
    ; Two doors per side avoid trapping the swimmer in a dead end.
    wall -940,840,-900,974,688
    wall -940,1174,-900,2680,688
    wall -940,2880,-900,3040,688
    wall 900,840,940,974,688
    wall 900,1174,940,2680,688
    wall 900,2880,940,3040,688
    doorY = 974
    repeat 2
        brick -940,doorY,246,-900,doorY+200,688,T_CONCRETE,2
        brick 900,doorY,246,940,doorY+200,688,T_CONCRETE,2
        slab -940,doorY,-900,doorY+200,246
        slab 900,doorY,940,doorY+200,246
        brick -900,doorY-20,256,-892,doorY+220,302,T_BLACK
        brick 892,doorY-20,256,900,doorY+220,302,T_BLACK
        plate -891,doorY-14,262,0,212,35,T_SIGNS,0,68
        plate 891,doorY+191,262,0,-192,35,T_SIGNS,0,102
        lamp -821,doorY+88,227,447,253,189,84
        lamp 817,doorY+88,242,410,62,208,238
        doorY = 2680
    endm
    ; Pump room entrances on either side of the tower.
    wall -900,3040,-760,3080,688
    wall -560,3040,560,3080,688
    wall 760,3040,900,3080,688
    gateX = -760
    repeat 2
        slab gateX,3040,gateX+200,3080,246
        brick gateX,3040,246,gateX+200,3080,688,T_CONCRETE,2
        brick gateX,3031,249,gateX+200,3040,298,T_ENAMEL
        plate gateX+12,3030,256,176,0,36,T_SIGNS,0,136
        lamp gateX+94,2960,253,410,214,164,92
        gateX = 560
    endm
    ; Roof trusses, columns and blocks of textured clerestory glass.
    bayY = 1210
    repeat 5
        girder -900,bayY,1800,634
        brick -898,bayY-36,0,-806,bayY+36,633,T_CONCRETE,3
        brick 806,bayY-36,0,898,bayY+36,633,T_CONCRETE,3
        brick -899,bayY-38,0,-803,bayY+38,184,T_AQUA
        brick 803,bayY-38,0,899,bayY+38,184,T_AQUA
        if bayY LT 2600
            brick -899,bayY+44,320,-886,bayY+313,612,T_PANE
            brick 886,bayY+44,320,899,bayY+313,612,T_PANE
            brick -890,bayY+40,303,-868,bayY+316,320,T_STEEL
            brick 868,bayY+40,303,890,bayY+316,320,T_STEEL
            brick -886,bayY+176,320,-875,bayY+184,616,T_BLACK
            brick 875,bayY+176,320,886,bayY+184,616,T_BLACK
            brick -886,bayY+42,468,-874,bayY+314,481,T_BLACK
            brick 874,bayY+42,468,886,bayY+314,481,T_BLACK
            lamp -719,bayY+179,470,610,47,114,153
            lamp 771,bayY+179,452,542,39,99,124
        endif
        bayY = bayY+356
    endm
    ; Lamps suspended over the fog.
    pipe -575,840,549,-575,3040,549,8,T_PIPE
    pipe 575,840,549,575,3040,549,8,T_RUST
    cable -575,1531,549,204
    cable 575,2057,549,203
    lightBar -575,1531,344
    lightBar 575,2057,344
    cable -34,1232,633,241
    cable 97,1232,633,241
    lightBar 31,1232,392
    lamp 0,1241,108,628,110,142,126
    ; Starting blocks, hand rails, and a single remaining string of floats.
    blockX = -394
    repeat 4
        brick blockX-20,1195,0,blockX+20,1253,48,T_CONCRETE,3
        brick blockX-34,1191,48,blockX+34,1262,58,T_PAINT,2
        brick blockX-34,1191,58,blockX+34,1262,62,T_RED
        plate blockX-16,1194,16,32,0,21,T_MARKS,((blockX+394)/262)*32,0
        blockX = blockX+262
    endm
    pipe 0,1296,3,0,2584,3,2,T_GAUZE,5
    floatY = 1325
    repeat 25
        pipe 0,floatY,2,0,floatY+28,2,6,T_RED,6
        pipe 0,floatY+28,2,0,floatY+45,2,5,T_WHITE,6
        floatY = floatY+50
    endm
    ladderX = -521
    repeat 2
        barY = 1690
        repeat 2
            pipe ladderX,barY,5,ladderX,barY,72,3,T_STEEL
            pipe ladderX,barY,72,ladderX+(ladderX/(-521))*25,barY,92,3,T_STEEL
            pipe ladderX+(ladderX/(-521))*25,barY,92,ladderX+(ladderX/(-521))*52,barY,84,3,T_STEEL
            pipe ladderX+(ladderX/(-521))*52,barY,84,ladderX+(ladderX/(-521))*52,barY,0,3,T_STEEL
            barY = barY+67
        endm
        ladderX = 521
    endm
    ; Diving tower. The ladder ends three metres above the water.
    brick -100,2639,0,100,2793,32,T_AQUA,3
    brick -79,2677,32,79,2763,525,T_CONCRETE,3
    brick -112,2400,286,112,2784,317,T_CONCRETE,2
    brick -116,2128,498,116,2790,528,T_CONCRETE,2
    brick -114,2396,294,114,2400,315,T_GOLD
    brick -117,2125,505,117,2128,525,T_RED
    pipe -99,2412,319,-99,2412,411,4,T_STEEL
    pipe 99,2412,319,99,2412,411,4,T_STEEL
    pipe -99,2412,411,-99,2772,411,4,T_STEEL
    pipe 99,2412,411,99,2772,411,4,T_STEEL
    pipe -101,2144,527,-101,2144,615,4,T_STEEL
    pipe 101,2144,527,101,2144,615,4,T_STEEL
    pipe -101,2144,615,-101,2710,615,4,T_STEEL
    pipe 101,2144,615,101,2710,615,4,T_STEEL
    pipe -33,2781,281,-33,2781,593,4,T_STEEL
    pipe 33,2781,281,33,2781,593,4,T_STEEL
    rungZ = 299
    repeat 10
        pipe -33,2781,rungZ,33,2781,rungZ,3,T_STEEL,6
        rungZ = rungZ+31
    endm
    brick -58,2670,86,58,2677,133,T_ENAMEL
    plate -44,2669,92,88,0,34,T_SIGNS,109,204
    alarm 0,2431,263
    lamp 101,2357,419,790,295,181,114
    lamp 2,2183,183,780,354,55,24
    lamp 0,1657,357,699,118,182,214
    lamp -244,2399,160,658,47,117,144
    plate -122,3038,396,244,0,35,T_SIGNS,0,170
    plate -55,3038,186,110,0,110,T_CLOCK,0,0
    alarm 0,3008,336
    ring 350,3010,134
    brick 314,3004,0,386,3040,170,-1,SOLID
    brick 307,3021,167,400,3040,177,T_RUST
    lamp 418,2856,180,368,158,148,96
    bench -478,2978
    ret
Hall endp

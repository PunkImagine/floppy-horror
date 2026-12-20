.code
Lobby proc uses ebx
    slab -320,-200,320,840,368,T_CHECK
    wall -354,-200,-320,840
    wall 320,-200,354,840
    wall -354,-236,354,-200
    wall -320,800,-111,840
    wall 111,800,320,840
    brick -111,800,236,111,840,368,T_PLASTER,CASTS
    ; Entrance lock and two old gate leaves.
    brick -130,-200,0,130,-187,249,T_RUST,SOLID or CASTS
    brick -118,-187,0,-2,-181,239,T_ENAMEL
    brick 2,-187,0,118,-181,239,T_ENAMEL
    brick -109,-181,30,109,-179,49,T_STRIPE
    brick -120,-181,147,120,-176,201,T_BLACK
    plate 94,-175,156,-188,0,36,T_SIGNS,0,34
    brick -92,-179,90,92,-168,97,T_GOLD
    alarm 0,-156,259
    lamp 0,-72,172,375,154,121,88
    ; Tiled piers and long cables delimit the ticket vestibule.
    brick -265,154,0,-215,212,368,T_TILE,3
    brick 215,154,0,265,212,368,T_TILE,3
    girder -320,183,640,314
    girder -320,620,640,314
    pipe 270,-194,292,270,799,292,13,T_RUST
    pipe 297,-194,292,297,799,292,9,T_PIPE
    pipe -260,-194,342,-260,798,342,8,T_PIPE
    pipe -235,-194,339,-235,798,339,6,T_RUST
    pipe 278,762,0,278,762,289,10,T_RUST
    pipe 307,762,0,307,762,289,7,T_RUST
    brick 258,743,0,320,800,289,-1,SOLID
    brick 261,743,33,318,779,43,T_BLACK
    brick 261,743,184,318,779,194,T_BLACK
    ; Ticket booth, with a slit below the security grille.
    brick -317,286,0,-122,529,103,T_AQUA,3
    brick -320,286,256,-122,531,368,T_PLASTER,2
    brick -320,283,103,-110,541,109,T_WOOD,2
    brick -128,286,109,-119,295,256,T_STEEL
    brick -128,520,109,-119,529,256,T_STEEL
    brick -317,518,110,-122,527,255,T_ENAMEL,2
    brick -128,398,110,-122,520,254,T_ENAMEL,2
    brick -280,282,113,-124,287,125,T_PIPE
    brick -316,282,239,-119,288,254,T_PIPE
    mov ebx,-310
    .repeat
        lea eax,[ebx+3]
        brick ebx,283,124,eax,287,241,T_RUST
        add ebx,14
    .until sdword ptr ebx > -128
    brick -319,283,181,-120,287,184,T_RUST
    brick -250,277,265,-129,286,311,T_BLACK
    plate -240,276,271,101,0,34,T_SIGNS,0,204
    brick -263,364,110,-213,416,152,T_BLACK
    brick -280,362,113,-196,387,118,T_GOLD
    brick -273,388,218,-192,402,224,T_EMBER
    lamp -213,376,193,322,278,86,39,23
    lamp -208,192,297,276,198,92,55
    ; One jammed turnstile. The open lane is on its right.
    brick -115,295,0,-79,366,111,T_STEEL,3
    brick -120,287,111,-74,374,119,T_RED,2
    brick -110,307,119,-79,349,121,T_STRIPE
    pipe -80,328,84,-68,328,84,11,T_BLACK
    pipe -72,324,85,-12,267,101,3,T_STEEL
    pipe -72,324,85,-17,343,34,3,T_STEEL
    pipe -72,324,85,-13,378,108,3,T_STEEL
    brick -85,267,0,-11,378,100,-1,SOLID
    ; Long bench under a torn pool regulation poster.
    brick 264,254,0,319,577,45,-1,SOLID
    brick 269,273,0,316,281,41,T_RUST,2
    brick 269,543,0,316,551,41,T_RUST,2
    brick 264,254,41,279,577,46,T_WOOD,2
    brick 283,254,41,298,577,46,T_WOOD,2
    brick 302,254,41,317,577,46,T_WOOD,2
    plate 318,464,109,0,-100,142,T_POSTER,0,0
    brick 258,492,46,312,535,50,T_GAUZE
    brick 258,492,14,261,535,47,T_GAUZE
    ; Hall portal, dial and life ring.
    brick -129,780,0,-112,819,255,T_ENAMEL,3
    brick 112,780,0,129,819,255,T_ENAMEL,3
    brick -112,780,236,112,820,255,T_STEEL,2
    brick -134,776,257,134,798,309,T_BLACK,2
    plate -122,775,265,244,0,36,T_SIGNS,0,0
    plate 143,798,133,110,0,110,T_CLOCK,0,0
    brick -268,790,194,-184,797,201,T_RUST
    ring -225,780,160
    brick -261,774,0,-189,800,196,-1,SOLID
    pipe -223,785,127,-211,764,66,2,T_GAUZE,5
    pipe -211,764,66,-210,765,15,2,T_GAUZE,5
    brick -297,658,0,-250,718,46,T_WOOD,3
    brick -320,600,1,320,616,2,T_GRATE
    ; Fixtures high enough to leave the portal legible.
    cable -78,354,367,74
    cable 67,354,367,74
    lightBar 0,354,293
    cable -105,626,314,117
    cable -87,626,314,97
    lamp 85,631,248,484,92,183,187
    lamp -205,703,50,245,136,35,14
    lamp 175,334,212,345,81,105,94
    ret
Lobby endp

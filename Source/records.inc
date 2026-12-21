; Paper archive. The two catalogue aisles bound a clear sight line from
; the whistle point to the attendant's post at the far end of the hall.
T_FILES equ T_DIRECTORY+6
.data
fileJobs dd -1540,1168,262,0, -436,1930,259,1, 0,2000,326,2
         dd 1730,3130,261,3, -1640,4382,248,4
fileHides dd -1770,1920, 1550,1790, -1355,3480
filePatrol dd 0,3490, 445,4090, -1015,4030, -1909,4056, -1940,2790
           dd -1288,1790, -1969,2784, -1880,4018, 0,4090
.code

; Each bank has shallow drawers with separate label holders and handles.
FileBank proc uses ebx esi edi,xl:sdword,py:sdword,columns:dword
    local xr:sdword,back:sdword,nearY:sdword,lip:sdword,upZ:sdword
    mov ebx,xl
    mov esi,py
    imul eax,columns,98
    add eax,ebx
    mov xr,eax
    lea eax,[esi+152]
    mov back,eax
    brick ebx,esi,0,xr,back,252,T_LOCKER,3
    lea eax,[esi-4]
    mov nearY,eax
    lea eax,[esi-9]
    mov lip,eax
    .repeat
        mov edi,10
        .repeat
            lea eax,[edi+43]
            mov upZ,eax
            lea eax,[ebx+4]
            lea edx,[ebx+94]
            brick eax,nearY,edi,edx,esi,upZ,T_VITREOUS
            lea eax,[ebx+19]
            lea edx,[edi+25]
            invoke Quad,eax,lip,edx,59,0,0,0,0,11,T_GAUZE
            lea eax,[ebx+33]
            lea edx,[edi+12]
            invoke Quad,eax,lip,edx,32,0,0,0,0,8,T_GOLD
            add edi,47
        .until edi > 231
        add ebx,98
    .until sdword ptr ebx >= xr
    ret
FileBank endp

MakeRecords proc uses ebx esi edi
    invoke Hull,437,T_BAFFLE,T_CHECK
    invoke Partition,-1100,782,-1020,1500
    invoke Partition,978,0,1055,1063
    invoke Partition,-889,2139,-684,3650
    invoke Partition,684,2139,889,3650
    invoke Partition,889,2140,1460,2224
    invoke Partition,-1490,2140,-889,2224
    invoke FileBank,-2200,1150,4
    invoke FileBank,-980,780,7
    invoke FileBank,244,780,6
    invoke FileBank,-1183,2684,3
    invoke FileBank,1514,910,7
    invoke FileBank,-2111,3120,5
    invoke FileBank,705,3827,5
    invoke FileBank,1357,3827,8
    invoke LightBox,-1540,1168,T_PRINT+6,T_FILES,0
    invoke Notice,-517,764,182,1,T_FILES,5
    invoke Notice,606,764,182,1,T_FILES,1
    invoke Notice,147,4499,213,1,T_FILES,6
    invoke Notice,1277,2139,156,1,T_FILES,3
    invoke Hatch,-1640,4382,T_FILES,4
    invoke PlaceLockers,offset fileHides,3
    ; Footplate between two induction rails. It is the only red floor.
    brick -246,2138,1,246,2602,3,T_RED
    mov ebx,-242
    .repeat
        lea eax,[ebx+8]
        brick ebx,2143,3,eax,2597,4,T_DARKRED
        add ebx,29
    .until sdword ptr ebx > 239
    pipe -225,2152,5,225,2588,5,5,T_WHITE,6
    pipe -225,2588,5,225,2152,5,5,T_WHITE,6
    brick -168,1944,1,168,1963,4,T_STRIPE
    mov ebx,-297
    .repeat
        lea eax,[ebx+26]
        brick ebx,2111,0,eax,2614,64,T_PIPE,3
        lea eax,[ebx+5]
        lea edx,[ebx+21]
        brick eax,2117,64,edx,2608,68,T_RED
        lea eax,[ebx+12]
        pipe eax,2330,70,eax,2330,427,9,T_ENAMEL
        add ebx,568
    .until sdword ptr ebx > 272
    brick -679,2280,305,679,2370,392,T_PIPE
    brick -486,2257,319,486,2280,366,T_INK
    invoke Notice,0,2254,326,1,T_FILES,2
    ; Binder press on the west edge. A pneumatically driven plunger
    ; forces a carbon copy through the conduit to the east desk.
    brick -625,1930,0,-280,2127,93,T_FERRIC,3
    brick -616,1968,93,-565,2085,256,T_PIPE
    brick -329,1968,93,-287,2085,256,T_PIPE
    brick -626,1950,218,-280,2110,265,T_LOCKER
    brick -554,1920,93,-340,2079,102,T_GOLD
    invoke Notice,-452,1929,39,1,T_FILES,1
    invoke Notice,-452,1949,225,1,T_FILES,7
    pipe -451,2040,262,-451,2040,407,12,T_STEEL
    pipe -451,2040,407,1730,2040,407,12,T_STEEL
    pipe 1730,2040,407,1730,3290,407,12,T_STEEL
    pipe 1730,3290,407,1730,3290,212,12,T_STEEL
    brick 1510,3130,0,1950,3424,113,T_WOOD,3
    brick 1577,3186,113,1883,3424,212,T_ENAMEL
    invoke Notice,1730,3184,164,1,T_FILES,3
    brick 1610,3173,118,1850,3186,148,T_INK
    pipe 1616,3169,127,1844,3169,127,8,T_FERRIC
    invoke Notice,-1930,1304,90,-1,T_FILES,6
    lamp -1948,1466,213,511,134,178,196
    lamp -451,1786,228,461,184,147,92
    lamp 0,2080,288,688,187,94,46,8
    lamp 0,2522,172,510,252,31,20
    lamp 0,3800,290,742,99,172,189,12
    lamp 1730,2956,261,514,209,176,101
    lamp 1723,1150,282,658,185,131,69
    lightBar -587,412,313
    lightBar 886,1498,328
    lightBar -1840,2548,319
    lightBar -684,3887,359
    lightBar 1674,3566,325
    cable -2010,581,405,219
    cable 1328,2752,402,251
    ret
MakeRecords endp

; Ribbed transfer galleries beneath the diving tower. Each passage is
; one 512 cm projection tile, with a different source above its glass.
T_TANK equ T_DIRECTORY+4
.data
bankX dd -1560,1360,-1190,1410
bankY dd 785,1635,2485,3335
tideJobs dd 0,762,247,0, -1560,793,272,1, 1360,1643,272,2
         dd -1190,2493,272,3, 1410,3343,272,4, -1470,4382,231,5
seaFloor real4 1.94
.code

; Add a field number to all receivers in this batch.
LightWaves proc uses ebx,fromFace:dword,idx:dword
    mov eax,idx
    shl eax,16
    or eax,SURGE
    mov ebx,fromFace
    .while ebx < numFaces
        mov edx,ebx
        shl edx,7
        or dword ptr faces[edx+F_FLAGS],eax
        inc ebx
    .endw
    ret
LightWaves endp

TankPassage proc uses ebx esi edi,idx:dword
    local x0:sdword,x1:sdword,rear:sdword,lip:sdword
    mov eax,idx
    mov ebx,bankX[eax*4]
    mov esi,bankY[eax*4]
    lea eax,[ebx-256]
    mov x0,eax
    lea eax,[ebx+256]
    mov x1,eax
    lea eax,[esi+512]
    mov rear,eax
    mov edi,numFaces
    brick -2200,esi,0,x0,rear,357,T_SINTER,3
    brick x1,esi,0,2200,rear,357,T_SINTER,3
    ; A lit translucent ceiling covers the passage.
    invoke Quad,x0,rear,358,512,0,0,0,-512,0,T_PANE
    invoke LightWaves,edi,idx
    brick -2200,esi,357,x0,rear,606,T_CONCRETE,2
    brick x1,esi,357,2200,rear,606,T_CONCRETE,2
    brick x0,esi,362,x1,rear,598,T_GRATE
    ; Reinforced lintel, emergency signs on both faces.
    lea eax,[esi-7]
    mov lip,eax
    brick -2200,lip,316,2200,esi,326,T_PIPE
    lea eax,[esi+14]
    brick x0,lip,267,x1,eax,362,T_INK
    mov edi,idx
    inc edi
    dec lip
    invoke Notice,ebx,lip,300,1,T_TANK,edi
    mov eax,rear
    inc eax
    invoke Notice,ebx,eax,288,-1,T_TANK,edi
    sub lip,31
    lamp ebx,lip,319,475,58,172,221,11
    ; The protective bars and the ceiling rack cast silhouettes on the water.
    lea edi,[esi+31]
    .repeat
        pipe x0,edi,352,x1,edi,352,6,T_PIPE,6
        add edi,74
    .until edi >= rear
    mov edi,x0
    add edi,8
    .repeat
        pipe edi,esi,27,edi,rear,27,6,T_INK,6
        pipe edi,esi,111,edi,rear,111,5,T_ENAMEL,6
        pipe edi,esi,249,edi,rear,249,3,T_STEEL,6
        lea eax,[esi+77]
        pipe edi,eax,22,edi,eax,342,5,T_PIPE,6
        lea eax,[esi+437]
        pipe edi,eax,22,edi,eax,342,5,T_PIPE,6
        add edi,496
    .until sdword ptr edi > x1
    lea eax,[esi+231]
    lamp ebx,eax,269,437,60,134,176
    lea eax,[esi+551]
    lamp ebx,eax,203,499,52,124,153
    ; A worn hazard stripe on either lip, flush with the rubber deck.
    lea eax,[esi-24]
    brick x0,eax,4,x1,esi,6,T_BORDER
    mov eax,rear
    add eax,24
    brick x0,rear,4,x1,eax,6,T_BORDER
    ret
TankPassage endp

TankDeck proc uses esi ebx,py:sdword,finishY:sdword
    mov esi,py
    mov eax,finishY
    sub eax,esi
    invoke Quad,-2200,esi,4,4400,0,0,0,eax,0,T_MATTING
    add esi,finishY
    sar esi,1
    pipe -2200,esi,457,2200,esi,457,33,T_FERRIC,12
    add esi,89
    pipe -2200,esi,480,2200,esi,480,16,T_PIPE
    mov ebx,-2035
    .repeat
        lea eax,[esi-58]
        pipe ebx,eax,467,ebx,eax,608,4,T_STEEL,5
        add ebx,834
    .until sdword ptr ebx >= 2100
    sub esi,74
    lamp -1527,esi,209,521,66,182,176
    lamp 1327,esi,197,517,87,123,167
    lamp 0,esi,293,724,167,122,73
    ret
TankDeck endp

MakeTanks proc uses ebx
    invoke Hull,608,T_SINTER,T_POOL
    invoke TankDeck,0,785
    invoke TankDeck,1297,1635
    invoke TankDeck,2147,2485
    invoke TankDeck,2997,3335
    invoke TankDeck,3847,4500
    xor ebx,ebx
    .repeat
        invoke TankPassage,ebx
        inc ebx
    .until ebx == 4
    invoke LightBox,0,762,T_PRINT+4,T_TANK,0
    invoke Notice,-652,784,179,1,T_TANK,6
    invoke Notice,345,1634,183,1,T_TANK,7
    invoke Notice,-278,2484,161,1,T_TANK,6
    invoke Notice,276,3334,184,1,T_TANK,7
    invoke Hatch,-1470,4382,T_TANK,5
    ring 350,750,142
    ring -599,1596,150
    ring 1258,2430,139
    ring -615,3286,145
    ring 1502,4459,152
    invoke Notice,1214,4497,157,1,T_TANK,5
    pipe -1420,4468,219,1297,4468,219,5,T_ENAMEL
    pipe 1071,4468,219,1103,4468,195,5,T_RED
    pipe 1071,4468,219,1103,4468,243,5,T_RED
    lamp 1256,4379,249,556,157,175,207,14
    lightBar -684,563,350
    lightBar 513,1505,370
    lightBar -399,2336,361
    lightBar 612,3128,389
    lightBar -902,4205,359
    cable -207,2260,460,242
    cable 910,396,460,270
    cable -1724,3157,460,223
    alarm -2055,1502,304
    alarm 2058,2273,237
    alarm -2062,3157,221
    alarm 82,4321,279
    ret
MakeTanks endp

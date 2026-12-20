; The hydrotherapy wing. Two straight exposures and one taken
; looking north with the patient behind the visitor.
T_THERAPY equ T_DIRECTORY+2
.data
therapyJobs dd 0,881,260,0, -1690,2000,310,1, -1690,4172,306,2, 1670,535,326,3, 510,3350,231,4
.code

FlashStand proc uses ebx esi edi,px:sdword,py:sdword,side:sdword,lineID:dword
    local x0:sdword,x1:sdword,y0:sdword,y1:sdword,post:sdword
    mov ebx,px
    mov esi,py
    lea eax,[ebx-151]
    mov x0,eax
    lea eax,[ebx+151]
    mov x1,eax
    lea eax,[esi-146]
    mov y0,eax
    lea eax,[esi+146]
    mov y1,eax
    invoke Quad,x0,y0,1,302,0,0,0,292,0,T_BORDER
    add x0,9
    add y0,9
    invoke Quad,x0,y0,2,284,0,0,0,274,0,T_MOSAIC
    mov edi,numFaces
    brick -119,136,250,119,166,297,T_INK
    invoke Notice,0,135,257,1,T_THERAPY,lineID
    invoke Notice,0,167,257,-1,T_THERAPY,lineID
    pipe -95,151,296,-95,151,480,3,T_STEEL
    pipe 95,151,296,95,151,480,3,T_STEEL
    brick -118,125,244,118,144,250,T_FLUOR
    pipe -351,0,0,-351,0,211,12,T_PIPE,12
    pipe -351,0,12,-351,0,35,42,T_VITREOUS,12
    brick -394,-60,121,-304,60,205,T_VITREOUS
    pipe -304,0,163,-268,0,163,32,T_INK,16
    invoke Tube,-269,0,163,-264,0,163,33,26,18,T_GOLD
    invoke Tube,-264,0,163,-263,0,163,26,0,18,T_PANE
    invoke Tube,-263,0,163,-261,0,163,9,0,12,T_BLACK
    pipe -344,0,202,-344,0,225,5,T_RUST
    invoke Tube,-356,0,229,-316,0,229,4,36,14,T_STEEL
    invoke Tube,-316,0,229,-311,0,229,36,0,14,T_WHITE
    pipe -351,-38,164,-368,-38,290,2,T_PIPE,6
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
    imul eax,side,-351
    add eax,ebx
    mov post,eax
    lea ecx,[eax-47]
    lea edx,[eax+91]
    lea eax,[esi-60]
    mov y0,eax
    lea eax,[esi+60]
    mov y1,eax
    .if side == -1
        sub ecx,44
        sub edx,44
    .endif
    brick ecx,y0,0,edx,y1,247,-1,1
    lamp ebx,esi,233,582,119,192,241,22
    imul eax,side,-280
    add eax,ebx
    lamp eax,esi,226,344,313,78,33,15
    ret
FlashStand endp

MirrorWall proc uses ebx
    brick -2162,4497,0,-1229,4500,396,T_BLACK
    mov ebx,-2074
    .repeat
        plate ebx,4496,35,256,0,256,T_SILVER,0,0
        lea eax,[ebx+5]
        brick ebx,4491,31,eax,4498,299,T_STEEL
        add ebx,256
    .until sdword ptr ebx >= -1306
    brick -1306,4491,31,-1301,4498,299,T_STEEL
    brick -2087,4482,18,-1289,4497,36,T_PIPE
    brick -2087,4482,290,-1289,4497,316,T_PIPE
    brick -2081,4480,303,-1298,4484,310,T_FLUOR
    invoke Notice,-1690,4495,320,1,T_THERAPY,6
    alarm -1272,4440,186
    lamp -1710,4331,301,754,151,147,224
    ret
MirrorWall endp

BathCot proc uses ebx,px:sdword,py:sdword
    local x0:sdword,x1:sdword,y0:sdword,y1:sdword,endY:sdword
    mov ebx,px
    lea eax,[ebx-77]
    mov x0,eax
    lea eax,[ebx+77]
    mov x1,eax
    mov eax,py
    add eax,258
    mov endY,eax
    brick x0,py,0,x1,endY,74,T_MOSAIC,3
    add x0,9
    sub x1,9
    mov eax,py
    add eax,10
    mov y0,eax
    mov eax,endY
    sub eax,10
    mov y1,eax
    brick x0,y0,74,x1,y1,77,T_POOL
    add x0,12
    sub x1,12
    sub y1,37
    brick x0,y1,79,x1,endY,93,T_GAUZE
    pipe x0,y0,77,x0,y0,137,4,T_STEEL
    pipe x1,y0,77,x1,y0,137,4,T_STEEL
    pipe x0,y0,137,x1,y0,137,4,T_ENAMEL
    pipe x0,y1,76,x0,y1,359,3,T_PIPE
    pipe x1,y1,76,x1,y1,359,3,T_PIPE
    pipe x0,y1,340,x1,y1,340,6,T_RUST
    pipe ebx,y1,339,ebx,y1,241,1,T_GOLD
    pipe ebx,y1,240,ebx,y1,195,9,T_PANE
    pipe ebx,y1,198,ebx,y1,185,4,T_RED
    ret
BathCot endp

MakeTherapy proc uses ebx
    invoke Hull,480,T_MOSAIC,T_FLOOR
    invoke Partition,-1110,882,-1030,3520
    invoke Partition,1020,882,1100,1500
    invoke Partition,1020,2190,1100,3530
    invoke Partition,-1030,882,1020,940
    invoke Partition,-1030,3461,1020,3530
    invoke LightBox,0,880,T_PRINT+2,T_THERAPY,1
    invoke Notice,0,878,331,1,T_THERAPY,0
    invoke Notice,-661,879,153,1,T_THERAPY,2
    invoke Notice,636,879,153,1,T_THERAPY,4
    plate 818,879,101,100,0,142,T_POSTER,0,0
    pipe -2190,710,381,2158,710,381,15,T_ENAMEL
    pipe -2190,733,393,2158,733,393,8,T_RUST
    cable -773,722,383,183
    lightBar 0,358,339
    lightBar -1096,481,375
    invoke BathCot,-2064,239
    invoke BathCot,-1295,947
    invoke BathCot,-1280,3028
    invoke BathCot,2042,2734
    invoke BathCot,1313,2245
    invoke FlashStand,-1690,2000,1,2
    invoke FlashStand,-1690,4172,1,3
    invoke FlashStand,1670,535,-1,4
    invoke MirrorWall
    ; A suspended rail links the three flash units.
    pipe -1939,585,401,-1939,4443,401,12,T_RUST
    pipe -1326,592,399,-1326,4227,399,12,T_ENAMEL
    pipe -1939,3864,401,1997,3864,401,12,T_ENAMEL
    pipe 1965,153,401,1965,4104,401,13,T_PIPE
    pipe 1430,184,396,1430,3965,396,10,T_RUST
    mov ebx,941
    .repeat
        pipe -1939,ebx,401,-1326,ebx,401,6,T_PIPE,5
        pipe 1430,ebx,401,1965,ebx,401,6,T_PIPE,5
        add ebx,232
    .until ebx >= 3940
    invoke Notice,0,3534,181,-1,T_THERAPY,7
    invoke Notice,1899,4496,212,1,T_THERAPY,4
    ring 531,4479,168
    lightBar -1441,1204,327
    lamp -1592,3015,237,853,86,145,192
    lamp -883,3967,181,734,157,122,186
    alarm -348,3701,260
    lightBar 247,4093,356
    lamp 1366,4080,209,702,93,191,173
    lamp 1671,3224,294,789,146,69,81
    lamp 1861,1713,236,887,103,170,213
    lamp 961,633,270,677,151,76,151
    ; The observation annexe. Heated tubs at the foot of the ward.
    invoke BathCot,-761,1261
    invoke BathCot,-761,1721
    invoke BathCot,-761,2181
    invoke BathCot,-761,2641
    invoke BathCot,-761,3101
    brick -520,971,0,-466,3371,58,T_VITREOUS,3
    pipe -498,980,110,-498,3370,110,5,T_STEEL
    pipe -498,980,57,-498,980,110,5,T_STEEL
    pipe -498,3370,57,-498,3370,110,5,T_STEEL
    brick -242,1848,0,270,2234,132,T_MOSAIC,3
    brick -245,1844,132,278,2238,148,T_GOLD
    brick -54,1844,147,77,1890,275,T_PIPE,3
    plate -44,1842,153,110,0,110,T_CLOCK,0,0
    invoke Hatch,510,3350,T_THERAPY,5
    lamp 608,1964,193,610,231,157,143
    invoke SafetyLight,247,2751
    lightBar -643,2108,421
    alarm -287,1118,238
    ret
MakeTherapy endp

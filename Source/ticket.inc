; The old ticket hall. Two queue lanes double back under the pay window.
; Both barriers remain in view of the same booth. Neither takes a coin
; until the stamped clock agrees with the last call from lane 17.
T_TILL equ T_DIRECTORY+7
.data
cashJobs dd 0,878,249,0, 0,2140,299,1, -1620,4355,266,2, 1620,4355,266,3
.code

CoinGate proc uses ebx esi edi,px:sdword,sideID:dword
    local x0:sdword,x1:sdword,inner:sdword,outer:sdword
    mov ebx,px
    lea eax,[ebx-255]
    mov x0,eax
    lea eax,[ebx+255]
    mov x1,eax
    lea eax,[ebx-126]
    mov inner,eax
    lea eax,[ebx+126]
    mov outer,eax
    brick x0,4355,0,x1,4488,369,T_VITREOUS,3
    brick inner,4272,0,outer,4355,11,T_BORDER,3
    brick inner,4344,8,outer,4356,315,T_INK
    brick inner,4340,202,outer,4344,307,T_FERRIC
    add inner,8
    sub outer,8
    brick inner,4336,209,outer,4341,270,T_LOCKER
    invoke Notice,ebx,4333,224,1,T_TILL,sideID
    brick inner,4336,10,outer,4340,57,T_GRATE
    ; Three arms pivot from the cast hub on the left jamb.
    mov edi,inner
    sub edi,23
    lea esi,[edi-34]
    brick esi,4299,0,edi,4360,171,T_PIPE,3
    lea eax,[edi-17]
    pipe eax,4356,114,eax,4282,114,17,T_STEEL,10
    lea eax,[edi-17]
    lea edx,[ebx+91]
    pipe eax,4284,114,edx,4284,114,6,T_GOLD
    lea eax,[edi-17]
    lea edx,[ebx+6]
    pipe eax,4284,114,edx,4334,39,5,T_ENAMEL
    lea eax,[edi-17]
    lea edx,[ebx+21]
    pipe eax,4284,114,edx,4346,173,5,T_STEEL
    lea esi,[ebx+117]
    lea edi,[ebx+180]
    brick esi,4272,0,edi,4373,169,T_FERRIC,3
    brick esi,4266,131,edi,4272,167,T_GOLD
    add esi,8
    sub edi,8
    brick esi,4264,147,edi,4266,153,T_INK
    sub inner,11
    add outer,11
    brick inner,4288,314,outer,4368,329,T_STEEL
    brick inner,4301,309,outer,4344,314,T_LAMP
    lamp ebx,4190,228,536,177,183,165,14
    ret
CoinGate endp

MakeTicketHall proc uses ebx esi edi
    invoke Hull,539,T_VITREOUS,T_MOSAIC
    invoke LightBox,0,878,T_PRINT+7,T_TILL,0
    invoke Partition,-1110,2140,1110,2224
    invoke Partition,-309,2224,309,2750
    invoke Partition,-2200,2794,-1020,2873
    invoke Partition,1020,2794,2200,2873
    invoke Partition,-910,3500,910,3586
    invoke Notice,-607,2138,177,1,T_TILL,4
    invoke Notice,607,2138,177,1,T_TILL,5
    invoke Notice,0,3499,176,1,T_TILL,7
    invoke Notice,0,3588,151,-1,T_TILL,7
    invoke Notice,-1412,2792,151,1,T_TILL,2
    invoke Notice,1412,2792,151,1,T_TILL,3
    invoke Notice,0,4499,181,1,T_TILL,6
    invoke CoinGate,-1620,2
    invoke CoinGate,1620,3
    ; Left luggage under the high windows. One door has sprung open.
    mov ebx,-1937
    .repeat
        lea eax,[ebx+435]
        brick ebx,854,0,eax,1024,268,T_LOCKER,3
        mov esi,ebx
        .repeat
            lea eax,[esi+92]
            brick esi,846,12,eax,854,258,T_FERRIC
            lea eax,[esi+10]
            lea edx,[esi+83]
            brick eax,837,173,edx,847,219,T_GRATE
            lea eax,[esi+61]
            lea edx,[esi+87]
            brick eax,829,92,edx,847,112,T_GOLD
            add esi,110
            mov eax,esi
            sub eax,ebx
        .until eax >= 435
        add ebx,3439
    .until sdword ptr ebx >= 1900
    invoke Quad,1612,842,12,56,-80,0,0,0,245,T_VITREOUS
    ; The digits on the public face and the moving hand use the same zero.
    brick -175,2050,0,175,2140,29,T_FERRIC,3
    brick -168,2103,0,168,2141,337,T_WOOD,3
    brick -143,2091,33,143,2105,314,T_PIPE
    plate -128,2088,44,256,0,256,T_DIAL,0,0
    invoke Notice,0,2090,319,1,T_TILL,1
    brick -146,2064,367,146,2139,379,T_INK
    brick -138,2070,361,138,2092,367,T_LAMP
    lamp 0,1954,265,448,158,131,91
    lamp -668,1980,243,613,159,99,62
    lamp 668,1980,243,613,54,151,151
    ; The bays face each other across an old brass queue rail.
    mov esi,1030
    .repeat
        mov ebx,-2096
        .repeat
            pipe ebx,esi,0,ebx,esi,146,9,T_ENAMEL
            pipe ebx,esi,139,ebx,esi,151,13,T_GOLD
            add ebx,4192
        .until sdword ptr ebx > 2100
        add esi,336
    .until esi > 2740
    pipe -2096,1028,92,-2096,2788,92,6,T_GOLD
    pipe 2096,1028,92,2096,2788,92,6,T_GOLD
    mov ebx,246
    .repeat
        lea eax,[ebx+33]
        brick -2200,ebx,427,2200,eax,472,T_PIPE
        lea eax,[ebx+52]
        lea edx,[ebx+223]
        invoke Quad,-846,edx,536,1692,0,0,0,-171,0,T_PANE
        add ebx,523
    .until ebx > 4262
    lightBar -1009,423,339
    lightBar 1178,573,353
    lightBar -718,1392,384
    lightBar 718,1392,384
    lightBar 0,3088,383
    lightBar 1425,3588,359
    lightBar -1425,3588,359
    lamp 0,4155,215,795,138,139,161
    lamp -1477,2616,246,696,246,104,51
    lamp 1477,2616,246,696,72,177,193
    ring 571,3457,126
    ring -571,3457,126
    ret
MakeTicketHall endp

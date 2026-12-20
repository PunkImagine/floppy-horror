; The evacuation plan is drawn from the actual blocking geometry.
.data
mapScale real4 13.0
planInks dd 0e15c42h,0ffc06eh,64d6cdh,0d89cdbh,0f0efbdh,0a4b361h,0fea68bh
planLabel db "LAGEPLAN",0
youLabel db "DEIN STANDORT",0
keyA db "UMKLEIDE",0
keyB db "DUSCHEN",0
keyC db "FILTER",0
outLabel db "AUSGANG",0
panelText db "E HALTEN   VENTIL",0
panelQuiet db "STRG   SCHLEICHEN",0
panelRun db "SHIFT  RENNEN",0
panelWarn db "LEER   PFEIFE",0
coverLabel db "Q   VERSTECK",0
panelClose db "DAS SPIEL L",91,"UFT WEITER",0
.data?
planX dd ?
planY dd ?
.code

OnPlan proc
    divss xmm0,mapScale
    divss xmm1,mapScale
    cvtss2si eax,xmm0
    cvtss2si edx,xmm1
    add eax,344
    neg edx
    add edx,450
    ret
OnPlan endp

EvacuationPlan proc uses ebx esi edi
    local xPos:dword,yPos:dword,wSpan:dword,hSpan:dword
    invoke DimScene,46,0
    invoke RectFill,121,37,718,465,darkInk
    invoke RectFill,123,39,714,461,blueInk
    invoke RectFill,125,41,710,457,darkInk
    invoke RectFill,143,61,402,419,blueInk
    mov esi,offset boxes
    mov ebx,numBoxes
    .while ebx
        test dword ptr [esi+B_ATTR],SOLID
        jz nextMark
        movss xmm0,real4 ptr [esi+B_MIN]
        movss xmm1,real4 ptr [esi+B_MAX+4]
        call OnPlan
        mov xPos,eax
        mov yPos,edx
        movss xmm0,real4 ptr [esi+B_MAX]
        movss xmm1,real4 ptr [esi+B_MIN+4]
        call OnPlan
        sub eax,xPos
        inc eax
        mov wSpan,eax
        sub edx,yPos
        inc edx
        mov hSpan,edx
        invoke RectFill,xPos,yPos,wSpan,hSpan,7b918bh
    nextMark:
        add esi,B_SIZE
        dec ebx
    .endw
    .if area
        .if area == 6
            ; Pool interior and the yellow line the player must reach.
            invoke RectFill,275,187,139,116,10282bh
            invoke RectFill,325,188,2,114,387678h
            invoke RectFill,362,188,2,114,387678h
            invoke RectFill,329,397,31,2,accent
        .endif
        mov esi,jobTable
        xor ebx,ebx
        .while ebx < numJobs
            cvtsi2ss xmm0,dword ptr [esi]
            cvtsi2ss xmm1,dword ptr [esi+4]
            call OnPlan
            mov ecx,[esi+12]
            mov ecx,planInks[ecx*4]
            invoke DiskFill,eax,edx,6,ecx
            add esi,16
            inc ebx
        .endw
        mov esi,refuges
        xor ebx,ebx
        .while ebx < hideCount
            cvtsi2ss xmm0,dword ptr [esi]
            cvtsi2ss xmm1,dword ptr [esi+4]
            call OnPlan
            sub eax,3
            sub edx,3
            invoke RectFill,eax,edx,7,7,ice
            add esi,8
            inc ebx
        .endw
        jmp drawPin
    .endif
    invoke RectFill,308,252,73,97,10282bh
    invoke RectFill,343,252,2,97,387678h
    invoke RectFill,333,455,23,5,vermilion
    xor ebx,ebx
    .repeat
        cvtsi2ss xmm0,valveX[ebx*4]
        cvtsi2ss xmm1,valveY[ebx*4]
        call OnPlan
        sub eax,11
        sub edx,12
        invoke Badge,ebx,eax,edx
        inc ebx
    .until ebx >= 3
    xor ebx,ebx
    .repeat
        cvtsi2ss xmm0,hatchX[ebx*4]
        cvtsi2ss xmm1,hatchY[ebx*4]
        call OnPlan
        sub eax,3
        sub edx,3
        invoke RectFill,eax,edx,7,7,ice
        inc ebx
    .until ebx >= HATCHES
drawPin:
    movss xmm0,player
    movss xmm1,player[4]
    call OnPlan
    mov planX,eax
    mov planY,edx
    invoke DiskFill,planX,planY,6,darkInk
    invoke DiskFill,planX,planY,4,cream
    loadi xmm0,10
    movaps xmm1,xmm0
    mulss xmm0,sinYaw
    mulss xmm1,cosYaw
    cvtss2si eax,xmm0
    cvtss2si edx,xmm1
    add eax,planX
    neg edx
    add edx,planY
    invoke DiskFill,eax,edx,2,cream
    invoke PrintText,offset planLabel,574,77,3,4,7,cream
    invoke RectFill,574,125,232,2,muted
    .if area
        mov esi,legendWords
        xor ebx,ebx
        mov edi,141
        .while ebx < legendSize
            invoke DiskFill,585,edi,6,planInks[ebx*4]
            lea eax,[edi-5]
            invoke PrintText,dword ptr [esi+ebx*4],610,eax,2,2,3,cream
            add edi,25
            inc ebx
        .endw
        .if hideCount
            invoke RectFill,581,326,8,8,ice
            invoke PrintText,offset coverLabel,613,326,1,1,4,ice
        .endif
        invoke PrintText,offset readKey,574,351,1,1,4,muted
        jmp legend
    .endif
    invoke Badge,0,574,150
    invoke Badge,1,574,186
    invoke Badge,2,574,222
    invoke PrintText,offset keyA,613,155,2,2,4,cream
    invoke PrintText,offset keyB,613,191,2,2,4,cream
    invoke PrintText,offset keyC,613,227,2,2,4,cream
    invoke RectFill,574,267,22,5,vermilion
    invoke PrintText,offset outLabel,613,262,2,2,4,cream
    invoke RectFill,581,326,8,8,ice
    invoke PrintText,offset coverLabel,613,326,1,1,4,ice
    invoke PrintText,offset panelText,574,351,1,1,4,muted
legend:
    invoke DiskFill,585,304,4,cream
    invoke PrintText,offset youLabel,613,298,2,2,4,cream
    invoke PrintText,offset panelQuiet,574,372,1,1,4,muted
    invoke PrintText,offset panelRun,574,393,1,1,4,muted
    invoke PrintText,offset panelWarn,574,414,1,1,4,accent
    invoke PrintText,offset panelClose,574,459,1,1,4,muted
    ret
EvacuationPlan endp

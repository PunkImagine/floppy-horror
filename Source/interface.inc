.data
startLabel db "STADTBAD OST   /   03:15",0
startHint db "DREI VENTILE. EIN AUSGANG.",0
arrowMark db ">",0
restartAction db "NEUER VERSUCH",0
retryRoom db "ABSCHNITT NEU",0
againAction db "NOCH EINMAL",0
drownedText db "ERTRUNKEN",0
wonText db "DRAUSSEN",0
lostLine db "ER HAT DEINE SCHRITTE GEH",92,"RT.",0
lostAdvice db "SCHLEICHE MIT STRG. BRICH DEN SICHTKONTAKT.",0
victoryLine db "DU GEHST. SIE BLEIBT AUF BAHN 17.",0
afterLine db "IN DEINER TASCHE LIEGT WIEDER IHRE MARKE.",0
shiftCaption db "ABL",92,"SUNG",0
shiftLine db "SIE GEHT. DU TR",91,"GST JETZT DIE PFEIFE.",0
shiftAfter db "UM 03:17 KOMMT DEIN ERSTER HILFERUF. BAHN 17.",0
metalEars db "ER H",92,"RT DURCH DIE WAND.",0
tipEars db "LICHT AUS. MIT STRG SCHLEICHEN, MIT DER PFEIFE WEGLOCKEN.",0
labelValves db "VENTILE",0
valveLetters db "A",0,"B",0,"C",0
textUse db "E HALTEN   /   VENTIL ",65," ",92,"FFNEN",0
textUnlocked db "VENTIL OFFEN",0
textLocked db "VERRIEGELT   /   DRUCK ABLASSEN",0
textLeave db "E   /   AUSGANG ",92,"FFNEN",0
textFind db 92,"FFNE A, B UND C. DANN ZUM AUSGANG.",0
textAwake db "ER KOMMT. LEERTASTE H",91,"LT IHN KURZ AUF.",0
textNext db "DRUCK SINKT. WEITER ZUM N",91,"CHSTEN VENTIL.",0
textLast db "T",93,"R FREI. ZUR",93,"CK ZUM AUSGANG!",0
hintMap db "TAB   PLAN",0
torchOn db "F    LICHT AN",0
torchOff db "F   LICHT AUS",0
stunLabel db "ER H",92,"RT NUR NOCH DEN PFIFF.",0
whistleLabel db "LEER   PFEIFE",0
coolLabel db "PFEIFE",0
statusRun db "ATEM",0
timeLabel db "ZEIT    00:00",0
.data?
endTint dd ?
.code

TextCenter proc uses esi,labelText:dword,lineY:dword,scaleX:dword,scaleY:dword,gap:dword,color:dword
    mov esi,labelText
    xor ecx,ecx
    .while byte ptr [esi+ecx]
        inc ecx
    .endw
    imul eax,scaleX,5
    add eax,gap
    imul eax,ecx
    sub eax,gap
    shr eax,1
    neg eax
    add eax,SWIDTH/2
    invoke PrintText,labelText,eax,lineY,scaleX,scaleY,gap,color
    ret
TextCenter endp

DimScene proc uses edi,gain:dword,tint:dword
    mov edi,offset frame
    movd xmm3,gain
    pshuflw xmm3,xmm3,0
    punpcklqdq xmm3,xmm3
    movd xmm4,tint
    pshufd xmm4,xmm4,0
    pxor xmm7,xmm7
    mov ecx,NPIX/4
    .repeat
        movdqa xmm0,[edi]
        movdqa xmm1,xmm0
        punpcklbw xmm0,xmm7
        punpckhbw xmm1,xmm7
        pmullw xmm0,xmm3
        pmullw xmm1,xmm3
        psrlw xmm0,7
        psrlw xmm1,7
        packuswb xmm0,xmm1
        paddusb xmm0,xmm4
        movdqa [edi],xmm0
        add edi,16
        dec ecx
    .until zero?
    ret
DimScene endp

include menu.inc
include wardhud.inc
include tidehud.inc
include slats.inc

TitleCard proc
    .if helpPage
        call Guide
        ret
    .endif
    call TitleWash
    invoke RectFill,60,67,12,12,vermilion
    invoke PrintText,offset startLabel,86,66,2,2,4,cream
    invoke LogoLine,offset lineTop,109,cream
    invoke LogoLine,offset lineBase,209,vermilion
    call Distress
    invoke PrintText,offset startHint,62,326,2,2,4,muted
    invoke MenuTab,0,offset menuStart,369
    invoke MenuTab,1,offset menuHelp,407
    invoke MenuTab,2,offset menuExit,445
    invoke PrintText,offset menuKeys,61,502,1,1,3,cream
    ret
TitleCard endp

FormatTime proc
    mov eax,playTicks
    xor edx,edx
    mov ecx,60
    div ecx
    xor edx,edx
    div ecx
    push edx
    cmp eax,99
    jbe timeOK
    mov eax,99
timeOK:
    mov ecx,10
    xor edx,edx
    div ecx
    add al,'0'
    add dl,'0'
    mov timeLabel[8],al
    mov timeLabel[9],dl
    pop eax
    xor edx,edx
    div ecx
    add al,'0'
    add dl,'0'
    mov timeLabel[11],al
    mov timeLabel[12],dl
    ret
FormatTime endp

EndCard proc
    call FormatTime
    .if gameState == DROWNED
        invoke DimScene,32,1a0204h
        call TitleWash
        invoke PrintText,offset drownedText,59,172,10,12,10,vermilion
        .if lossReason == 1
            invoke PrintText,offset leftDoor,62,286,2,2,3,cream
            invoke PrintText,offset tipCover,62,321,1,2,3,muted
        .elseif lossReason == 2
            invoke PrintText,offset footFall,62,286,2,2,3,cream
            invoke PrintText,offset tipRun,62,321,1,2,3,muted
        .elseif lossReason == 6
            invoke PrintText,offset waveWords,62,286,2,2,3,cream
            invoke PrintText,offset waveTip,62,321,1,2,3,muted
        .elseif lossReason == 5
            invoke PrintText,offset wardDeath,62,286,2,2,3,cream
            invoke PrintText,offset wardTip,62,321,1,2,3,muted
        .elseif lossReason == 4
            invoke PrintText,offset metalEars,62,285,2,2,3,cream
            invoke PrintText,offset tipEars,62,321,1,2,3,muted
        .elseif lossReason == 3
            invoke PrintText,offset beacon,62,286,2,2,3,cream
            invoke PrintText,offset tipDark,62,321,1,2,3,muted
        .else
            invoke PrintText,offset lostLine,62,286,2,2,3,cream
            invoke PrintText,offset lostAdvice,62,321,1,2,3,muted
        .endif
        .if area
            invoke MenuTab,0,offset retryRoom,393
        .else
            invoke MenuTab,0,offset restartAction,393
        .endif
    .else
        invoke DimScene,116,02090ah
        call TitleWash
        .if nightShift
            invoke PrintText,offset shiftCaption,59,172,10,12,10,vermilion
            invoke PrintText,offset shiftLine,62,286,2,2,3,cream
            invoke PrintText,offset shiftAfter,62,321,1,2,3,muted
        .else
            invoke PrintText,offset wonText,59,172,10,12,10,cream
            invoke PrintText,offset victoryLine,62,286,2,2,3,cream
            invoke PrintText,offset afterLine,62,321,1,2,3,muted
        .endif
        invoke MenuTab,0,offset againAction,393
    .endif
    invoke PrintText,offset startLabel,61,72,2,2,4,muted
    invoke RectFill,61,113,519,2,accent
    invoke PrintText,offset timeLabel,62,137,2,2,3,accent
    invoke MenuTab,1,offset menuExit,431
    invoke PrintText,offset menuAgain,61,491,1,1,3,cream
    ret
EndCard endp

Badge proc uses ebx esi,idx:dword,px:dword,py:dword
    mov ecx,idx
    mov ebx,darkInk
    mov esi,accent
    bt valveMask,ecx
    jnc pending
    mov ebx,ice
    mov esi,darkInk
pending:
    invoke RectFill,px,py,22,24,esi
    inc px
    inc py
    invoke RectFill,px,py,20,22,ebx
    add px,5
    add py,4
    mov eax,idx
    lea eax,valveLetters[eax*2]
    invoke PrintText,eax,px,py,2,2,0,esi
    ret
Badge endp

include workhud.inc

PlayHUD proc
    .if hiddenIn
        call Slats
        ret
    .endif
    .if scareTicks && !crank
        ret
    .endif
    .if area
        call WorkLabel
    .else
        invoke RectFill,20,19,174,37,darkInk
        invoke PrintText,offset labelValves,31,34,1,1,4,cream
        invoke Badge,0,104,25
        invoke Badge,1,134,25
        invoke Badge,2,164,25
    .endif
    invoke RectFill,844,19,96,24,darkInk
    invoke PrintText,offset hintMap,853,28,1,1,3,muted
    invoke RectFill,825,47,115,23,darkInk
    .if torch && !hiddenIn
        invoke PrintText,offset torchOn,837,55,1,1,2,accent
    .else
        invoke PrintText,offset torchOff,837,55,1,1,2,ice
    .endif
    .if hunterState
        invoke RectFill,790,494,150,26,darkInk
        .if whistleDelay
            invoke PrintText,offset coolLabel,800,504,1,1,2,muted
            invoke RectFill,853,505,75,4,blueInk
            mov eax,WHISTLE_WAIT
            sub eax,whistleDelay
            shr eax,4
            invoke RectFill,853,505,eax,4,accent
        .else
            invoke PrintText,offset whistleLabel,802,504,1,1,5,accent
        .endif
    .endif
    .if stamina < 300
        invoke RectFill,22,499,209,19,darkInk
        invoke PrintText,offset statusRun,30,505,1,1,2,muted
        invoke RectFill,67,506,150,4,blueInk
        mov eax,stamina
        shr eax,1
        invoke RectFill,67,506,eax,4,ice
    .endif
    .if area
        call WorkHintLine
    .elseif nearValve != -1
        invoke RectFill,252,425,456,48,darkInk
        mov ecx,nearValve
        .if ecx == 3
            .if valveCount == 3
                invoke TextCenter,offset textLeave,442,2,2,3,accent
            .else
                invoke TextCenter,offset textLocked,442,2,2,3,cream
            .endif
        .else
            bt valveMask,ecx
            jnc needsOpening
            invoke TextCenter,offset textUnlocked,442,2,2,3,ice
            jmp hudDone
        needsOpening:
            add cl,'A'
            mov textUse[22],cl
            invoke TextCenter,offset textUse,437,2,2,3,cream
            invoke RectFill,279,460,402,4,blueInk
            imul eax,crank,402
            mov ecx,VALVE_TIME
            xor edx,edx
            div ecx
            invoke RectFill,279,460,eax,4,accent
        .endif
    .elseif coverDoor
        call CoverHint
    .elseif hintTicks
        invoke RectFill,194,449,572,38,darkInk
        .if cue == 1
            invoke TextCenter,offset textFind,461,2,2,3,cream
        .elseif cue == 2
            invoke TextCenter,offset textAwake,461,2,2,3,vermilion
        .elseif cue == 5
            invoke TextCenter,offset stunLabel,461,2,2,3,cream
        .elseif cue == 4
            invoke TextCenter,offset textLast,461,2,2,3,accent
        .else
            invoke TextCenter,offset textNext,461,2,2,3,ice
        .endif
    .endif
hudDone:
    ret
PlayHUD endp

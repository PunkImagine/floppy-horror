; The room name and objective stay visible after the first cue.
.data
office db "FUNDB",93,"RO",0
toTray db "ZUM ROTLICHT",0
toBox db "FINDE DEIN FACH",0
toGate db "ZUM DIENSTGANG",0
oneLeft db "DAS DREHKREUZ Z",91,"HLT NOCH EINEN BADEGAST.",0
bleach db "F   /   LAMPE AUS. DAS PAPIER BLEICHT.",0
expose db "E HALTEN   /   IM ROTLICHT ENTWICKELN",0
showPhoto db "E HALTEN   /   ABZUG BETRACHTEN",0
noPaper db "ERST DEN ABZUG IM ROTLICHT ENTWICKELN.",0
tryBox db "E   /   FACH ",92,"FFNEN",0
noKey db "DER SCHL",93,"SSEL FEHLT.",0
tryDoor db "E   /   DIENSTGANG AUFSCHLIESSEN",0
foundKey db "SCHL",93,"SSEL GENOMMEN. ZUM DIENSTGANG.",0
wrongBox db "NUR NASSE HAARE. FALSCHES FACH.",0
trayKey db "DUNKELKAMMER",0
boxKey db "AUSGABE",0
gateKey db "DIENSTGANG",0
readKey db "E    BENUTZEN",0
officeLegend dd offset trayKey,offset boxKey,offset gateKey
signalLegend dd offset relayKey,offset horn1Key,offset horn2Key,offset horn3Key,offset therapyKey
relayKey db "SCHALTFOLGE",0
horn1Key db "WEST",0
horn2Key db "OST",0
horn3Key db "NORD",0
therapyKey db "BEWEGUNGSBAD",0
relayTitle db "RUFANLAGE",0
toBoard db "ZUM SCHALTBILD",0
toWest db "WECKRUF",0
toEast db "ANTWORT",0
toNorth db "R",93,"CKRUF",0
toBath db "BEWEGUNGSBAD",0
readRelay db "E HALTEN   /   SCHALTPLAN LESEN",0
deadLine db "DIE LEITUNG IST TOT. LIES DEN PLAN.",0
callLine db "LEERTASTE   /   EINMAL INS HORN PFEIFEN",0
liveLine db "DIE LEITUNG IST OFFEN.",0
offLine db "FALSCHE REIHENFOLGE. DER PLAN HILFT.",0
listenTip db "ER H",92,"RT DICH. LICHT AUS. STRG SCHLEICHEN.",0
callNext db "ES HAT JEMAND ABGENOMMEN.",0
callGate db "DREI H",92,"RNER ",92,"FFNEN DIE SCHLEUSE.",0
toTherapy db "E   /   INS BEWEGUNGSBAD",0
relayIntro db "DIE LEITUNG ZUM BECKEN IST UNTERBROCHEN.",0
findChart db "DER SCHALTPLAN H",91,"NGT LINKS VOM EINGANG.",0
.code

include powerhud.inc
include rescuehud.inc
include filehud.inc
include cashhud.inc

WorkLabel proc uses ebx esi
    mov esi,offset office
    .if area == 8
        call CashLabel
        jmp drawLabel
    .elseif area == 7
        call FileLabel
        jmp drawLabel
    .elseif area == 6
        call RescueLabel
        jmp drawLabel
    .elseif area == 5
        call TideLabel
        jmp drawLabel
    .elseif area == 4
        call PowerLabel
        jmp drawLabel
    .elseif area == 3
        call WardLabel
        jmp drawLabel
    .elseif area == 2
        mov esi,offset relayTitle
        mov ebx,offset toBoard
        .if jobFlags == 15
            mov ebx,offset toBath
        .elseif jobFlags == 7
            mov ebx,offset toNorth
        .elseif jobFlags == 3
            mov ebx,offset toEast
        .elseif jobFlags
            mov ebx,offset toWest
        .endif
        jmp drawLabel
    .endif
    mov ebx,offset toTray
    .if jobFlags & 2
        mov ebx,offset toGate
    .elseif jobFlags & 1
        mov ebx,offset toBox
    .endif
drawLabel:
    invoke RectFill,20,19,218,44,darkInk
    invoke RectFill,20,19,4,44,vermilion
    invoke PrintText,esi,34,26,2,2,3,cream
    invoke PrintText,ebx,35,48,1,1,4,accent
    ret
WorkLabel endp

WorkHintLine proc uses ebx
    .if coverDoor
        call CoverHint
        ret
    .endif
    .if area == 8
        call CashHint
        test ebx,ebx
        jnz drawHint
        ret
    .elseif area == 7
        call FileHint
        test ebx,ebx
        jnz drawHint
        ret
    .elseif area == 6
        call RescueHint
        test ebx,ebx
        jnz drawHint
        ret
    .elseif area == 5
        call TideHint
        test ebx,ebx
        jnz drawHint
        ret
    .elseif area == 4
        call PowerHint
        test ebx,ebx
        jnz drawHint
        ret
    .elseif area == 3
        call WardHint
        test ebx,ebx
        jnz drawHint
        ret
    .elseif area == 2
        .if workDelay && workHint == 2
            mov ebx,offset offLine
        .elseif !station
            mov ebx,offset readRelay
        .elseif station == 4
            mov ebx,offset callGate
            .if jobFlags == 15
                mov ebx,offset toTherapy
            .endif
        .elseif workDelay
            mov ebx,offset callNext
            .if jobFlags == 3
                mov ebx,offset listenTip
            .endif
        .elseif station != -1
            mov ebx,offset deadLine
            .if jobFlags
                mov ebx,offset liveLine
                mov ecx,station
                bt jobFlags,ecx
                jc drawHint
                mov ebx,offset callLine
            .endif
        .elseif areaTime < 245
            mov ebx,offset relayIntro
        .elseif areaTime < 480 && !jobFlags
            mov ebx,offset findChart
        .else
            ret
        .endif
        jmp drawHint
    .endif
    .if workDelay && workHint == 2
        mov ebx,offset wrongBox
    .elseif !station
        mov ebx,offset expose
        .if jobFlags & 1
            mov ebx,offset showPhoto
        .elseif torch
            mov ebx,offset bleach
        .endif
    .elseif station == 4
        mov ebx,offset noKey
        .if jobFlags & 2
            mov ebx,offset tryDoor
        .endif
    .elseif workDelay || station != -1
        mov ebx,offset noPaper
        .if jobFlags & 2
            mov ebx,offset foundKey
        .elseif jobFlags & 1
            mov ebx,offset tryBox
        .endif
    .elseif areaTime < 315
        mov ebx,offset oneLeft
    .else
        ret
    .endif
drawHint:
    invoke RectFill,163,449,634,38,darkInk
    invoke TextCenter,ebx,461,2,2,3,cream
    ret
WorkHintLine endp

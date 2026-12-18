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
.code

WorkLabel proc uses ebx
    mov ebx,offset toTray
    .if jobFlags & 2
        mov ebx,offset toGate
    .elseif jobFlags & 1
        mov ebx,offset toBox
    .endif
    invoke RectFill,20,19,194,44,darkInk
    invoke RectFill,20,19,4,44,vermilion
    invoke PrintText,offset office,34,26,2,2,3,cream
    invoke PrintText,ebx,35,48,1,1,4,accent
    ret
WorkLabel endp

WorkHintLine proc uses ebx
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
    invoke RectFill,163,449,634,38,darkInk
    invoke TextCenter,ebx,461,2,2,3,cream
    ret
WorkHintLine endp

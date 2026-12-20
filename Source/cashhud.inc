.data
cashLegend dd offset cashSlip,offset cashClock,offset cashMe,offset cashHer,offset watchKey
cashSlip db "AUSGABE",0
cashClock db "STECHUHR",0
cashMe db "ICH GEHE",0
cashHer db "SIE GEHT",0
watchKey db "WACHBILD",0
toWatch db "ZUM WACHBILD",0
examine db "E HALTEN   /   DIE STREIFEN ZUSAMMENSETZEN",0
findWatch db "ERST DAS WACHBILD AN DER TRENNWAND RICHTEN.",0
bands db "A D   STREIFEN W",91,"HLEN      W S   VERSCHIEBEN      E LOSLASSEN   ZUR",93,"CK",0
indexLine db "BRINGE DIE ROTE LINIE AUF DIE H",92,"HE DER PFEILE.",0
whichGate db "WEM GIBST DU DIE 17?",0
atCash db "E HALTEN   /   DIE LETZTE KARTE ANSEHEN",0
hourLine db "DIE UHR MUSS DEN LETZTEN HILFERUF ZEIGEN.",0
wantCopy db "LIES ZUERST DIE KARTE AM EINGANG.",0
setTime db "MIT DER MAUS AUF DIE MINUTE DES RUFS ZIELEN",0
stampAt db "E   /   LETZTER RUF   03:00",0
tryAgain db "DIE AKTE SAGT 03:17. VERSUCH ES NOCH MAL.",0
payFirst db "ERST DIE STECHUHR STELLEN.",0
payLeft db "E   /   ICH GEHE. SIE BLEIBT.",0
payRight db "E   /   SIE GEHT. ICH BLEIBE.",0
counterLine db "ZWEI NAMEN. EINE MARKE.",0
.code

Misregistered proc uses ebx esi edi
    xor ebx,ebx
    .repeat
        movzx eax,stripRow[ebx]
        imul edx,ebx,PLATE_W/4
        invoke PlateSection,offset sheetPixels+8*PLATE_SIZE*4,edx,PLATE_W/4,eax
        inc ebx
    .until ebx == 4
    ; Fixed alignment marks on the frame, never on a moving strip.
    xor ebx,ebx
    .repeat
        lea eax,[ebx+76]
        lea edx,[ebx+207]
        mov edi,19
        sub edi,ebx
        sub edi,ebx
        invoke RectFill,eax,edx,2,edi,accent
        mov eax,882
        sub eax,ebx
        lea edx,[ebx+207]
        invoke RectFill,eax,edx,2,edi,accent
        inc ebx
    .until ebx == 10
    invoke RectFill,0,0,960,27,darkInk
    invoke TextCenter,offset indexLine,10,1,1,3,cream
    invoke RectFill,0,511,960,29,darkInk
    invoke TextCenter,offset bands,523,1,1,4,cream
    xor ebx,ebx
    .repeat
        mov esi,muted
        .if !stripRow[ebx]
            mov esi,ice
        .endif
        imul edi,ebx,192
        add edi,96
        lea eax,[edi+4]
        invoke RectFill,eax,505,184,6,esi
        .if stripChoice == ebx
            invoke RectFill,edi,25,192,6,accent
            invoke RectFill,edi,31,3,474,accent
            add edi,189
            invoke RectFill,edi,31,3,474,accent
        .endif
        inc ebx
    .until ebx == 4
    ret
Misregistered endp

CashLabel proc
    mov esi,offset cashKey
    mov ebx,offset cashSlip
    .if jobFlags == 7
        mov ebx,offset whichGate
    .elseif jobFlags == 3
        mov ebx,offset toWatch
    .elseif jobFlags
        mov ebx,offset cashClock
    .endif
    ret
CashLabel endp

CashHint proc
    xor ebx,ebx
    .if !station
        mov ebx,offset atCash
    .elseif station == 1
        .if !jobFlags
            mov ebx,offset wantCopy
        .elseif jobFlags == 1
            ; Sight and confirmation share the same 3D ray as the hand.
            invoke DiskFill,480,270,5,darkInk
            invoke DiskFill,480,270,3,cream
            mov ebx,offset setTime
            .if onClock
                mov eax,minute
                xor edx,edx
                mov ecx,10
                div ecx
                add al,48
                add dl,48
                mov stampAt[25],al
                mov stampAt[26],dl
                mov ebx,offset stampAt
            .endif
            .if workHint == 2 && workDelay
                invoke RectFill,210,387,540,37,darkInk
                invoke TextCenter,offset tryAgain,399,2,2,3,accent
            .endif
        .else
            mov ebx,offset whichGate
        .endif
    .elseif station == 4
        mov ebx,offset payFirst
        .if jobFlags == 3
            mov ebx,offset examine
        .elseif jobFlags == 7
            mov ebx,offset showPhoto
        .endif
    .elseif station != -1
        mov ebx,offset payFirst
        .if jobFlags == 3
            mov ebx,offset findWatch
        .elseif jobFlags == 7
            mov ebx,offset payLeft
            .if station == 3
                mov ebx,offset payRight
            .endif
        .endif
    .elseif jobFlags == 3
        mov ebx,offset findWatch
    .elseif areaTime < 234 || (jobFlags == 7 && workDelay)
        mov ebx,offset counterLine
    .elseif jobFlags == 1
        mov ebx,offset hourLine
    .endif
    ret
CashHint endp

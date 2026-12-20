.data
cashLegend dd offset cashSlip,offset cashClock,offset cashMe,offset cashHer
cashSlip db "AUSGABE",0
cashClock db "STECHUHR",0
cashMe db "ICH GEHE",0
cashHer db "SIE GEHT",0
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

CashLabel proc
    mov esi,offset cashKey
    mov ebx,offset cashSlip
    .if jobFlags == 3
        mov ebx,offset whichGate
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
    .elseif station != -1
        mov ebx,offset payFirst
        .if jobFlags == 3
            mov ebx,offset payLeft
            .if station == 3
                mov ebx,offset payRight
            .endif
        .endif
    .elseif areaTime < 234 || (jobFlags == 3 && workDelay)
        mov ebx,offset counterLine
    .elseif jobFlags == 1
        mov ebx,offset hourLine
    .endif
    ret
CashHint endp

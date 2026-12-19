.data
wardLegend dd offset coatKey,offset markA,offset markB,offset markC,offset powerHall
wardTitle db "BEWEGUNGSBAD",0
coatKey db "PATIENTENBLATT",0
markA db "A    DIREKT",0
markB db "B    SPIEGEL",0
markC db "C    DIREKT",0
powerHall db "MASCHINENHAUS",0
getBed db "E HALTEN   /   PATIENTENBLATT LESEN",0
bedFirst db "ERST DAS BLATT AN DER STIRNWAND LESEN.",0
standOn db "AUF DIE MARKE. F   /   LICHT AN.",0
mirrorShot db "LEUCHTE IM SPIEGEL AUF SIE.",0
turnShot db "SIE KOMMT. LEUCHTE SIE DIREKT AN.",0
shutterLine db "E   /   JETZT AUSL",92,"SEN!",0
heldStill db "DEIN LICHT H",91,"LT SIE FEST.",0
darkLine db "IM DUNKELN HOLT SIE DICH.",0
shutterGood db "BELICHTET. WEITER!",0
wrongStand db "DIESE MARKE IST NICHT AN DER REIHE.",0
darkStand db "DREI BLITZE SCHALTEN DIE T",93,"R FREI.",0
plateSet db "E   /   ZUM MASCHINENHAUS",0
wardDeath db "DU HAST SIE AUS DEM BLICK VERLOREN.",0
wardTip db "LEUCHTE IHR INS GESICHT. BEI B STEHT SIE HINTER DIR.",0
.code

WardLabel proc
    mov esi,offset wardTitle
    mov ebx,offset coatKey
    .if jobFlags == 15
        mov ebx,offset powerHall
    .elseif jobFlags == 7
        mov ebx,offset markC
    .elseif jobFlags == 3
        mov ebx,offset markB
    .elseif jobFlags
        mov ebx,offset markA
    .endif
    ret
WardLabel endp

WardHint proc
    .if !station
        mov ebx,offset getBed
    .elseif station == 4
        mov ebx,offset darkStand
        .if jobFlags == 15
            mov ebx,offset plateSet
        .endif
    .elseif workDelay && workHint == 1
        mov ebx,offset shutterGood
    .elseif !jobFlags
        mov ebx,offset bedFirst
    .elseif station >= 1 && station <= 3
        mov ecx,station
        bt jobFlags,ecx
        jc moveOn
        mov ebx,offset wrongStand
        dec ecx
        bt jobFlags,ecx
        jnc found
        mov ebx,offset standOn
        .if torch
            .if (station == 2 && heldGaze == 2) || (station != 2 && heldGaze == 1)
                mov ebx,offset shutterLine
            .elseif station == 2
                mov ebx,offset mirrorShot
            .else
                mov ebx,offset turnShot
            .endif
        .endif
    .elseif heldGaze
        mov ebx,offset heldStill
    .elseif !torch && hunterDistance < 830
        mov ebx,offset darkLine
    .else
    moveOn:
        xor ebx,ebx
    .endif
found:
    ret
WardHint endp

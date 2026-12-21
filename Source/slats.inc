; Close foreground slats retain a direct view into the room outside.
.data
doorLabel db "Q   IN DEN SPIND",0
curtainLabel db "Q   HINTER DEN VORHANG",0
pipeLabel db "Q   HINTER DIE ROHRE",0
insideLabel db "VERBORGEN    /    Q   HERAUS",0
riskLabel db "ER HAT DICH GESEHEN!   Q   RAUS!",0
leftDoor db "ER SAH DICH HINEINGEHEN.",0
footFall db "ER HAT DICH EINGEHOLT.",0
beacon db "ER HAT DEIN LICHT GESEHEN.",0
tipCover db "VERSTECKE DICH ERST AUSSER SICHT. MIT Q WIEDER RAUS.",0
tipRun db "BRICH DIE SICHTLINIE. GEH MIT STRG LEISE WEITER.",0
tipDark db "DR",93,"CKE F. IM DUNKELN SIEHT ER DICH ERST AUS DER N",91,"HE.",0
.code
Slats proc uses ebx esi edi
    ; Eyes adjust to the light through the slits. This changes neither
    ; the torch nor the attendant's view of the swimmer entering cover.
    mov eax,coverTime
    .if eax > 92
        mov eax,92
    .endif
    add eax,104
    invoke DimScene,eax,020409h
    .if hiddenIn > 3
        invoke RectFill,211,444,538,44,darkInk
        jmp coverStatus
    .endif
    invoke RectFill,0,0,960,126,050808h
    invoke RectFill,0,414,960,126,040707h
    invoke RectFill,0,126,138,288,070d0dh
    invoke RectFill,822,126,138,288,070d0dh
    mov ebx,126
    .repeat
        invoke RectFill,138,ebx,684,3,354540h
        lea eax,[ebx+3]
        invoke RectFill,138,eax,684,16,101d1eh
        lea eax,[ebx+19]
        invoke RectFill,138,eax,684,6,040707h
        add ebx,72
    .until ebx >= 414
    invoke RectFill,143,414,674,3,3e4d44h
    invoke RectFill,128,104,3,329,253633h
    invoke RectFill,829,104,3,329,253633h
    mov esi,107
    .repeat
        invoke DiskFill,104,esi,6,263532h
        invoke DiskFill,856,esi,6,263532h
        invoke RectFill,100,esi,8,2,050909h
        invoke RectFill,852,esi,8,2,050909h
        add esi,321
    .until esi > 428
coverStatus:
    .if coverSeen
        invoke TextCenter,offset riskLabel,458,2,2,4,vermilion
    .else
        invoke TextCenter,offset insideLabel,458,2,2,4,ice
    .endif
    ret
Slats endp

CoverHint proc
    invoke RectFill,269,428,422,44,darkInk
    .if coverDoor <= 3
        invoke TextCenter,offset doorLabel,443,2,2,4,ice
    .elseif coverDoor <= 7
        invoke TextCenter,offset curtainLabel,443,2,2,4,ice
    .else
        invoke TextCenter,offset pipeLabel,443,2,2,4,ice
    .endif
    ret
CoverHint endp

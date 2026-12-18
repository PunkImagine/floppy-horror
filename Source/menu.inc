; Printed enamel tabs follow the selection in the start and ending menus.
.data
menuStart db "SPIELEN",0
menuHelp db "STEUERUNG",0
menuExit db "BEENDEN",0
menuKeys db "WASD / PFEILE   AUSWAHL     ENTER   OK     ESC   ENDE",0
menuAgain db "WASD / PFEILE   AUSWAHL     ENTER   OK     R   NEUSTART     ESC   ENDE",0
menuBack db "ENTER    ZUR",93,"CK",0
guideHeading db "HAUSORDNUNG   /   STEUERUNG",0
guideKeys db "WASD / PFEILE",0,"MAUS",0,"SHIFT",0,"STRG",0,"E / LINKSKLICK",0,"F",0,"Q",0,"LEERTASTE",0,"TAB",0,"F11",0,"ESC",0
guideNotes db "GEHEN",0,"UMSEHEN",0,"RENNEN KOSTET ATEM",0,"SCHLEICHEN",0,"BENUTZEN / AM VENTIL HALTEN",0
           db "LAMPE. IM LICHT SIEHT ER DICH.",0,"VERSTECKEN / VERLASSEN",0,"PFEIFEN H",91,"LT IHN KURZ AUF.",0
           db "LAGEPLAN HALTEN. DIE ZEIT L",91,"UFT.",0,"VOLLBILD / FENSTER",0,"SPIEL BEENDEN",0
.code

MenuTab proc uses ebx esi edi,idx:dword,caption:dword,topY:dword
    mov ebx,cream
    mov esi,topY
    mov edi,idx
    .if edi == choice
        invoke RectFill,60,esi,281,32,accent
        mov ebx,darkInk
        lea eax,[esi+9]
        invoke PrintText,offset arrowMark,74,eax,2,2,0,ebx
    .else
        invoke RectFill,60,esi,281,32,darkInk
        invoke RectFill,60,esi,3,32,465b55h
    .endif
    add esi,9
    invoke PrintText,caption,104,esi,2,2,4,ebx
    ret
MenuTab endp

Guide proc uses ebx esi edi
    invoke DimScene,34,02080ah
    invoke RectFill,68,34,824,468,darkInk
    invoke RectFill,68,34,7,468,vermilion
    invoke RectFill,102,98,755,2,465b55h
    invoke PrintText,offset guideHeading,104,60,3,3,5,cream
    mov edi,offset guideKeys
    mov esi,offset guideNotes
    mov ebx,119
    .repeat
        invoke PrintText,edi,105,ebx,2,2,3,accent
        invoke PrintText,esi,365,ebx,2,2,3,cream
        .while byte ptr [edi]
            inc edi
        .endw
        inc edi
        .while byte ptr [esi]
            inc esi
        .endw
        inc esi
        add ebx,29
    .until ebx >= 438
    invoke RectFill,102,446,257,34,accent
    invoke PrintText,offset menuBack,119,456,2,2,4,darkInk
    ret
Guide endp

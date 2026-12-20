.data
towNotice db "RETTUNGSPLAN",0
towRope db "LEINE   WEST",0
towWinch db "WINDE   OST",0
towBay db "RING   MITTE",0
towReport db "PROTOKOLL",0
rescueLegend dd offset towNotice,offset towRope,offset towWinch,offset towBay,offset towReport
readTow db "E HALTEN   /   RETTUNGSPLAN ANSEHEN",0
fetchTow db "E   /   WURFLEINE NEHMEN",0
tieTow db "E   /   WINDE SICHERN",0
throwTow db "E   /   RING WERFEN",0
pullKey db "S   LINIE ERREICHEN",0
pullTow db "S   /   ZUM RING SEHEN UND ZUR",93,"CKGEHEN",0
slipTow db "LEINE LOSE. ZUM BECKEN UND ERNEUT WERFEN.",0
reachTow db "ZUR",93,"CK ZUM BECKENRAND",0
takeTow db "E   /   NIMM IHRE MARKE",0
foundTow db "DEIN NAME STEHT AUF IHRER MARKE.",0
leaveTow db "E   /   ZUM PROTOKOLL",0
needTow db "ERST DIE RETTUNG AN BAHN 17 BEENDEN.",0
towIntro db "SIE WAR DIE GANZE ZEIT HIER.",0
.code

RescueLabel proc
    mov esi,offset laneName
    mov ebx,offset towNotice
    .if jobFlags == 63
        mov ebx,offset towReport
    .elseif jobFlags == 31
        mov ebx,offset reachTow
    .elseif jobFlags == 15
        mov ebx,offset pullKey
    .elseif jobFlags == 7
        mov ebx,offset towBay
    .elseif jobFlags == 3
        mov ebx,offset towWinch
    .elseif jobFlags
        mov ebx,offset towRope
    .endif
    ret
RescueLabel endp

RescueHint proc
    mov ebx,offset readTow
    .if jobFlags == 15
        invoke RectFill,301,427,358,16,darkInk
        imul eax,towLength,348
        xor edx,edx
        mov ecx,1060
        div ecx
        .if eax
            invoke RectFill,306,432,eax,6,ice
        .endif
        mov ebx,offset pullTow
    .elseif !station
        ret
    .elseif workDelay && workHint == 2
        mov ebx,offset slipTow
    .elseif station == 4
        mov ebx,offset needTow
        .if jobFlags == 63
            mov ebx,offset leaveTow
        .endif
    .elseif station == 1 && jobFlags == 1
        mov ebx,offset fetchTow
    .elseif station == 2 && jobFlags == 3
        mov ebx,offset tieTow
    .elseif station == 3 && jobFlags == 7
        mov ebx,offset throwTow
    .elseif station == 3 && jobFlags == 31
        mov ebx,offset takeTow
    .elseif jobFlags == 31
        mov ebx,offset reachTow
    .elseif jobFlags == 63 && workDelay
        mov ebx,offset foundTow
    .elseif areaTime < 220
        mov ebx,offset towIntro
    .elseif station != -1 && jobFlags < 7
        mov ebx,offset towNotice
        .if jobFlags == 1
            mov ebx,offset towRope
        .elseif jobFlags == 3
            mov ebx,offset towWinch
        .endif
    .else
        xor ebx,ebx
    .endif
    ret
RescueHint endp

.data
fileLegend dd offset ledgerKey,offset filePress,offset filePad,offset fileTray,offset cashKey
ledgerKey db "AKTE  WEST",0
filePress db "PRESSE",0
filePad db "RUFSTELLE",0
fileTray db "KOPIE  OST",0
cashKey db "KASSE",0
readLedger db "E HALTEN   /   PROTOKOLL LESEN",0
layDown db "E   /   AKTE IN DIE PRESSE LEGEN",0
lureGuard db "VOR DAS ROTE FELD. LOCK DIE WACHE HER.",0
hereLure db "LEERTASTE   /   DIE WACHE HERBEIPFEIFEN",0
getOut db "ER KOMMT. HINTER DER LINIE BLEIBEN!",0
goEast db "ABDRUCK! LICHT AUS. ZUR AUSGABE IM OSTEN.",0
printOut db "E   /   DURCHSCHLAG NEHMEN",0
takeCover db "ER HAT ES GEH",92,"RT. SUCH EIN VERSTECK.",0
openCash db "E   /   ZUR KASSE",0
missingCopy db "OHNE SEINEN ABDRUCK KOMMST DU NICHT RAUS.",0
fileEntry db "DER NOTRUF KAM NACH DER R",91,"UMUNG.",0
.code

FileLabel proc
    mov esi,offset towReport
    mov ebx,offset ledgerKey
    .if jobFlags == 15
        mov ebx,offset cashKey
    .elseif jobFlags == 7
        mov ebx,offset fileTray
    .elseif jobFlags == 3
        mov ebx,offset filePad
    .elseif jobFlags == 1
        mov ebx,offset filePress
    .endif
    ret
FileLabel endp

FileHint proc
    mov ebx,offset readLedger
    .if !station
        ret
    .elseif station == 4
        mov ebx,offset missingCopy
        .if jobFlags == 15
            mov ebx,offset openCash
        .endif
    .elseif jobFlags == 3
        mov ebx,offset lureGuard
        .if valveNoise
            mov ebx,offset getOut
        .elseif station == 2
            mov ebx,offset hereLure
        .endif
    .elseif station == 1 && jobFlags == 1
        mov ebx,offset layDown
    .elseif station == 3 && jobFlags == 7
        mov ebx,offset printOut
    .elseif workDelay && jobFlags == 7
        mov ebx,offset goEast
    .elseif workDelay && jobFlags == 15
        mov ebx,offset takeCover
    .elseif areaTime < 235
        mov ebx,offset fileEntry
    .elseif station != -1 && !jobFlags
        mov ebx,offset ledgerKey
    .else
        xor ebx,ebx
    .endif
    ret
FileHint endp

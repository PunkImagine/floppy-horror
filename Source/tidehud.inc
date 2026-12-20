.data
tideTitle db "SCHWALLBECKEN",0
tideGuide db "WARNTAFEL",0
oneSpan db "STEG 1  WEST",0
twoSpan db "STEG 2  OST",0
threeSpan db "STEG 3  WEST",0
fourSpan db "STEG 4  OST",0
laneName db "BAHN 17",0
tideLegend dd offset tideGuide,offset oneSpan,offset twoSpan,offset threeSpan,offset fourSpan,offset laneName
readWater db "E HALTEN   /   WARNTAFEL LESEN",0
waterExit db "E   /   ZU BAHN 17",0
rushNow db "FREI   /   MIT SHIFT ZUM N",91,"CHSTEN STEG",0
rushSoon db "GELB   /   DIE WELLE KOMMT",0
rushStop db "ROT   /   AUF DEM STEG BLEIBEN",0
rushHurry db "RAUS AUS DEM WASSER!",0
waveWords db "DIE WELLE HAT DICH UNTER DIE STEGE GEZOGEN.",0
waveTip db "AUF BLAU WARTEN. MIT SHIFT GERADE DURCHS WASSER.",0
.code

TideLabel proc uses edi
    mov esi,offset tideTitle
    mov ebx,offset tideGuide
    .if jobFlags
        mov edi,1
        .while edi <= 4
            bt jobFlags,edi
            jnc needDeck
            inc edi
        .endw
    needDeck:
        mov ebx,tideLegend[edi*4]
    .endif
    ret
TideLabel endp

TideHint proc uses edi
    .if !station
        mov ebx,offset readWater
        ret
    .elseif station == 5
        mov ebx,offset waterExit
        ret
    .elseif !jobFlags && station == -1 && !waterBand
        xor ebx,ebx
        ret
    .endif
    mov ebx,offset rushNow
    mov edi,ice
    .if tideSignal == 1
        mov ebx,offset rushSoon
        mov edi,accent
    .elseif tideSignal == 2
        mov ebx,offset rushStop
        mov edi,vermilion
    .endif
    .if waterBand && tideSignal
        mov ebx,offset rushHurry
    .endif
    .if jobFlags >= 30 && !waterBand
        xor ebx,ebx
        ret
    .endif
    invoke RectFill,301,427,358,16,darkInk
    mov ecx,RED_AT
    .if tideSignal == 2
        mov ecx,TIDAL_PERIOD
    .endif
    sub ecx,waveAge
    imul eax,ecx,348
    xor edx,edx
    mov ecx,RED_AT
    .if tideSignal == 2
        mov ecx,TIDAL_PERIOD-RED_AT
    .endif
    div ecx
    mov ecx,eax
    invoke RectFill,306,432,ecx,6,edi
    ret
TideHint endp

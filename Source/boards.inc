.data
nightBoards db "FUNDB",93,"RO",0,"DUNKELKAMMER",0,"AUSGABE",0,"DIENSTGANG",0
            db "FACH  07",0,"FACH  17",0,"FACH  71",0,"NOCH  1  IM BAD",0
signalBoards db "RUFANLAGE",0,"SCHALTFOLGE",0,"HORN WEST",0,"HORN OST",0
             db "HORN NORD",0,"BEWEGUNGSBAD",0,"< WEST",0,"OST >",0
wardBoards db "LICHTTHERAPIE",0,"PATIENTIN 17",0,"A   DIREKT",0,"B   SPIEGEL",0
           db "C   DIREKT",0,"MASCHINENHAUS",0,"NICHT BLINZELN",0,"ZU STELLE C >",0
powerBoards db "LASTVERTEILUNG",0,"ROT   WEST",0,"MOTOR   OST",0,"WEISS  NORDWEST",0
            db "PUMPE  NORDOST",0,"UNTER DEM TURM",0,"NUR EINE TRAGEN",0,"SIE KLOPFT NOCH",0
swellBoards db "SCHWALLBECKEN",0,"1  ZUM OSTSTEG",0,"2  ZUM WESTSTEG",0,"3  ZUM OSTSTEG",0
            db "4  LETZTER STEG",0,"BAHN   17",0,"< ZUM WESTSTEG",0,"ZUM OSTSTEG >",0
laneBoards db "BAHN   17",0,"WURFLEINE",0,"SEILWINDE",0,"HIER WERFEN",0
           db "PROTOKOLL",0,"< VERBANDRAUM",0,"ZUR WINDE >",0,"HIERHER ZIEHEN",0
fileBoards db "R",91,"UMUNG",0,"PRESSE",0,"HIER PFEIFEN",0,"KOPIE   OST",0
           db "KASSE",0,"< ZUR AKTE",0,"NUR PERSONAL",0,"ABDRUCK FEHLT",0
cashBoards db "LETZTE AUSGABE",0,"STECHUHR",0,"ICH GEHE",0,"SIE GEHT",0
           db "< ICH GEHE",0,"SIE GEHT >",0,"SIE BLEIBT",0,"ICH BLEIBE",0
laneToken db "17",0
.code

MakeBoards proc uses esi ebx edi
    local pageID:dword
    mov pageID,T_DIRECTORY
    mov esi,offset nightBoards
nextPage:
    invoke PagePaper,pageID
    invoke RectFill,0,0,256,256,0e2225h
    xor ebx,ebx
    .repeat
        lea eax,[ebx+1]
        invoke RectFill,0,eax,224,29,854331h
        lea eax,[ebx+2]
        invoke RectFill,1,eax,222,27,281e1bh
        lea eax,[ebx+4]
        invoke RectFill,4,eax,4,23,0cd482eh
        xor edi,edi
        .while byte ptr [esi+edi]
            inc edi
        .endw
        imul eax,edi,-7
        add eax,113
        lea edx,[ebx+8]
        invoke PrintText,esi,eax,edx,2,2,4,0f9de9fh
        lea esi,[esi+edi+1]
        add ebx,32
    .until ebx >= 256
    .if pageID == T_DIRECTORY+5
        invoke RectFill,232,16,16,13,0d68e3fh
        invoke PrintText,offset laneToken,234,19,1,1,1,111925h
    .endif
    inc pageID
    cmp pageID,T_SKIN
    jb nextPage
    ret
MakeBoards endp

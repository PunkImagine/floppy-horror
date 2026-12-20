.data
mainsLegend dd offset powerPlan,offset findRed,offset useRed,offset findWhite,offset useWhite,offset tankDoor
powerPlan db "SCHALTPLAN",0
findRed db "ROT  WEST",0
useRed db "MOTOR  OST",0
findWhite db "WEISS  NW",0
useWhite db "PUMPE  NO",0
tankDoor db "SPRUNGTURM",0
mainsStart db "LIES DEN PLAN AM KASTEN.",0
openBoard db "E HALTEN   /   LASTVERTEILUNG LESEN",0
noHand db "EINE HAND MUSS FREI BLEIBEN.",0
mismatch db "HIER FEHLT DIE PASSENDE SICHERUNG.",0
droppedFuse db "ZUR",93,"CKGELEGT.",0
loudFuse db "ER HAT ES GEH",92,"RT. LICHT AUS!",0
shortcut db "DAS GITTER IN DER MITTE GEHT AUF.",0
online db "DIE PUMPE L",91,"UFT.",0
activatedLine db "DIE LEITUNG STEHT UNTER STROM.",0
takeRed db "E   /   ROTE SICHERUNG NEHMEN",0
takeWhite db "E   /   WEISSE SICHERUNG NEHMEN",0
returnFuse db "E   /   SICHERUNG ZUR",93,"CKLEGEN",0
toMotor db "E   /   MOTOR ZUSCHALTEN",0
toPump db "E   /   PUMPE ZUSCHALTEN",0
needBoth db "MOTOR UND PUMPE BRAUCHEN STROM.",0
below db "E   /   UNTER DEN SPRUNGTURM",0
mainsNotes dd offset noHand,offset mismatch,offset droppedFuse,offset loudFuse
           dd offset shortcut,offset online,offset activatedLine
.code

PowerLabel proc
    mov esi,offset powerHall
    mov ebx,offset powerPlan
    .if jobFlags == 21
        mov ebx,offset tankDoor
    .elseif jobFlags & 2
        mov ebx,offset useRed
    .elseif jobFlags & 8
        mov ebx,offset useWhite
    .elseif jobFlags & 4
        mov ebx,offset findWhite
    .elseif jobFlags
        mov ebx,offset findRed
    .endif
    ret
PowerLabel endp

PowerHint proc
    mov ecx,station
    .if !ecx
        mov ebx,offset openBoard
    .elseif !jobFlags
        mov ebx,offset mainsStart
    .elseif ecx == 5
        mov ebx,offset needBoth
        .if jobFlags == 21
            mov ebx,offset below
        .endif
    .elseif workDelay && workHint
        mov eax,workHint
        mov ebx,mainsNotes[eax*4-4]
    .elseif ecx == -1
        xor ebx,ebx
    .elseif (ecx <= 2 && (jobFlags & 4)) || (ecx >= 3 && (jobFlags & 16))
        mov ebx,offset activatedLine
    .elseif ecx & 1
        mov ebx,offset returnFuse
        bt jobFlags,ecx
        jc known
        mov ebx,offset noHand
        .if !(jobFlags & 10)
            mov ebx,offset takeRed
            .if ecx == 3
                mov ebx,offset takeWhite
            .endif
        .endif
    .else
        mov ebx,offset mismatch
        .if ecx == 2 && (jobFlags & 2)
            mov ebx,offset toMotor
        .elseif ecx == 4 && (jobFlags & 8)
            mov ebx,offset toPump
        .endif
    .endif
known:
    ret
PowerHint endp

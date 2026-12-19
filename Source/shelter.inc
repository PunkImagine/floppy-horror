; A hide spot has a threshold on the legal walking surface and an
; outward-facing eye position inside the door. The swimmer returns to
; the same footprint and heading when leaving, even if the guard is outside.
.data
hatchX dd -1724,-1724,-1772,-2192,-2192,2110,2110,-235,235,-250,250
hatchY dd 1405,2130,2434,1260,2704,2200,1290,4035,4035,3754,3754
eyeHatchX dd -1724,-1724,-1772,-2240,-2240,2150,2130,-235,235,-250,250
eyeHatchY dd 1460,2184,2368,1260,2704,2314,1240,3990,3990,3804,3804
hatchYaw real4 3.14159265,3.14159265,0.0,1.57079633,1.57079633,3.14159265,0.0,0.0,0.0,3.14159265,3.14159265
HATCHES equ ($-hatchYaw)/4
.data?
safeVisits dd ?
witnessed dd ?
.code

FindCover proc uses ebx esi
    mov coverDoor,0
    cvtss2si edx,player
    cvtss2si ecx,player[4]
    xor ebx,ebx
    .if area
        mov esi,refuges
        .while ebx < hideCount
            mov eax,edx
            sub eax,[esi]
            imul eax,eax
            push edx
            mov edx,ecx
            sub edx,[esi+4]
            imul edx,edx
            add eax,edx
            pop edx
            inc ebx
            .if eax < 11236
                mov coverDoor,ebx
                ret
            .endif
            add esi,8
        .endw
        ret
    .endif
    .repeat
        mov eax,edx
        sub eax,hatchX[ebx*4]
        imul eax,eax
        .if eax < 11236
            push edx
            mov edx,ecx
            sub edx,hatchY[ebx*4]
            imul edx,edx
            add eax,edx
            pop edx
            .if eax < 11236
                inc ebx
                mov coverDoor,ebx
                ret
            .endif
        .endif
        inc ebx
    .until ebx >= HATCHES
    ret
FindCover endp

Shelter proc
    .if hiddenIn
        inc coverTime
        .if pressed & HIDE_KEY
            mov hiddenIn,0
            mov coverSeen,0
            mov doorSound,2
            mov coverTime,0
            mov hintTicks,0
        .endif
        ret
    .endif
    call FindCover
    .if coverDoor && (pressed & HIDE_KEY)
        mov coverSeen,0
        .if hunterState && !stunned
            ; Test the instant of entry, before switching off the torch.
            call SensePlayer
            .if hunterSeen
                inc witnessed
                mov coverSeen,1
            .endif
        .endif
        .if !coverSeen
            inc safeVisits
        .endif
        mov eax,coverDoor
        mov hiddenIn,eax
        mov coverTime,1
        mov torch,0
        mov isWalking,0
        mov crank,0
        mov operating,-1
        mov nearValve,-1
        mov doorSound,1
        mov hintTicks,0
    .endif
    ret
Shelter endp

CoverCamera proc
    mov ecx,hiddenIn
    dec ecx
    .if area
        mov edx,refuges
        cvtsi2ss xmm0,dword ptr [edx+ecx*8]
        cvtsi2ss xmm1,dword ptr [edx+ecx*8+4]
        movss player,xmm0
        movss player[4],xmm1
        mov eax,dword ptr hatchYaw
        jmp sheltered
    .endif
    cvtsi2ss xmm0,eyeHatchX[ecx*4]
    movss player,xmm0
    cvtsi2ss xmm0,eyeHatchY[ecx*4]
    movss player[4],xmm0
    mov eax,dword ptr hatchYaw[ecx*4]
sheltered:
    mov yaw,eax
    mov pitch,0
    mov bob,0
    call UpdateYaw
    ret
CoverCamera endp

; Hang a pair of folded rubber screens in the cubicle opening.
; The inner edges stand closer together at head height.
ScreenFold proc uses ebx edi,px:sdword,slant:sdword
    local y0:sdword,dy:sdword
    mov ebx,px
    mov y0,38
    mov dy,-6
    mov edi,8
    .repeat
        invoke Quad,ebx,y0,-35,5,dy,0,slant,0,70,T_GAUZE
        .if eax
            imul edx,edi,9
            mov [eax+F_S],edx
            test edi,1
            jz brightFold
            shr edx,2
        brightFold:
            add edx,44
            imul edx,10101h
            add edx,012920h
            mov [eax+F_COLOR],edx
        .endif
        mov eax,dy
        add y0,eax
        neg dy
        add ebx,5
        dec edi
    .until !edi
    ret
ScreenFold endp

CoverMesh proc uses ebx esi
    .if hiddenIn <= 3 || gameState != IN_BATHS
        ret
    .endif
    mov ebx,numFaces
    .if hiddenIn <= 7
        invoke ScreenFold,11,-6
        invoke ScreenFold,-51,6
        pipe -9,37,-35,-5,37,35,1,T_STEEL
        pipe 10,37,-35,6,37,35,1,T_ENAMEL
    .else
        pipe -60,46,-22,60,46,-22,10,T_RUST,16
        pipe -60,46,22,60,46,22,9,T_PIPE,16
        pipe -25,46,22,-18,46,22,11,T_STEEL,16
        pipe 12,46,-22,17,46,-22,13,T_PIPE,16
        pipe 20,46,-22,22,46,-22,13,T_STEEL,16
        pipe 29,33,-40,29,33,40,5,T_DARKRED,12
        pipe -31,41,-40,-31,41,40,4,T_STEEL,10
        mov esi,ebx
        .while esi < numFaces
            mov edx,esi
            shl edx,7
            movss xmm0,real4 ptr faces[edx+F_N+8]
            subss xmm0,real4 ptr faces[edx+F_N]
            subss xmm0,real4 ptr faces[edx+F_N+4]
            loadi xmm1,38
            mulss xmm0,xmm1
            cvtss2si eax,xmm0
            add eax,83
            imul eax,10101h
            mov dword ptr faces[edx+F_COLOR],eax
            inc esi
        .endw
    .endif
    mov eax,cosYaw
    mov rotCos,eax
    mov eax,sinYaw
    xor eax,80000000h
    mov rotSin,eax
    call SetBasis
    movaps xmm0,player
    movaps basisO,xmm0
    mov eax,eyeLevel
    mov basisO[8],eax
    invoke TransformBatch,ebx
    ret
CoverMesh endp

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

FindCover proc uses ebx
    mov coverDoor,0
    cvtss2si edx,player
    cvtss2si ecx,player[4]
    xor ebx,ebx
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
    cvtsi2ss xmm0,eyeHatchX[ecx*4]
    movss player,xmm0
    cvtsi2ss xmm0,eyeHatchY[ecx*4]
    movss player[4],xmm0
    mov eax,dword ptr hatchYaw[ecx*4]
    mov yaw,eax
    mov pitch,0
    mov bob,0
    call UpdateYaw
    ret
CoverCamera endp

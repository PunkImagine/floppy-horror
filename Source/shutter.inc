; A direct beam and its virtual image on the far side of the silver wall
; use the same camera as the renderer. Aiming at the ceiling cannot freeze her.
.data
focusLimit real4 1744.0
coneCos real4 0.958
aimSlope real4 0.27
glassLeft real4 -2074.0
glassRight real4 -1306.0
patientNear real4 1.72
patientWalk real4 3.16
patientReach real4 4.04
patientCatch real4 5.10
.data?
align 16
bouncePoint real4 4 dup(?)
.code

; XMM0 is the target relative to the visitor. Return CF for a miss.
InBeam proc
    movaps xmm2,xmm0
    dot3 xmm2,xmm0,xmm3
    sqrtss xmm2,xmm2
    comiss xmm2,focusLimit
    ja miss
    mulss xmm2,coneCos
    movaps xmm1,xmm0
    shufps xmm1,xmm1,55h
    mulss xmm1,cosYaw
    mulss xmm0,sinYaw
    addss xmm0,xmm1
    comiss xmm0,xmm2
    ret
miss:
    stc
    ret
InBeam endp

Spotlight proc
    mov heldGaze,0
    .if !torch || !hunterState || inspection || hiddenIn
        ret
    .endif
    movss xmm0,pitch
    andps xmm0,abs4
    comiss xmm0,aimSlope
    ja outOfLight
    movaps xmm0,hunter
    subps xmm0,player
    call InBeam
    jc inGlass
    movaps xmm0,player
    movaps xmm1,hunter
    invoke Occluded,0
    jc inGlass
    mov heldGaze,1
    ret
inGlass:
    movss xmm0,glassPair
    subss xmm0,hunter[4]
    subss xmm0,player[4]
    movss xmm1,glassPlane
    subss xmm1,player[4]
    divss xmm1,xmm0
    movss xmm2,hunter
    subss xmm2,player
    mulss xmm1,xmm2
    addss xmm1,player
    comiss xmm1,glassLeft
    jb outOfLight
    comiss xmm1,glassRight
    jae outOfLight
    movss bouncePoint,xmm1
    subss xmm1,glassLeft
    cvttss2si eax,xmm1
    cmp al,5
    jb outOfLight
    mov eax,glassPlane
    mov bouncePoint[4],eax
    unpcklps xmm2,xmm0
    movq xmm0,xmm2
    call InBeam
    jc outOfLight
    movaps xmm0,player
    movaps xmm1,bouncePoint
    invoke Occluded,0
    jc outOfLight
    movaps xmm0,hunter
    movaps xmm1,bouncePoint
    invoke Occluded,0
    jc outOfLight
    mov heldGaze,2
outOfLight:
    ret
Spotlight endp

ExposePlate proc
    .if !station && (actions & USE_KEY)
        .if !jobFlags
            mov jobFlags,1
            tally or artSeen,4
            invoke PlayTrack,2,-9
            loadi xmm0,728
            movss hunter,xmm0
            loadi xmm0,173
            movss hunter[4],xmm0
            movaps xmm0,player
            movaps hunterGoal,xmm0
            mov hunterState,2
            tally inc huntEvents
        .endif
        mov inspection,3
        ret
    .endif
    .if !(pressed & USE_KEY)
        ret
    .endif
    .if station == 4
        .if jobFlags == 15
            invoke EnterFloor,4
        .else
            mov doorSound,2
        .endif
        ret
    .endif
    mov ecx,station
    bt jobFlags,ecx
    jc done
    dec ecx
    bt jobFlags,ecx
    jnc done
    inc ecx
    .if (ecx == 2 && heldGaze == 2) || (ecx != 2 && heldGaze == 1)
        bts jobFlags,ecx
        mov shutter,1
        mov photoFlash,11
        mov workDelay,96
        mov stunned,123
        mov hunterTouch,0
        mov workHint,1
    .else
        mov menuSound,1
        mov workDelay,74
        mov workHint,2
        tally inc mistakes
    .endif
done:
    ret
ExposePlate endp

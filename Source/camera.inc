.data
glassPlane real4 4496.0
glassPair real4 8992.0
eyeLevel real4 162.0
bobAmount real4 2.4
.data?
sinYaw real4 ?
cosYaw real4 ?
sinTilt real4 ?
cosTilt real4 ?
.code
UpdateYaw proc
    fld yaw
    fsincos
    fstp cosYaw
    fstp sinYaw
    ret
UpdateYaw endp

MakeCamera proc
    call UpdateYaw
    movaps xmm0,player
    movaps eye,xmm0
    movss xmm0,eyeLevel
    addss xmm0,bob
    addss xmm0,eyeShift
    fld pitch
    .if reflected == 1
        xorps xmm0,neg4
        fchs
    .endif
    movss eye[8],xmm0
    fsincos
    fstp cosTilt
    fstp sinTilt
    movss xmm0,sinYaw
    movss xmm1,cosYaw
    movss rightVec,xmm1
    movaps xmm2,xmm0
    xorps xmm2,neg4
    movss rightVec[4],xmm2
    movss xmm3,cosTilt
    movss xmm4,sinTilt
    movaps xmm2,xmm0
    mulss xmm2,xmm3
    movss look,xmm2
    movaps xmm2,xmm1
    mulss xmm2,xmm3
    movss look[4],xmm2
    movss look[8],xmm4
    mulss xmm0,xmm4
    mulss xmm1,xmm4
    xorps xmm3,neg4
    movss downVec,xmm0
    movss downVec[4],xmm1
    movss downVec[8],xmm3
    .if reflected == 2
        ; Reflect the whole camera across the wall, including handedness.
        movss xmm0,glassPair
        subss xmm0,eye[4]
        movss eye[4],xmm0
        xor dword ptr rightVec[4],80000000h
        xor dword ptr downVec[4],80000000h
        xor dword ptr look[4],80000000h
    .endif
    ret
MakeCamera endp

; World displacement xmm0 -> camera xyz in xmm0. Z is distance along look.
ToView proc
    movaps xmm1,xmm0
    movaps xmm2,xmm0
    dot3 xmm0,rightVec,xmm3
    dot3 xmm1,downVec,xmm3
    dot3 xmm2,look,xmm3
    unpcklps xmm0,xmm1
    movlhps xmm0,xmm2
    ret
ToView endp

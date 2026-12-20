; Tapered hardware, handrails and limbs. Local frames are independent of yaw.
.data
align 16
unitX real4 1.0,0.0,0.0,0.0
unitZ real4 0.0,0.0,1.0,0.0
tiny real4 0.001
.data?
align 16
tubeA real4 4 dup(?)
tubeB real4 4 dup(?)
tubeX real4 4 dup(?)
tubeY real4 4 dup(?)
capA real4 4 dup(?)
capB real4 4 dup(?)
oldA real4 4 dup(?)
oldB real4 4 dup(?)
curve real4 4 dup(?)
radiusA real4 ?
radiusB real4 ?
tubeAngle real4 ?
tubeSin real4 ?
tubeCos real4 ?
.code
; Points ordered A0, A1, B1, B0 around a planar trapezoid.
TaperFace proc mat:dword
    movaps xmm0,xmmword ptr oldA
    movaps xmm1,xmmword ptr capA
    subps xmm1,xmm0
    movaps xmm2,xmmword ptr oldB
    subps xmm2,xmm0
    movaps xmm3,xmmword ptr capB
    subps xmm3,oldB
    subps xmm3,xmm1
    movaps curve,xmm3
    mov eax,mat
    call AddFace
    .if eax
        movaps xmm0,xmmword ptr curve
        movq qword ptr [eax+F_DELTA],xmm0
        shufps xmm0,xmm0,0aah
        movss real4 ptr [eax+F_DELTA+8],xmm0
        or dword ptr [eax+F_FLAGS],BENT
    .endif
    ret
TaperFace endp

TubeVectors proc uses ebx,sides:dword,mat:dword
    movaps xmm0,xmmword ptr tubeB
    subps xmm0,tubeA
    movaps xmm1,xmm0
    dot3 xmm1,xmm0,xmm2
    comiss xmm1,tiny
    jb tubeDone
    sqrtss xmm1,xmm1
    splat xmm1
    divps xmm0,xmm1
    movaps xmm1,xmmword ptr unitZ
    cross3 xmm2,xmm1,xmm0,xmm3,xmm4
    movaps xmm3,xmm2
    dot3 xmm3,xmm2,xmm4
    comiss xmm3,tiny
    ja tubeHasBase
    movaps xmm1,xmmword ptr unitX
    cross3 xmm2,xmm1,xmm0,xmm3,xmm4
    movaps xmm3,xmm2
    dot3 xmm3,xmm2,xmm4
tubeHasBase:
    sqrtss xmm3,xmm3
    splat xmm3
    divps xmm2,xmm3
    cross3 xmm1,xmm0,xmm2,xmm3,xmm4
    movaps tubeX,xmm2
    movaps tubeY,xmm1
    fld radian
    fidiv sides
    fstp tubeAngle
    xor ebx,ebx
    .repeat
        cvtsi2ss xmm0,ebx
        movss tubeCos,xmm0
        fld tubeCos
        fmul tubeAngle
        fsincos
        fstp tubeCos
        fstp tubeSin
        movss xmm0,tubeCos
        movss xmm1,tubeSin
        splat xmm0
        splat xmm1
        mulps xmm0,tubeX
        mulps xmm1,tubeY
        addps xmm0,xmm1
        movss xmm2,radiusA
        movss xmm3,radiusB
        splat xmm2
        splat xmm3
        mulps xmm2,xmm0
        mulps xmm3,xmm0
        addps xmm2,tubeA
        addps xmm3,tubeB
        movaps capA,xmm2
        movaps capB,xmm3
        .if ebx
            invoke TaperFace,mat
        .endif
        movaps xmm0,xmmword ptr capA
        movaps xmm1,xmmword ptr capB
        movaps oldA,xmm0
        movaps oldB,xmm1
        inc ebx
    .until ebx > sides
tubeDone:
    ret
TubeVectors endp

Tube proc x0:sdword,y0:sdword,z0:sdword,x1:sdword,y1:sdword,z1:sdword,r0:dword,r1:dword,sides:dword,mat:dword
    movdqu xmm0,xmmword ptr x0
    movdqu xmm1,xmmword ptr x1
    paddd xmm0,xmmword ptr buildOrigin
    paddd xmm1,xmmword ptr buildOrigin
    cvtdq2ps xmm0,xmm0
    cvtdq2ps xmm1,xmm1
    andps xmm0,maskXYZ
    andps xmm1,maskXYZ
    movaps tubeA,xmm0
    movaps tubeB,xmm1
    cvtsi2ss xmm0,r0
    cvtsi2ss xmm1,r1
    maxss xmm0,tiny
    maxss xmm1,tiny
    movss radiusA,xmm0
    movss radiusB,xmm1
    invoke TubeVectors,sides,mat
    ret
Tube endp

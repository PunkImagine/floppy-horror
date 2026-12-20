; The last attendant. A swimmer's cap, an empty whistle cord and a silhouette
; with impossibly long forearms. All sections are real tapered meshes.
.data
headAngle real4 0.238
headTurn real4 0.021
nodRate real4 0.003
heaveTime real4 0.039
stepBob real4 3.3
skinTone real4 26.0
shadeSide real4 32.0
.data?
actorStart dd ?
poseRock dd ?
poseRise dd ?
poseStep dd ?
armReach dd ?
poseAngle real4 ?
.data
align 16
unitY real4 0.0,1.0,0.0,0.0
.data?
.code
FaceMesh proc uses ebx
    ; jaw, crown, bruised sockets, wet open mouth
    invoke Tube,0,-5,-19,0,-3,-9,4,10,12,T_BONE
    invoke Tube,0,-3,-9,0,0,6,10,14,12,T_BONE
    invoke Tube,0,0,6,0,1,13,14,12,12,T_FLESH
    invoke Tube,0,1,13,0,1,17,12,0,12,T_STAIN
    invoke Tube,0,2,7,0,1,16,15,12,16,T_RED
    invoke Tube,0,1,16,0,1,21,12,1,16,T_STAIN
    pipe 0,1,7,0,1,9,15,T_DARKRED,14
    mov ebx,-1
    .repeat
        imul eax,ebx,5
        imul edx,ebx,6
        invoke Tube,eax,-7,4,edx,-13,4,7,5,9,T_INK
        imul eax,ebx,6
        invoke Tube,eax,-13,4,eax,-14,4,5,0,9,T_INK
        imul eax,ebx,6
        invoke Tube,eax,-13,4,eax,-15,4,1,0,6,T_LAMP
        imul eax,ebx,4
        imul edx,ebx,6
        invoke Tube,eax,-12,1,edx,-12,-6,2,0,5,T_DARKRED
        imul eax,ebx,8
        imul edx,ebx,10
        invoke Tube,eax,-11,2,edx,-10,-15,2,0,5,T_STAIN
        imul eax,ebx,12
        imul edx,ebx,13
        invoke Tube,eax,-3,6,edx,-11,-13,2,1,4,T_INK
        imul eax,ebx,13
        imul edx,ebx,16
        invoke Tube,eax,-11,-13,edx,-12,-38,1,0,4,T_INK
        imul eax,ebx,14
        imul edx,ebx,17
        invoke Tube,eax,1,9,edx,-3,-23,2,0,4,T_INK
        add ebx,2
    .until sdword ptr ebx > 1
    invoke Tube,0,-13,-2,0,-14,-8,3,6,10,T_DARKRED
    invoke Tube,0,-14,-8,0,-12,-21,6,2,10,T_DARKRED
    invoke Tube,0,-15,-4,0,-16,-8,3,5,10,T_INK
    invoke Tube,0,-16,-8,0,-13,-20,5,2,10,T_INK
    mov ebx,-3
    .repeat
        invoke Tube,ebx,-20,-6,ebx,-20,-9,1,0,4,T_BONE
        add ebx,2
    .until sdword ptr ebx > 3
    invoke Tube,-2,-15,-17,-3,-17,-30,1,0,4,T_STAIN
    ret
FaceMesh endp

; A voice coil replaces the face. The two outboard cones point
; forward. The brass yoke moves with the head, not with the torso.
ListenerMask proc uses ebx
    invoke Tube,0,1,-17,0,1,16,13,16,14,T_INK
    invoke Tube,0,1,16,0,1,22,16,7,14,T_PIPE
    invoke Tube,0,-9,-11,0,-27,-14,6,14,16,T_RED
    invoke Tube,0,-27,-14,0,-28,-14,14,10,16,T_GOLD
    invoke Tube,0,-28,-14,0,-29,-14,10,0,16,T_INK
    invoke Tube,0,-28,-14,0,-31,-14,3,1,11,T_EMBER
    mov ebx,-1
    .repeat
        imul eax,ebx,11
        imul edx,ebx,17
        invoke Tube,eax,-2,7,edx,-12,8,7,12,13,T_PIPE
        imul eax,ebx,17
        imul edx,ebx,18
        invoke Tube,eax,-12,8,edx,-16,8,12,13,13,T_GOLD
        imul eax,ebx,18
        invoke Tube,eax,-16,8,eax,-17,8,13,0,13,T_GRATE
        imul eax,ebx,18
        invoke Tube,eax,-17,8,eax,-18,8,5,0,8,T_INK
        imul eax,ebx,13
        imul edx,ebx,16
        pipe eax,1,-4,edx,-3,-28,2,T_GOLD,6
        imul eax,ebx,16
        imul edx,ebx,8
        pipe eax,-3,-28,edx,-16,-36,1,T_PIPE,5
        add ebx,2
    .until sdword ptr ebx > 1
    ret
ListenerMask endp

include patient.inc

TiltHead proc uses ebx
    mov ebx,numFaces
    .if area == 2
        call ListenerMask
    .elseif area == 3
        call PatientHead
    .else
        call FaceMesh
    .endif
    fld poseAngle
    fsincos
    fstp rotCos
    fstp rotSin
    movss xmm0,rotCos
    movss xmm1,rotSin
    movaps xmm2,xmm1
    xorps xmm2,neg4
    movlhps xmm2,xmm0
    movlhps xmm0,xmm1
    movaps basisA,xmm0
    movaps basisC,xmm2
    movaps xmm0,unitY
    movaps basisB,xmm0
    ; Lower the face toward the swimmer instead of looking over their head.
    .if hunterDistance < 280
        mov eax,280
        sub eax,hunterDistance
        cvtsi2ss xmm0,eax
        mulss xmm0,nodRate
        movss tubeCos,xmm0
        fld tubeCos
        fsincos
        fstp tubeCos
        fstp tubeSin
        movss xmm0,tubeCos
        movss xmm1,tubeSin
        movss basisB[4],xmm0
        movss basisB[8],xmm1
        xorps xmm1,neg4
        movss xmm2,rotSin
        movss xmm3,rotCos
        mulss xmm2,xmm1
        mulss xmm3,xmm1
        movss basisA[4],xmm2
        movss basisC[4],xmm3
        movss xmm2,rotSin
        movss xmm3,rotCos
        mulss xmm2,xmm0
        mulss xmm3,xmm0
        movss basisA[8],xmm2
        movss basisC[8],xmm3
    .endif
    cvtsi2ss xmm0,poseRock
    movss basisO,xmm0
    loadi xmm0,-17
    movss basisO[4],xmm0
    mov eax,poseRise
    add eax,195
    cvtsi2ss xmm0,eax
    movss basisO[8],xmm0
    mov dword ptr basisO[12],0
    invoke TransformBatch,ebx
    ret
TiltHead endp

SwimmerSide proc uses ebx esi edi,side:sdword
    local hipX:sdword,kneeX:sdword,kneeY:sdword,kneeZ:sdword,ankleY:sdword,ankleZ:sdword,toeY:sdword
    local shoulderX:sdword,shoulderZ:sdword,elbowX:sdword,elbowY:sdword,elbowZ:sdword
    local handX:sdword,handY:sdword,handZ:sdword,palmY:sdword,palmZ:sdword
    local tipX:sdword,tipY:sdword,tipZ:sdword,knuckleX:sdword,knuckleY:sdword,knuckleZ:sdword
    mov ebx,side
    imul eax,ebx,10
    mov hipX,eax
    imul eax,ebx,14
    mov kneeX,eax
    mov eax,poseStep
    imul eax,ebx
    mov ankleY,eax
    lea edx,[eax-17]
    mov toeY,edx
    sar eax,1
    sub eax,11
    mov kneeY,eax
    mov eax,poseRise
    add eax,49
    mov kneeZ,eax
    mov eax,ankleY
    sar eax,1
    add eax,5
    cmp eax,6
    jge footRaised
    mov eax,6
footRaised:
    mov ankleZ,eax
    invoke Tube,hipX,1,99,kneeX,kneeY,kneeZ,11,6,8,T_BLACK
    invoke Tube,kneeX,kneeY,kneeZ,hipX,ankleY,ankleZ,7,3,8,T_FLESH
    invoke Tube,hipX,ankleY,ankleZ,hipX,toeY,ankleZ,5,3,7,T_DARKRED
    invoke Tube,hipX,toeY,ankleZ,hipX,toeY,1,4,1,6,T_INK
    ; Step and arm swing oppose each other; the hands reach when in striking range.
    imul eax,ebx,22
    add eax,poseRock
    mov shoulderX,eax
    mov eax,poseRise
    add eax,163
    mov shoulderZ,eax
    imul eax,ebx,38
    add eax,poseRock
    mov elbowX,eax
    mov eax,ankleY
    neg eax
    sar eax,1
    sub eax,armReach
    mov elbowY,eax
    mov eax,poseRise
    add eax,118
    mov edx,armReach
    sar edx,1
    add eax,edx
    mov elbowZ,eax
    imul eax,ebx,31
    mov handX,eax
    mov eax,ankleY
    neg eax
    sub eax,18
    sub eax,armReach
    sub eax,armReach
    mov handY,eax
    mov eax,armReach
    lea eax,[eax*2+64]
    add eax,poseRise
    mov handZ,eax
    invoke Tube,shoulderX,-4,shoulderZ,elbowX,elbowY,elbowZ,10,5,9,T_FLESH
    invoke Tube,elbowX,elbowY,elbowZ,handX,handY,handZ,7,3,8,T_BONE
    mov eax,handY
    sub eax,7
    mov palmY,eax
    mov eax,handZ
    sub eax,10
    mov palmZ,eax
    invoke Tube,handX,handY,handZ,handX,palmY,palmZ,4,6,7,T_FLESH
    mov esi,-2
    .repeat
        mov eax,esi
        imul eax,ebx
        mov edx,handX
        lea edx,[edx+eax*4]
        mov knuckleX,edx
        add edx,eax
        mov tipX,edx
        mov eax,palmY
        sub eax,5
        mov knuckleY,eax
        sub eax,7
        mov tipY,eax
        mov edx,esi
        imul edx,edx
        mov eax,palmZ
        sub eax,13
        add eax,edx
        mov knuckleZ,eax
        sub eax,7
        mov tipZ,eax
        invoke Tube,handX,palmY,palmZ,knuckleX,knuckleY,knuckleZ,2,1,5,T_FLESH
        invoke Tube,knuckleX,knuckleY,knuckleZ,tipX,tipY,tipZ,1,0,4,T_DARKRED
        inc esi
    .until sdword ptr esi > 2
    ret
SwimmerSide endp

MakeBody proc uses ebx
    local chestZ:sdword,neckZ:sdword,collarZ:sdword,waistZ:sdword
    mov eax,poseRise
    add eax,161
    mov chestZ,eax
    add eax,11
    mov collarZ,eax
    add eax,18
    mov neckZ,eax
    sub eax,67
    mov waistZ,eax
    invoke Tube,0,1,87,0,0,107,14,18,11,T_BLACK
    invoke Tube,0,0,107,0,0,waistZ,18,13,11,T_DARKRED
    invoke Tube,0,0,waistZ,poseRock,-4,chestZ,13,25,12,T_STAIN
    invoke Tube,poseRock,-4,chestZ,poseRock,-8,collarZ,25,10,12,T_STAIN
    invoke Tube,poseRock,-8,collarZ,poseRock,-16,neckZ,9,6,9,T_FLESH
    .if area == 2
        ; Tarred receiver leads pass through the ribs and wind together
        ; in the buckle. The overhead cable broke at the operator's back.
        invoke Tube,0,0,99,poseRock,-4,chestZ,17,26,10,T_GRATE
        invoke Tube,poseRock,-4,chestZ,poseRock,-8,collarZ,26,12,10,T_GRATE
        pipe -19,-18,163,17,-22,134,3,T_ENAMEL
        pipe 18,-18,160,-16,-23,137,2,T_RUST
        pipe -9,-21,150,8,-27,90,3,T_BLACK
        pipe 8,-27,90,26,-18,68,2,T_PIPE
        pipe 26,-18,68,31,9,119,1,T_GOLD
        pipe 13,-21,147,-5,-28,103,1,T_RED
        invoke Tube,0,-27,133,0,-31,131,12,9,12,T_GOLD
        invoke Tube,0,-31,131,0,-32,131,9,0,12,T_INK
        invoke Tube,0,-33,130,0,-34,130,4,0,8,T_EMBER
        pipe 6,14,147,19,21,202,4,T_BLACK
        pipe 19,21,202,10,14,237,3,T_RUST
        pipe 10,14,237,-21,12,244,2,T_INK
        pipe -21,12,244,-34,1,218,2,T_GOLD
        pipe -34,1,218,-32,-6,205,1,T_RUST,5
    .else
    ; Soggy rescue vest, torn stripes and a whistle on a cord.
    pipe -15,-15,168,0,-28,138,1,T_INK,4
    pipe 15,-15,168,0,-28,138,1,T_INK,4
    pipe 0,-28,138,1,-29,131,2,T_GOLD,5
    pipe -10,-22,146,10,-22,146,2,T_GAUZE,5
    pipe 0,-22,138,0,-27,154,2,T_GAUZE,5
    .endif
    invoke SwimmerSide,-1
    invoke SwimmerSide,1
    call TiltHead
    ret
MakeBody endp

DrawAttendant proc uses ebx esi edi
    .if !hunterState && gameState != TITLE_SCREEN
        ret
    .endif
    .if gameState != TITLE_SCREEN && hunterDistance > 2510
        ret
    .endif
    mov eax,numFaces
    mov actorStart,eax
    fild tick
    fmul heaveTime
    fsin
    fmul stepBob
    fistp poseRise
    fld hunterPhase
    fsincos
    fmul stepBob
    fistp poseRock
    mov ebx,24
    cvtsi2ss xmm0,ebx
    movss poseAngle,xmm0
    fmul poseAngle
    fistp poseStep
    fild tick
    fmul headTurn
    fsin
    fmul headAngle
    fadd headAngle
    fstp poseAngle
    .if stunned
        fild tick
        fmul strideRad
        fadd st,st
        fadd st,st
        fadd st,st
        fsin
        fsub half
        fstp poseAngle
    .endif
    mov armReach,0
    .if hunterDistance < 304
        mov eax,304
        sub eax,hunterDistance
        shr eax,3
        mov armReach,eax
    .endif
    .if area == 3
        call PatientBody
        call TiltHead
    .else
        call MakeBody
    .endif
    .if gameState == TITLE_SCREEN
        loadi xmm0,-124
        movss basisO,xmm0
        loadi xmm0,1378
        movss basisO[4],xmm0
        loadi xmm0,-26
        movss basisO[8],xmm0
        mov rotSin,0be800000h
        mov rotCos,3f77def6h
    .else
        movaps xmm0,hunter
        movaps basisO,xmm0
        mov eax,dword ptr hunterDir
        mov rotSin,eax
        mov eax,dword ptr hunterDir[4]
        xor eax,80000000h
        mov rotCos,eax
    .endif
    call SetBasis
    invoke TransformBatch,actorStart
    mov ebx,actorStart
    .while ebx < numFaces
        mov esi,ebx
        shl esi,7
        add esi,offset faces
        movss xmm0,real4 ptr [esi+F_N]
        mulss xmm0,shadeSide
        movss xmm1,real4 ptr [esi+F_N+8]
        mulss xmm1,skinTone
        addss xmm0,xmm1
        cvtss2si eax,xmm0
        add eax,62
        .if gameState == TITLE_SCREEN
            sar eax,1
        .elseif area == 3
            or dword ptr [esi+F_FLAGS],LIVE
            .if heldGaze
                add eax,34
            .elseif !torch
                sar eax,1
            .endif
        .endif
        imul eax,10101h
        add eax,3060ah
        .if area == 3
            add eax,000b1dh
        .endif
        .if dword ptr [esi+F_M] == T_LAMP
            mov eax,0e7e7e7h
        .endif
        mov [esi+F_COLOR],eax
        inc ebx
    .endw
    ret
DrawAttendant endp

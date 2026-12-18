; Positional events use the listener's actual right vector and distance.
.data
panScale real4 76.0
earFalloff real4 0.0000028
earsFull real4 128.0
ambientKey dd 47172
.data?
earGain dd ?
earPan dd ?
nextStep dd ?
leftFoot dd ?
heelGain dd ?
heelPan dd ?
screamCooldown dd ?
nextDrop dd ?
nextKnock dd ?
nextBreath dd ?
nextPulse dd ?
soundThreat dd ?
musicLevel dd ?
motionNoise dd ?
.code

Locate proc sx:sdword,sy:sdword
    cvtsi2ss xmm0,sx
    cvtsi2ss xmm1,sy
    subss xmm0,player
    subss xmm1,player[4]
    movaps xmm2,xmm0
    movaps xmm3,xmm1
    mulss xmm2,xmm0
    mulss xmm3,xmm1
    addss xmm2,xmm3
    maxss xmm2,one
    mulss xmm0,cosYaw
    mulss xmm1,sinYaw
    subss xmm0,xmm1
    sqrtss xmm1,xmm2
    divss xmm0,xmm1
    mulss xmm0,panScale
    cvtss2si eax,xmm0
    mov earPan,eax
    mulss xmm2,earFalloff
    addss xmm2,one
    movss xmm0,earsFull
    divss xmm0,xmm2
    cvtss2si eax,xmm0
    mov earGain,eax
    ret
Locate endp

spatialStrike macro initial,final,amp,ms,riseMs,osc:=<SINE>,toneCut:=<0>
    imul eax,earGain,amp
    sar eax,7
    invoke Strike,initial,final,eax,earPan,ms,riseMs,osc,toneCut
endm

Knock proc
    spatialStrike 84,41,13100,1127,1
    spatialStrike 218,178,5320,1781,2
    spatialStrike 362,323,3910,2480,1
    spatialStrike 706,702,1628,1240,7
    spatialStrike 1,1,17400,209,0,HISS,575
    spatialStrike 651,626,19412,1612,7,SCRAPE,63
    ret
Knock endp

Droplet proc
    spatialStrike 568,1537,4230,159,1
    spatialStrike 1493,2985,1660,102,1
    spatialStrike 683,703,1560,346,5
    spatialStrike 23,23,11940,229,4,HISS,421
    ret
Droplet endp

Footfall proc uses ebx
    mov eax,ambientKey
    call Rand32
    mov ambientKey,eax
    and eax,15
    add eax,104
    mov ebx,eax
    xor leftFoot,1
    mov earPan,12
    .if leftFoot
        mov earPan,-12
    .endif
    mov eax,motionNoise
    mov edx,ambientKey
    shr edx,17
    and edx,31
    sub edx,15
    add eax,edx
    mov heelGain,eax
    mov earGain,eax
    mov eax,earPan
    mov heelPan,eax
    spatialStrike ebx,32,3900,262,1
    spatialStrike 65,44,2440,310,4
    spatialStrike 200,61,13300,238,3,HISS,142
    spatialStrike 23,23,5620,82,1,HISS,715
    mov nextStep,29
    .if leftFoot
        mov nextStep,31
    .endif
    .if motionNoise > 128
        mov nextStep,21
    .elseif motionNoise < 55
        mov nextStep,55
    .endif
    ret
Footfall endp

WalkingSounds proc
    .if nextStep
        dec nextStep
        .if nextStep == 15
            mov eax,heelGain
            mov earGain,eax
            mov eax,heelPan
            mov earPan,eax
            spatialStrike 165,73,6500,178,4,HISS,181
            spatialStrike 319,618,1675,192,9,SCRAPE,316
        .endif
    .endif
    .if isWalking
        .if !nextStep
            call Footfall
        .endif
    .else
        .if nextStep > 12
            mov nextStep,12
        .endif
    .endif
    ret
WalkingSounds endp

RandomSounds proc
    .if nextDrop
        dec nextDrop
    .else
        mov eax,ambientKey
        call Rand32
        mov ambientKey,eax
        and eax,127
        add eax,65
        mov nextDrop,eax
        cvtss2si eax,player
        cvtss2si edx,player[4]
        .if sdword ptr eax < -900
            invoke Locate,-2022,1818
        .elseif sdword ptr eax > 900
            invoke Locate,1490,1952
        .elseif sdword ptr edx < 871
            invoke Locate,288,395
        .elseif sdword ptr edx < 3040
            invoke Locate,44,2010
        .else
            invoke Locate,419,3897
        .endif
        call Droplet
    .endif
    .if nextKnock
        dec nextKnock
    .else
        mov eax,ambientKey
        call Rand32
        mov ambientKey,eax
        and eax,511
        add eax,348
        mov nextKnock,eax
        cvtss2si edx,player[4]
        .if sdword ptr edx < 830
            invoke Locate,-215,382
        .elseif edx > 3030
            invoke Locate,-381,3860
        .else
            invoke Locate,-813,1984
        .endif
        call Knock
    .endif
    ret
RandomSounds endp

RoomBed proc
    ; A leaking house current, a low rotating pump and its detuned partials.
    invoke Drone,0,369,1410,-15,SINE,0
    invoke Drone,1,374,864,23,SINE,0
    invoke Drone,2,557,743,-21,SINE,0
    invoke Drone,3,736,526,27,SINE,0
    invoke Drone,4,744,461,-36,SINE,0
    invoke Drone,5,1110,237,17,SINE,0
    invoke Drone,6,1502,109,8,PULSE,0
    invoke Drone,7,29,6435,-14,SCRAPE,17
    invoke Drone,8,1,3025,14,HISS,34
    invoke Locate,1544,1899
    imul eax,earGain,65
    add eax,172
    invoke Drone,9,1,eax,earPan,HISS,306
    invoke Locate,-510,3610
    imul eax,earGain,24
    invoke Drone,10,492,eax,earPan,SINE,0
    imul eax,earGain,14
    invoke Drone,11,1014,eax,earPan,SINE,0
    invoke Locate,-191,331
    imul eax,earGain,5
    invoke Drone,12,1993,eax,earPan,SINE,0
    imul eax,earGain,22
    invoke Drone,13,1954,eax,earPan,SCRAPE,43
    ret
RoomBed endp

Pressure proc uses ebx
    ; Fast panic, slow release. A small second splits into beating strings.
    mov ebx,musicLevel
    .if ebx < soundThreat
        add ebx,5
        cmp ebx,soundThreat
        cmova ebx,soundThreat
    .elseif ebx
        dec ebx
    .endif
    mov musicLevel,ebx
    imul eax,ebx,14
    invoke Drone,14,462,eax,7,SINE,0
    imul eax,ebx,10
    invoke Drone,15,583,eax,-18,SINE,0
    imul eax,ebx,6
    invoke Drone,16,2205,eax,-42,SINE,0
    imul eax,ebx,5
    invoke Drone,17,2329,eax,38,SINE,0
    imul eax,ebx,4
    lea edx,[ebx*2+4174]
    invoke Drone,18,edx,eax,-14,SINE,0
    imul eax,ebx,66
    invoke Drone,19,6413,eax,29,SCRAPE,31
    imul eax,ebx,28
    invoke Drone,20,21,eax,-19,SCRAPE,46
    .if screamCooldown
        dec screamCooldown
    .elseif ebx > 64
        ; Two string partials cross slowly, like a bow slipping on a wet rail.
        invoke Strike,391,784,5700,-59,6420,452,SINE,0
        invoke Strike,418,711,5600,65,6777,614,SINE,0
        invoke Strike,797,1358,2703,-13,3919,226,SINE,0
        invoke Strike,873,1425,19482,32,5340,295,SCRAPE,19
        mov screamCooldown,438
    .endif
    .if nextPulse
        dec nextPulse
        .if nextPulse == 12 && ebx > 20
            imul eax,ebx,24
            invoke Strike,96,39,eax,4,273,6,SINE,0
        .endif
    .elseif ebx > 16
        mov eax,ebx
        shr eax,2
        neg eax
        add eax,61
        mov nextPulse,eax
        imul eax,ebx,48
        invoke Strike,77,32,eax,-9,424,5,SINE,0
        imul eax,ebx,105
        invoke Strike,17,8,eax,0,679,6,HISS,73
    .endif
    .if nextBreath
        dec nextBreath
    .elseif ebx > 49
        imul eax,ebx,223
        invoke Strike,610,389,eax,-7,1203,85,SCRAPE,65
        imul eax,ebx,125
        invoke Strike,1380,1852,eax,38,1164,76,SCRAPE,24
        imul eax,ebx,61
        invoke Strike,13,12,eax,14,886,95,HISS,281
        mov nextBreath,68
    .endif
    ret
Pressure endp

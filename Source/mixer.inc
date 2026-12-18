include events.inc
.data
steelDoor real4 0.089
rubberFlap real4 0.31
.data?
insideMix real4 2 dup(?)
.code
; Attenuate high frequencies through a closed door or curtain. Preserve
; the stereo position of footsteps so that a safe exit can be heard.
ShelterFilter proc uses esi
    mov esi,offset mixBus
    .if !hiddenIn || hiddenIn > 7
        movq xmm0,qword ptr mixBus[CHUNK*2-8]
    .else
        movq xmm0,qword ptr insideMix
        movss xmm2,steelDoor
        .if hiddenIn > 3
            movss xmm2,rubberFlap
        .endif
        splat xmm2
        mov ecx,AUDIOFRAMES
        .repeat
            movq xmm1,qword ptr [esi]
            subps xmm1,xmm0
            mulps xmm1,xmm2
            addps xmm0,xmm1
            movq qword ptr [esi],xmm0
            add esi,8
            dec ecx
        .until zero?
    .endif
    movq qword ptr insideMix,xmm0
    ret
ShelterFilter endp

MixSound proc
    .if !audioReady
        call PrepareWaves
        mov nextDrop,26
        mov nextKnock,131
        mov audioReady,1
    .endif
    .if startChime
        mov nextDrop,26
        mov nextKnock,131
        mov nextStep,0
        mov guardStride,0
        mov doorEcho,0
        mov nextPulse,0
        mov nextBreath,0
        mov screamCooldown,0
        mov musicLevel,0
        mov ambientKey,47172
    .endif
    mov motionNoise,112
    .if sprinting
        mov motionNoise,172
    .elseif quiet
        mov motionNoise,39
    .endif
    mov soundThreat,0
    .if gameState == IN_BATHS
        mov eax,agitation
        .if !hunterState
            ; A first warning in the water, before the attendant starts moving.
            cvtss2si edx,player[4]
            .if sdword ptr edx > 639 && sdword ptr edx < 1213 && playTicks < 751
                sub edx,639
                shr edx,1
                mov eax,85
                cmp edx,eax
                cmovb eax,edx
            .endif
        .endif
        mov soundThreat,eax
    .endif
    call RoomBed
    .if gameState == IN_BATHS
        call WalkingSounds
        call RandomSounds
    .elseif gameState == TITLE_SCREEN
        call RandomSounds
    .endif
    call StorySounds
    call Pressure
    call RenderVoices
    call ReadTrack
    call ShelterFilter
    call Diffuse
    ret
MixSound endp

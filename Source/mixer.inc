include events.inc
.code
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
    call Diffuse
    ret
MixSound endp

; One simulation quantum of stereo at 48 kHz.
AUDIOFRAMES equ 800
CHUNK equ AUDIOFRAMES*4
.data?
mixBuffer dd AUDIOFRAMES dup(?)
.data
audioReady dd 0
include voices.inc
include reverb.inc
include acoustics.inc
.code
MixSound proc
    .if !audioReady
        call PrepareWaves
        mov nextDrop,26
        mov nextKnock,131
        mov audioReady,1
    .endif
    mov motionNoise,112
    mov soundThreat,0
    cvtss2si eax,player[4]
    .if sdword ptr eax > 603 && sdword ptr eax < 1191
        sub eax,603
        shr eax,1
        cmp eax,114
        jbe inRange
        mov eax,114
    inRange:
        mov soundThreat,eax
    .endif
    call RoomBed
    call WalkingSounds
    call RandomSounds
    call Pressure
    call RenderVoices
    call Diffuse
    ret
MixSound endp

; Workstations are targets in the room, not buttons in the interface.
; Each row contains (x, y, reach) in cm, in order of interaction ID.
.data
archiveJobs dd -1530,2350,259, 588,4310,214, 1250,4310,214, 1912,4310,214, -1610,4430,220
.data?
jobTable dd ?
numJobs dd ?
.code

ResetFloor proc
    call ResetPlayer
    call ResetHunter
    mov isWalking,0
    mov areaTime,0
    mov sceneTicks,0
    mov jobFlags,0
    mov station,-1
    mov inspection,0
    mov workHint,0
    mov workDelay,0
    mov zoneBits,0
    mov hiddenIn,0
    mov coverDoor,0
    mov coverSeen,0
    mov coverTime,0
    mov chaseTime,0
    mov lampExposure,0
    mov nearValve,-1
    mov operating,-1
    mov crank,0
    mov blackout,0
    mov gateFlash,0
    mov stunned,0
    mov scareTicks,0
    mov hintTicks,0
    ret
ResetFloor endp

EnterFloor proc idx:dword
    invoke LoadLevel,idx
    call ResetFloor
    mov eax,area
    bts visited,eax
    xorps xmm0,xmm0
    movaps player,xmm0
    loadi xmm0,160
    movss player[4],xmm0
    call UpdateYaw
    mov doorSound,1
    mov jobTable,offset archiveJobs
    mov numJobs,5
    invoke PlayTrack,0,0
    ret
EnterFloor endp

ReachStation proc uses esi ebx
    mov station,-1
    mov esi,jobTable
    xor ebx,ebx
    .while ebx < numJobs
        cvtsi2ss xmm0,dword ptr [esi]
        cvtsi2ss xmm1,dword ptr [esi+4]
        subss xmm0,player
        subss xmm1,player[4]
        movaps xmm2,xmm0
        movaps xmm3,xmm1
        mulss xmm2,xmm0
        mulss xmm3,xmm1
        addss xmm2,xmm3
        sqrtss xmm2,xmm2
        cvtsi2ss xmm4,dword ptr [esi+8]
        comiss xmm2,xmm4
        ja notHere
        mulss xmm0,sinYaw
        mulss xmm1,cosYaw
        addss xmm0,xmm1
        mulss xmm2,faceLimit
        comiss xmm0,xmm2
        jb notHere
        mov station,ebx
        ret
    notHere:
        add esi,12
        inc ebx
    .endw
    ret
ReachStation endp

ComeHome proc
    invoke LoadLevel,0
    call ResetFloor
    call UpdateYaw
    mov gameState,ESCAPED
    mov exitChime,1
    inc winCount
    ret
ComeHome endp

Develop proc
    .if !station
        .if (actions & USE_KEY) && (!torch || (jobFlags & 1))
            .if !(jobFlags & 1)
                mov menuSound,1
            .endif
            or jobFlags,1
            or artSeen,1
            mov inspection,1
        .endif
    .elseif pressed & USE_KEY
        .if station == 4
            .if jobFlags & 2
                call ComeHome
            .else
                mov doorSound,2
            .endif
        .elseif station < 4 && (jobFlags & 1) && !(jobFlags & 2)
            mov doorSound,1
            .if station == 2
                or jobFlags,2
                mov workDelay,189
                mov workHint,1
                mov frightSide,-1
                mov scareTicks,42
                mov scareType,2
                mov frightVoice,2
            .else
                inc mistakes
                mov workDelay,116
                mov workHint,2
                mov doorSound,2
                mov blackout,21
            .endif
        .endif
    .endif
    ret
Develop endp

Jobs proc
    inc areaTime
    mov inspection,0
    .if scareTicks
        dec scareTicks
    .endif
    .if workDelay
        dec workDelay
    .endif
    call ReachStation
    .if station != -1 && !(actions & MAP_KEY)
        mov ecx,station
        bts zoneBits,ecx
        call Develop
    .endif
    ret
Jobs endp

; With a white lamp aimed at undeveloped paper the wet emulsion
; reflects the beam. The contact sheet appears under the red lamp.
WorkMesh proc
    .if area == 1
        .if torch && !(jobFlags & 1)
            plate -1626,2356,138,192,0,128,T_GAUZE,0,0
        .elseif jobFlags & 2
            brick 1206,4231,128,1294,4305,155,T_STEEL
            brick 1213,4230,134,1287,4232,148,T_INK
            brick 1241,4224,136,1259,4231,143,T_GOLD
        .endif
    .endif
    ret
WorkMesh endp

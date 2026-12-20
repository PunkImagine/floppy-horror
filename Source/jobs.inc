; Workstations are targets in the room, not buttons in the interface.
; Each row contains x, y, reach in cm, and a legend index.
GateState proto :dword
.data
archiveJobs dd -1530,2350,259,0, 588,4310,214,1, 1250,4310,214,1, 1912,4310,214,1, -1610,4430,220,2
receiverJobs dd -1610,990,249,0, -1775,4282,269,1, 1703,218,269,2, 180,4282,269,3, -406,3150,220,4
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
    mov hideCount,0
    mov whistleDelay,0
    mov hornTone,0
    mov waveAge,0
    mov waterBand,0
    mov tideSignal,0
    mov underTime,0
    mov towLength,0
    mov floatClock,0
    mov minute,15
    mov dword ptr stripRow,0c060a040h
    mov stripChoice,0
    mov onClock,0
    mov lastGlimpse,0
    mov heldGaze,0
    mov photoFlash,0
    mov shutter,0
    mov station,-1
    mov inspection,0
    mov workHint,0
    mov workDelay,0
    tally mov zoneBits,0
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
ifndef GAME_ONLY
    mov eax,area
    bts visited,eax
endif
    xorps xmm0,xmm0
    movaps player,xmm0
    loadi xmm0,160
    movss player[4],xmm0
    call UpdateYaw
    mov doorSound,1
    .if area == 1
        mov jobTable,offset archiveJobs
        mov numJobs,5
        mov legendWords,offset officeLegend
        mov legendSize,3
        invoke PlayTrack,0,0
    .elseif area == 2
        mov jobTable,offset receiverJobs
        mov numJobs,5
        mov legendWords,offset signalLegend
        mov legendSize,5
        mov refuges,offset receiverHides
        mov hideCount,3
    .elseif area == 3
        mov jobTable,offset therapyJobs
        mov numJobs,5
        mov legendWords,offset wardLegend
        mov legendSize,5
    .elseif area == 4
        mov jobTable,offset electricJobs
        mov numJobs,6
        mov legendWords,offset mainsLegend
        mov legendSize,6
        mov refuges,offset electricHides
        mov hideCount,3
        invoke GateState,0
    .elseif area == 5
        mov jobTable,offset tideJobs
        mov numJobs,6
        mov legendWords,offset tideLegend
        mov legendSize,6
        invoke PlayTrack,4,-12
    .elseif area == 6
        mov jobTable,offset rescueJobs
        mov numJobs,5
        mov legendWords,offset rescueLegend
        mov legendSize,5
    .elseif area == 7
        mov jobTable,offset fileJobs
        mov numJobs,5
        mov legendWords,offset fileLegend
        mov legendSize,5
        mov refuges,offset fileHides
        mov hideCount,3
    .elseif area == 8
        mov jobTable,offset cashJobs
        mov numJobs,5
        mov legendWords,offset cashLegend
        mov legendSize,5
    .endif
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
        .if area == 3 && ebx >= 1 && ebx <= 3
            mov station,ebx
            ret
        .endif
        mulss xmm0,sinYaw
        mulss xmm1,cosYaw
        addss xmm0,xmm1
        mulss xmm2,faceLimit
        comiss xmm0,xmm2
        jb notHere
        mov station,ebx
        ret
    notHere:
        add esi,16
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
    tally inc winCount
    ret
ComeHome endp

Develop proc
    .if !station
        .if (actions & USE_KEY) && (!torch || (jobFlags & 1))
            .if !(jobFlags & 1)
                mov menuSound,1
            .endif
            or jobFlags,1
            tally or artSeen,1
            mov inspection,1
        .endif
    .elseif pressed & USE_KEY
        .if station == 4
            .if jobFlags & 2
                invoke EnterFloor,2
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
                tally inc mistakes
                mov workDelay,116
                mov workHint,2
                mov doorSound,2
                mov blackout,21
            .endif
        .endif
    .endif
    ret
Develop endp

ListenLine proc
    .if !station && (actions & USE_KEY)
        .if !(jobFlags & 1)
            or jobFlags,1
            tally or artSeen,2
            invoke PlayTrack,1,12
        .endif
        mov inspection,2
    .elseif station == 4 && (pressed & USE_KEY)
        .if jobFlags == 15
            invoke EnterFloor,3
        .else
            mov doorSound,2
        .endif
    .elseif station >= 1 && station <= 3 && (pressed & WHISTLE_KEY)
        ; The wired horns always carry a signal even while a second
        ; defensive whistle is unavailable.
        mov whistleSound,1
        mov valveNoise,52
        mov ecx,station
        bt jobFlags,ecx
        jc done
        dec ecx
        bt jobFlags,ecx
        jnc crossed
        inc ecx
        bts jobFlags,ecx
        mov hornTone,ecx
        mov workDelay,224
        mov workHint,1
        .if ecx == 1
            ; The operator heard the west bell from behind the bass trap.
            loadi xmm0,-551
            movss hunter,xmm0
            loadi xmm0,1560
            movss hunter[4],xmm0
            movaps xmm0,player
            movaps hunterGoal,xmm0
            mov hunterState,2
            mov hunterAlert,220
            mov blackout,23
            tally inc huntEvents
        .endif
        ret
    crossed:
        mov workDelay,128
        mov workHint,2
        mov hornTone,4
        tally inc mistakes
    .endif
done:
    ret
ListenLine endp

include shutter.inc
include electric.inc
include tide.inc
include lifeline.inc
include imprint.inc
include closing.inc

Jobs proc
    inc areaTime
    mov inspection,0
    .if photoFlash
        dec photoFlash
    .endif
    .if area == 3
        call Spotlight
    .elseif area == 5
        call FloodControl
    .elseif area == 6
        call TowLine
    .elseif area == 7
        call MatSensor
    .elseif area == 4 && leverTime
        dec leverTime
        .if !leverTime
            invoke GateState,1
        .endif
    .endif
    .if scareTicks
        dec scareTicks
    .endif
    .if workDelay
        dec workDelay
    .endif
    .if hiddenIn
        mov station,-1
    .else
        call ReachStation
    .endif
    .if area == 8
        call ClockSight
    .endif
    .if station != -1 && !(actions & MAP_KEY)
ifndef GAME_ONLY
        mov ecx,station
        bts zoneBits,ecx
endif
        .if area == 1
            call Develop
        .elseif area == 2
            call ListenLine
        .elseif area == 3
            call ExposePlate
        .elseif area == 4
            call SwitchCabinet
        .elseif area == 5
            call ReadTide
        .elseif area == 6
            call CastOff
        .elseif area == 7
            call FileCopy
        .elseif area == 8
            call PayOut
        .endif
    .endif
    ret
Jobs endp

; With a white lamp aimed at undeveloped paper the wet emulsion
; reflects the beam. The contact sheet appears under the red lamp.
WorkMesh proc uses ebx esi edi
    .if area == 1
        .if torch && !(jobFlags & 1)
            plate -1626,2356,138,192,0,128,T_GAUZE,0,0
        .elseif jobFlags & 2
            brick 1206,4231,128,1294,4305,155,T_STEEL
            brick 1213,4230,134,1287,4232,148,T_INK
            brick 1241,4224,136,1259,4231,143,T_GOLD
        .endif
    .elseif area == 2
        mov esi,offset receiverJobs+16
        mov ebx,1
        .repeat
            mov edi,T_EMBER
            bt jobFlags,ebx
            jnc needsCall
            mov edi,T_FLUOR
        needsCall:
            mov eax,[esi]
            mov edx,[esi+4]
            .if ebx == 2
                sub eax,112
                sub edx,46
            .else
                add eax,112
                add edx,45
            .endif
            invoke Tube,eax,edx,178,eax,edx,188,8,7,10,edi
            add esi,16
            inc ebx
        .until ebx > 3
    .elseif area == 4
        call CircuitMesh
    .elseif area == 5
        call WaterMesh
    .elseif area == 6
        call RescueMesh
    .elseif area == 7
        call ImprintMesh
    .elseif area == 8
        call TicketMesh
    .endif
    ret
WorkMesh endp

; Diagnostic mode only. Repeat actual input routes without repairing state
; between runs. Log each pose for an independent collision check.
.data
poseName db "motion.bin",0
boxName db "walls.bin",0
gridName db "grid.bin",0
resultsName db "totals.bin",0
fluxFileName db "waves.bin",0
phasesName db "phases.bin",0
skinFileName db "visible.bin",0
zoneName db "zones.bin",0
floorName db "floors.bin",0
eventName db "events.bin",0
focusName db "focus.bmp",0
helpName db "help.bmp",0
quitName db "quit.bmp",0
align 4
menuRoute label dword
    stepInput 30,0,0,0,titleName
    stepInput 8,2,0,0,focusName
    stepInput 1,0
    stepInput 20,ENTER_KEY,0,0,helpName
    stepInput 1,0
    stepInput 1,ENTER_KEY
    stepInput 1,0
    stepInput 8,4,0,0,quitName
    stepInput 1,0
    stepInput 1,8
    stepInput 1,0
    stepInput 1,ENTER_KEY
    stepInput 30,0,0,0,standName
    stepInput 43,1,0,-36,walkName
    stepInput 65,1,0,36
    stepInput 42,4,-234,-12,closeName
    dd 0
edgeRoute label dword
    stepInput 62,0,0,0,titleName
    stepInput 1,ENTER_KEY
    stepInput 30,0,0,0,standName
    stepInput 81,2,0,1207
    stepInput 100,10,-461,-1810
    stepInput 100,5,936,1072
    stepInput 87,2,-475,-399
    stepInput 216,8
    stepInput 311,5,0,401
    stepInput 79,2,338,-850
    stepInput 180,33,-583,26
    stepInput 109,9,180,476
    stepInput 298,513,-337,47
    stepInput 81,12,71,-77
    stepInput 145,1,825,1128
    stepInput 55,4,0,-453
    stepInput 112,33,667
    stepInput 56,512,228,417
    stepInput 100,1,1327,-1542,walkName
    stepInput 400,1,0,0,nearName
    stepInput 590,10,-316,610
    stepInput 277,33,38
    stepInput 220,5,-358,-412
    stepInput 400,16,1015
    stepInput 266,1,-912,21,closeName
    ; Wait out two patrols in cover. Walk clear of the corner, then call
    ; the attendant into the doorway. Enter only restarts after a loss.
    stepInput 8400,0,0,1207
    stepInput 82,1,1159,-528,doorName
    stepInput 104,1,-668,0,basinName
    stepInput 1,WHISTLE_KEY
    stepInput 917,0
    stepInput 40,33,-515
    stepInput 643,0,0,0,lostName
    stepInput 1,ENTER_KEY,0,0,resetName
    dd 0
cornerRoute label dword
    ; Hide between a tiled pier and the east wall, then make noise.
    stepInput 58,0,0,0,titleName
    stepInput 1,ENTER_KEY
    stepInput 20,0,0,0,standName
    stepInput 70,8,0,0,walkName
    stepInput 82,1,0,0,closeName
    stepInput 3490,0,-1337,0,nearName
    stepInput 1,WHISTLE_KEY
    stepInput 2550,0,0,0,lostName
    stepInput 2,RESTART_KEY,0,0,resetName
    dd 0
diveRoute label dword
    ; Reach the dormant attendant's position before the lights go out.
    stepInput 58,0,0,0,titleName
    stepInput 1,ENTER_KEY
    stepInput 325,1,0,0,standName
    stepInput 193,4,0,0,walkName
    stepInput 458,1,0,0,closeName
    stepInput 123,8
    stepInput 350,0,0,0,roomName
    stepInput 1,0
    stepInput 166,0,616,0,chaseName
    stepInput 620,0,0,0,lostName
    stepInput 2,RESTART_KEY,0,0,resetName
    dd 0
include orders.inc
series label dword
    dd offset finishRoute,offset lossRoute+24,offset journeyRoute+24,offset edgeRoute+24
    dd offset routeBAC,offset lossRoute+24,offset routeACB,offset edgeRoute+24
    dd offset routeCAB,offset lossRoute+24,offset routeCBA,offset edgeRoute+24
    repeat 2
        dd offset finishRoute+24,offset lossRoute+24,offset journeyRoute+24,offset edgeRoute+24
    endm
    dd 0
.data?
seriesIndex dd ?
seriesEnd dd ?
poseHandle dd ?
eventHandle dd ?
zoneHandle dd ?
skinHandle dd ?
skinStamp dd 2 dup(?)
skinFrame db 32 dup(?)
skinCount dd SKIN_COUNT dup(?)
fieldCount dd FIELD_COUNT dup(?)
eventRecord dd 16 dup(?)
poseRecord dd 16 dup(?)
faults dd ?
firstFault dd ?
totalChecks dd ?
maxStall dd ?
auditCounts dd 16 dup(?)
.code

SeriesLength proc uses esi ebx
    mov esi,offset series
    xor edx,edx
    .while dword ptr [esi]
        mov ebx,[esi]
        .while word ptr [ebx]
            .if word ptr [ebx] == 65535
                mov ebx,[ebx+8]
            .endif
            movzx eax,word ptr [ebx]
            add edx,eax
            add ebx,INPUT_BYTES
        .endw
        add esi,4
    .endw
    mov seriesIndex,offset series+4
    mov seriesEnd,esi
    mov route,offset finishRoute
    mov routeTicks,edx
    ret
SeriesLength endp

; Runtime meshes must only write after the baked faces. Compare all
; fields, including coordinates that may only appear in the reflection.
CompareStatic proc uses esi edi
    mov esi,offset faces
    mov edi,savedStatic
    imul ecx,numStatic,F_SIZE/4
    repe cmpsd
    ret
CompareStatic endp

BeginAudit proc uses ebx esi edi
    call CompareStatic
    jne Fatal
    xor byte ptr faces[F_SIZE+F_U+6],1
    call CompareStatic
    je Fatal
    xor byte ptr faces[F_SIZE+F_U+6],1
    .if mode == 't'
        invoke OpenOutput,addr fluxFileName
        mov ebx,eax
        invoke OutputBytes,ebx,offset fluxFrames,sizeof fluxFrames
        invoke CloseHandle,ebx
        invoke OpenOutput,addr phasesName
        mov ebx,eax
        push tick
        mov tick,0
        .repeat
            call WaterLight
            invoke OutputBytes,ebx,offset currentLight,sizeof currentLight
            inc tick
        .until tick >= FIELD_FRAMES*8
        pop tick
        invoke CloseHandle,ebx
    .endif
    invoke OpenOutput,addr gridName
    mov ebx,eax
    invoke OutputBytes,ebx,offset grid,CELLS
    invoke CloseHandle,ebx
    invoke OpenOutput,addr boxName
    mov ebx,eax
    imul eax,numBoxes,B_SIZE
    invoke OutputBytes,ebx,offset boxes,eax
    invoke CloseHandle,ebx
    invoke OpenOutput,addr floorName
    mov ebx,eax
    xor edi,edi
    .repeat
        mov esi,snapshots[edi*4]
        invoke OutputBytes,ebx,esi,20
        imul eax,dword ptr [esi],F_SIZE
        lea edx,[esi+eax+20]
        imul eax,dword ptr [esi+4],B_SIZE
        invoke OutputBytes,ebx,edx,eax
        imul eax,dword ptr [esi],F_SIZE
        lea edx,[esi+eax+20]
        imul eax,dword ptr [esi+4],B_SIZE
        add edx,eax
        imul eax,dword ptr [esi+8],L_SIZE
        add edx,eax
        mov eax,[esi+12]
        lea edx,[edx+eax*4]
        invoke OutputBytes,ebx,edx,CELLS
        inc edi
    .until edi >= LEVELS
    invoke CloseHandle,ebx
    invoke OpenOutput,addr skinFileName
    mov skinHandle,eax
    invoke OpenOutput,addr zoneName
    mov zoneHandle,eax
    invoke OpenOutput,addr poseName
    mov poseHandle,eax
    invoke OpenOutput,addr eventName
    mov eventHandle,eax
    ret
BeginAudit endp

; Only the unobstructed central view, with the first surface selected
; by the real depth test. No evidence through overlays or closed doors.
VisibleSurfaces proc uses esi edi ebx,pName:dword
    .if gameState != IN_BATHS || (actions & MAP_KEY) || inspection || hiddenIn || blackout
        ret
    .endif
    mov eax,tick
    mov skinStamp,eax
    mov eax,area
    mov skinStamp[4],eax
    mov edi,offset skinFrame
    xor eax,eax
    mov ecx,8+SKIN_COUNT+FIELD_COUNT
    rep stosd
    mov edi,offset skinFrame
    mov esi,pName
    mov ecx,31
    .repeat
        lodsb
        stosb
        test al,al
        jz countRays
        dec ecx
    .until zero?
countRays:
    mov ebx,SWIDTH*82
    .repeat
        cmp dword ptr zBuffer[ebx*4],0
        jle hiddenFace
        mov edi,faceIds[ebx*4]
        mov eax,[edi+F_FLAGS]
        .if eax & SURGE
            shr eax,16
            and eax,3
            inc fieldCount[eax*4]
        .endif
        mov eax,[edi+F_M]
        sub eax,T_SKIN
        cmp eax,SKIN_COUNT
        jae hiddenFace
        inc skinCount[eax*4]
    hiddenFace:
        inc ebx
    .until ebx >= SWIDTH*417
    invoke OutputBytes,skinHandle,offset skinStamp,40+SKIN_COUNT*4+FIELD_COUNT*4
    ret
VisibleSurfaces endp

RecordFault proc
    inc faults
    .if !firstFault
        mov eax,tick
        mov firstFault,eax
    .endif
    ret
RecordFault endp

eventValue macro idx,field
    mov eax,field
    mov eventRecord[4*idx],eax
endm

AuditStep proc
    inc totalChecks
    movaps xmm0,player
    call Blocked
    jnc legalPlayer
    call RecordFault
legalPlayer:
    .if hunterState
        push bodyR
        mov eax,guardRadius
        mov bodyR,eax
        movaps xmm0,hunter
        call Blocked
        pop bodyR
        jnc legalHunter
        call RecordFault
    .endif
legalHunter:
    mov eax,stallFrames
    .if eax > maxStall
        mov maxStall,eax
    .endif
    mov eax,tick
    mov poseRecord,eax
    mov eax,gameState
    mov poseRecord[4],eax
    mov eax,actions
    mov poseRecord[8],eax
    mov eax,playTicks
    mov poseRecord[12],eax
    movq xmm0,qword ptr player
    movq qword ptr poseRecord[16],xmm0
    movq xmm0,qword ptr hunter
    movq qword ptr poseRecord[24],xmm0
    mov eax,hunterState
    mov poseRecord[32],eax
    mov eax,hunterSeen
    mov poseRecord[36],eax
    mov eax,hunterHeard
    mov poseRecord[40],eax
    mov eax,hunterNext
    mov poseRecord[44],eax
    mov eax,valveMask
    mov poseRecord[48],eax
    mov eax,huntFailures
    mov poseRecord[52],eax
    mov eax,stamina
    mov poseRecord[56],eax
    mov eax,stunned
    mov poseRecord[60],eax
    invoke OutputBytes,poseHandle,offset poseRecord,64
    eventValue 0,choice
    eventValue 1,helpPage
    eventValue 2,torch
    eventValue 3,hiddenIn
    eventValue 4,coverSeen
    eventValue 5,coverDoor
    eventValue 6,coverTime
    eventValue 7,scareType
    eventValue 8,scareTicks
    eventValue 9,scareCount
    eventValue 10,runSeed
    eventValue 11,lampExposure
    eventValue 12,chaseTime
    eventValue 13,sprinting
    eventValue 14,quiet
    eventValue 15,lossReason
    invoke OutputBytes,eventHandle,offset eventRecord,64
    eventValue 0,area
    eventValue 1,areaTime
    eventValue 2,jobFlags
    eventValue 3,station
    eventValue 4,inspection
    eventValue 5,visited
    eventValue 6,artSeen
    eventValue 7,tapeMask
    eventValue 8,zoneBits
    eventValue 9,mistakes
    eventValue 10,trackHeard
    eventValue 11,trackHash
    eventValue 12,trackIndex
    eventValue 13,heldGaze
    eventValue 14,workDelay
    eventValue 15,yaw
    invoke OutputBytes,zoneHandle,offset eventRecord,64
    ret
AuditStep endp

auditValue macro idx,field
    mov eax,field
    mov auditCounts[4*idx],eax
endm

EndAudit proc uses ebx
    invoke CloseHandle,poseHandle
    invoke CloseHandle,eventHandle
    invoke CloseHandle,zoneHandle
    invoke CloseHandle,skinHandle
    auditValue 0,totalChecks
    auditValue 1,faults
    auditValue 2,firstFault
    auditValue 3,maxStall
    auditValue 4,huntFailures
    auditValue 5,huntSteps
    auditValue 6,huntEvents
    auditValue 7,winCount
    auditValue 8,lostCount
    auditValue 9,restartCount
    auditValue 10,whistles
    auditValue 11,turnEvents
    auditValue 12,mixOverflow
    auditValue 13,dropped
    auditValue 14,mapFree
    auditValue 15,endLux
    invoke OpenOutput,addr resultsName
    mov ebx,eax
    invoke OutputBytes,ebx,offset auditCounts,64
    invoke CloseHandle,ebx
    ret
EndAudit endp

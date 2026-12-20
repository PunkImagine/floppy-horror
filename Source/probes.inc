include routes.inc
.data
allowedFlags db "-test",0,"-hall",0,"-screen",0,"-pace",0,"-vsync",0,"-west",0,"-east",0,"-north",0,"-replay",0
             db "-loss",0,"-finish",0,"-journey",0,"-bounds",0,"-corner",0,"-dive",0,"-marathon",0,"-ui",0,"-off",0
             db "-ambush",0,"-kiting",0,"-ghost",0,"-interiors",0,0
rateName db "timing.bin",0
grabName db "grab.bmp",0
sinkName db "sink.bmp",0
vision1 db "visitor.bmp",0
vision2 db "hand.bmp",0
vision3 db "throat.bmp",0
visionFiles dd offset vision1,offset vision2,offset vision3
soundName db "sound.wav",0
statName db "stats.bin",0
bmpHeader db "BM"
dd 54+NPIX*4,0,54
waveHeader db "RIFF"
waveLength dd 36+180*CHUNK
db "WAVEfmt "
dd 16
dw 1,2
dd 48000,192000
dw 4,16
db "data"
waveSize dd 180*CHUNK
.data?
refreshRate dd ?
lastFrameUS dd ?
frameTime dd ?
timeFile dd ?
caughtSaved dd ?
waveFile dd ?
startMeasure dq ?
statistics label dword
runTime dd ?
rendered dd ?
initTime dd ?
statFaces dd ?
statPolys dd ?
statBumps dd ?
statMoves dd ?
statW dd ?
statH dd ?
statAudio dd ?
statInterrupted dd ?
statEnd label dword
.code
ParseMode proc uses esi edi
    invoke GetCommandLineA
    mov esi,eax
    .if byte ptr [esi] == 34
        inc esi
        .while byte ptr [esi] && byte ptr [esi] != 34
            inc esi
        .endw
        .if byte ptr [esi]
            inc esi
        .endif
    .else
        .while byte ptr [esi] > 32
            inc esi
        .endw
    .endif
    .while byte ptr [esi] == 32
        inc esi
    .endw
    .if byte ptr [esi]
        mov edi,offset allowedFlags
        .while byte ptr [edi]
            xor ecx,ecx
            .while byte ptr [edi+ecx]
                mov al,[edi+ecx]
                .break .if al != byte ptr [esi+ecx]
                inc ecx
            .endw
            .if !byte ptr [edi+ecx] && !byte ptr [esi+ecx]
                movzx eax,byte ptr [esi+1]
                mov mode,eax
                ret
            .endif
            .while byte ptr [edi]
                inc edi
            .endw
            inc edi
        .endw
        invoke ExitProcess,2
    .endif
    ret
ParseMode endp

DumpFrame proc uses ebx,filename:dword
    invoke VisibleSurfaces,filename
    invoke OpenOutput,filename
    mov ebx,eax
    invoke OutputBytes,ebx,offset bmpHeader,14
    invoke OutputBytes,ebx,offset bmi,40
    invoke OutputBytes,ebx,offset frame,NPIX*4
    invoke CloseHandle,ebx
    ret
DumpFrame endp

RunProbe proc
    invoke ElapsedUS,addr startup
    mov initTime,eax
    call OpenDisplay
    invoke GetDeviceCaps,hDC,116
    mov refreshRate,eax
    call OpenSound
    mov eax,prepared
    mov statAudio,eax
    call SelectRoute
    call BeginAudit
    .if route == offset shortRoute || route == offset hallRoute || mode == 'w' || mode == 'e' || mode == 'n' || mode == 'o'
        mov actions,ENTER_KEY
        call UpdateWorld
        mov actions,0
    .endif
    imul eax,routeTicks,CHUNK
    mov waveSize,eax
    add eax,36
    mov waveLength,eax
    invoke OpenOutput,addr rateName
    mov timeFile,eax
    invoke OutputBytes,timeFile,offset refreshRate,4
    invoke OpenOutput,addr soundName
    mov waveFile,eax
    invoke OutputBytes,waveFile,offset waveHeader,44
    invoke QueryPerformanceCounter,addr startMeasure
    .repeat
        call PumpMessages
        .if mode == 's' || mode == 'p'
            invoke GetLastInputInfo,addr lastInput
            mov eax,lastInput[4]
            .if eax != firstInput || !running
                mov statInterrupted,1
                .break
            .endif
        .endif
        call ReadEntry
        call StepGame
        call AuditStep
        .if (mode == 'f' || mode == 'g' || mode == 'j' || mode == 'r') && (area == 0 || area == 8) && scareTicks == 19 && gameState == IN_BATHS
            call DrawFrame
            .if area == 8
                invoke DumpFrame,offset lastScareName
            .else
                mov eax,scareType
                invoke DumpFrame,visionFiles[eax*4-4]
            .endif
        .endif
        .if tick <= 2
            call QueueSound
        .endif
        .if mode == 'l' && hunterSeen && hunterDistance < 281 && !caughtSaved
            call DrawFrame
            invoke DumpFrame,offset caughtName
            mov caughtSaved,1
        .endif
        .if (mode == 'l' || mode == 'b' || mode == 'c' || mode == 'd' || mode == 'a' || mode == 'k') && gameState == CAUGHT
            .if sceneTicks == 10
                call DrawFrame
                invoke DumpFrame,offset grabName
            .elseif sceneTicks == 44
                call DrawFrame
                invoke DumpFrame,offset sinkName
            .endif
        .endif
        .if !sampleOnly || !entryTicks || !(tick & 15)
            call DrawFrame
            call CompareStatic
            jne staticChanged
            call Present
            invoke ElapsedUS,addr startMeasure
            mov edx,eax
            sub edx,lastFrameUS
            mov frameTime,edx
            mov lastFrameUS,eax
            invoke OutputBytes,timeFile,offset frameTime,4
            inc rendered
        .endif
        invoke OutputBytes,waveFile,offset mixBuffer,CHUNK
        .if !entryTicks
            call TraceEntry
            .if entryFile
                invoke DumpFrame,entryFile
            .endif
        .endif
        mov eax,tick
    .until eax >= routeTicks
    invoke ElapsedUS,addr startMeasure
    mov runTime,eax
    invoke CloseHandle,timeFile
    invoke CloseHandle,waveFile
    invoke CloseHandle,traceFile
    invoke CloseHandle,gameFile
    mov eax,targetW
    mov statW,eax
    mov eax,targetH
    mov statH,eax
    call CloseDisplay
    call CloseSound
    call EndAudit
    mov eax,numFaces
    mov statFaces,eax
    mov eax,numPolys
    mov statPolys,eax
    mov eax,bumps
    mov statBumps,eax
    mov eax,moves
    mov statMoves,eax
    invoke OpenOutput,addr statName
    mov waveFile,eax
    invoke OutputBytes,waveFile,offset statistics,statEnd-statistics
    invoke CloseHandle,waveFile
    ret
staticChanged:
    invoke ExitProcess,14
RunProbe endp

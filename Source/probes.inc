include routes.inc
.data
allowedFlags db "-test",0,"-hall",0,"-screen",0,"-pace",0,"-west",0,"-east",0,"-north",0
             db "-loss",0,"-finish",0,"-journey",0,"-bounds",0,"-marathon",0,0
rateName db "timing.bin",0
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
frameTimes dd 495 dup(?)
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
    .if mode != 'l' && mode != 'f' && mode != 'j' && mode != 'm' && mode != 'b'
        mov actions,ENTER_KEY
        call UpdateWorld
        mov actions,0
    .endif
    imul eax,routeTicks,CHUNK
    mov waveSize,eax
    add eax,36
    mov waveLength,eax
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
        .if tick <= 2
            call QueueSound
        .endif
        .if mode == 'l' && hunterSeen && hunterDistance < 281 && !caughtSaved
            call DrawFrame
            invoke DumpFrame,offset caughtName
            mov caughtSaved,1
        .endif
        .if !sampleOnly || !entryTicks || !(tick & 15)
            call DrawFrame
            call Present
            .if rendered < 495
                invoke ElapsedUS,addr startMeasure
                mov ecx,rendered
                mov edx,eax
                sub edx,lastFrameUS
                mov frameTimes[ecx*4],edx
                mov lastFrameUS,eax
            .endif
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
    invoke OpenOutput,addr rateName
    mov waveFile,eax
    invoke OutputBytes,waveFile,offset refreshRate,4
    mov ecx,rendered
    .if ecx > 495
        mov ecx,495
    .endif
    shl ecx,2
    invoke OutputBytes,waveFile,offset frameTimes,ecx
    invoke CloseHandle,waveFile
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
RunProbe endp

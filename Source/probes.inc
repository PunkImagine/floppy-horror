.data
standName db "stand.bmp",0
walkName db "walk.bmp",0
closeName db "close.bmp",0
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
statEnd label dword
.code
ParseMode proc uses esi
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
    .if byte ptr [esi] == '-'
        movzx eax,byte ptr [esi+1]
        mov mode,eax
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
    invoke OpenOutput,addr soundName
    mov waveFile,eax
    invoke OutputBytes,waveFile,offset waveHeader,44
    invoke QueryPerformanceCounter,addr startMeasure
    .repeat
        .if tick == 30
            mov actions,1
        .elseif tick == 105
            mov actions,4
        .elseif tick == 165
            mov actions,0
        .endif
        call StepGame
        call DrawFrame
        inc rendered
        invoke OutputBytes,waveFile,offset mixBuffer,CHUNK
        .if tick == 5
            invoke DumpFrame,offset standName
        .elseif tick == 65
            invoke DumpFrame,offset walkName
        .elseif tick == 170
            invoke DumpFrame,offset closeName
        .endif
    .until tick >= 180
    invoke ElapsedUS,addr startMeasure
    mov runTime,eax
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

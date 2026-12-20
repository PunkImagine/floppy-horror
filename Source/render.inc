.data?
align 16
savedWalker real4 4 dup(?)
.code
DrawBand proc uses ebx,workerID:dword
    mov eax,workerID
    imul eax,imageH
    mov ebx,eax
    add eax,imageH
    shr ebx,3
    shr eax,3
    push eax
    invoke RasterBand,ebx,eax
    pop eax
    invoke ShadeBand,ebx,eax
    ret
DrawBand endp

Worker proc uses esi,workerID:dword
    mov esi,workerID
    .repeat
        invoke WaitForSingleObject,startEvents[esi*4],-1
        invoke DrawBand,esi
        invoke SetEvent,doneEvents[esi*4]
    .until 0
    xor eax,eax
    ret
Worker endp

StartWorkers proc uses esi
    call MakeFog
    call MakeFilm
    xor esi,esi
    .repeat
        invoke CreateEventA,0,0,0,0
        test eax,eax
        jz Fatal
        mov startEvents[esi*4],eax
        invoke CreateEventA,0,0,0,0
        test eax,eax
        jz Fatal
        mov doneEvents[esi*4],eax
        invoke CreateThread,0,0,offset Worker,esi,0,0
        test eax,eax
        jz Fatal
        invoke CloseHandle,eax
        inc esi
    .until esi >= NWORK-1
    ret
StartWorkers endp

DrawPass proc uses esi
    call MakeCamera
    call ProjectWorld
    xor esi,esi
    .repeat
        invoke SetEvent,startEvents[esi*4]
        inc esi
    .until esi >= NWORK-1
    invoke DrawBand,NWORK-1
    invoke WaitForMultipleObjects,NWORK-1,offset doneEvents,1,-1
    ret
DrawPass endp

DrawFrame proc
    call LightSetting
    .if area == 5 || area == 6
        call WaterLight
    .endif
    .if gameState == ESCAPED || (gameState == IN_BATHS && hiddenIn)
        movaps xmm0,player
        movaps savedWalker,xmm0
        push yaw
        push pitch
        push bob
        .if gameState == ESCAPED
            call StreetCamera
        .else
            call CoverCamera
        .endif
    .endif
    call ComposeWorld
    mov reflected,1
    mov imageW,SWIDTH/2
    mov imageH,SHEIGHT/2
    movss xmm0,focal
    mulss xmm0,half
    movss lens,xmm0
    loadi xmm0,SWIDTH/4
    movss midX,xmm0
    loadi xmm0,SHEIGHT/4
    movss midY,xmm0
    call DrawPass
    .if area == 3
        mov reflected,2
        call DrawPass
    .endif
    mov reflected,0
    mov imageW,SWIDTH
    mov imageH,SHEIGHT
    movss xmm0,focal
    movss lens,xmm0
    loadi xmm0,SWIDTH/2
    movss midX,xmm0
    loadi xmm0,SHEIGHT/2
    movss midY,xmm0
    call DrawPass
    call LightGlows
    call FilmGrain
    .if gameState == ESCAPED || (gameState == IN_BATHS && hiddenIn)
        .if gameState == ESCAPED
            .if !nightShift
                call StreetRain
            .endif
        .endif
        movaps xmm0,savedWalker
        movaps player,xmm0
        pop bob
        pop pitch
        pop yaw
        call UpdateYaw
    .endif
    call DrawOverlay
    ret
DrawFrame endp

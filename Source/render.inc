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
    mov reflected,0
    call DrawPass
    ret
DrawFrame endp

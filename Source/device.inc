; Low-latency waveOut queue. The mixer is identical for live playback and WAV.
SLOTS equ 12
.data
pcmFormat dw 1,2
dd 48000,192000
dw 4,16,0
.data?
device dd ?
prepared dd ?
slot dd ?
dropped dd ?
audioQueue db SLOTS*CHUNK dup(?)
headers db SLOTS*32 dup(?)
.code
OpenSound proc uses edi ebx
    invoke waveOutOpen,addr device,-1,offset pcmFormat,0,0,0
    .if eax
        mov device,0
        ret
    .endif
ifndef GAME_ONLY
    .if mode
        invoke waveOutPause,device
        test eax,eax
        jnz Fatal
    .endif
endif
    xor ebx,ebx
    mov edi,offset headers
    .repeat
        imul eax,ebx,CHUNK
        add eax,offset audioQueue
        mov [edi],eax
        mov dword ptr [edi+4],CHUNK
        invoke waveOutPrepareHeader,device,edi,32
        .if eax
            ret
        .endif
        inc ebx
        mov prepared,ebx
        add edi,32
    .until ebx >= SLOTS
    ret
OpenSound endp

QueueSound proc uses ebx esi edi
    .if prepared == SLOTS
        mov ebx,slot
        shl ebx,5
        add ebx,offset headers
        test dword ptr [ebx+16],10h
        jnz queueFull
        mov esi,offset mixBuffer
        mov edi,[ebx]
        mov ecx,CHUNK/4
        rep movsd
        invoke waveOutWrite,device,ebx,32
        test eax,eax
        jnz queueFull
        inc slot
        .if slot >= SLOTS
            mov slot,0
        .endif
        ret
    queueFull:
        inc dropped
    .endif
    ret
QueueSound endp

CloseSound proc uses edi
    .if device
        invoke waveOutReset,device
        mov edi,offset headers
        .while prepared
            invoke waveOutUnprepareHeader,device,edi,32
            add edi,32
            dec prepared
        .endw
        invoke waveOutClose,device
        mov device,0
    .endif
    ret
CloseSound endp

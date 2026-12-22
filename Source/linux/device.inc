; Playback queue between the mixer and the audio thread.
SLOTS equ 32
WAITING equ 10h
include linux\pulse.inc

.data
audioRefKey db "FH_AUDIO_REF",0
audioRef dd -1
.data?
device dd ?
prepared dd ?
slot dd ?
playSlot dd ?
audioStop dd ?
audioStarted dd ?
audioQueue db SLOTS*CHUNK dup(?)
headers db SLOTS*32 dup(?)
.code

; Prepare the queue and start the audio thread in normal play.
OpenSound proc uses ebx esi edi
    mov device,1
    mov prepared,SLOTS
    mov slot,0
    mov playSlot,0
    mov audioStop,0
    mov audioStarted,0
    ; The headers keep the layout of the Windows queue: buffer, size and flags at 16.
    mov edi,offset headers
    xor ebx,ebx
    .repeat
        mov eax,ebx
        imul eax,CHUNK
        add eax,offset audioQueue
        mov [edi],eax
        mov dword ptr [edi+4],CHUNK
        mov dword ptr [edi+16],0
        add edi,32
        inc ebx
    .until ebx >= SLOTS
    .if !mode
        invoke CreateThread,0,0,offset AudioThread,0,0,0
        mov audioStarted,1
        invoke FindEnv,offset audioRefKey
        test eax,eax
        .if !zero?
            invoke OpenOutput,eax
            mov audioRef,eax
        .endif
    .endif
    ret
OpenSound endp

; Queue one mixed buffer and copy it to the reference recording.
QueueSound proc uses ebx esi edi
    .if audioRef != -1
        invoke OutputBytes,audioRef,offset mixBuffer,CHUNK
    .endif
    .if prepared == SLOTS
        mov ebx,slot
        shl ebx,5
        add ebx,offset headers
        test dword ptr [ebx+16],WAITING
        jnz queueFull
        mov esi,offset mixBuffer
        mov edi,[ebx]
        mov ecx,CHUNK/4
        rep movsd
        mov dword ptr [ebx+16],WAITING
        inc slot
        .if slot >= SLOTS
            mov slot,0
        .endif
        ret
    queueFull:
        tally inc dropped
    .endif
    ret
QueueSound endp

; Close the reference recording, stop the audio thread and report its counters.
CloseSound proc uses edi
    .if audioRef != -1
        invoke CloseHandle,audioRef
        mov audioRef,-1
    .endif
    mov audioStop,1
    .if audioStarted
        .if !mode
            call PulseAudioLog
        .endif
    .endif
    mov prepared,0
    mov device,0
    ret
CloseSound endp

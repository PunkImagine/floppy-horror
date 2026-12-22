; Playback stream over the native PulseAudio protocol, also served by PipeWire.
PA_ERROR equ 0                  ; commands
PA_REPLY equ 2
PA_CREATE_PLAYBACK equ 3
PA_AUTH equ 8
PA_SET_NAME equ 9
PA_REQUEST equ 61
PA_OVERFLOW equ 62
PA_UNDERFLOW equ 63
PA_STREAM_KILLED equ 64
PA_VERSION equ 35               ; protocol version of this client
PA_TAG_U32 equ 'L'              ; value tags
PA_TAG_NO_STRING equ 'N'
PA_TAG_TRUE equ '1'
PA_TAG_FALSE equ '0'
PA_TAG_BYTES equ 'x'
PA_TAG_FORMAT equ 'a'
PA_TAG_MAP equ 'm'
PA_TAG_VOLUME equ 'v'
PA_TAG_PROPERTIES equ 'P'
PA_TAG_U8 equ 'B'
PA_HEADER equ 20                ; packet descriptor
PA_COMMAND_CHANNEL equ -1       ; descriptor channel of all commands
PA_DEFAULT equ -1               ; let the server choose
PA_S16LE equ 3                  ; sample format
PA_RATE equ 48000
PA_CHANNELS equ 2
PA_FRONT_LEFT equ 1             ; channel positions
PA_FRONT_RIGHT equ 2
PA_VOLUME_FULL equ 10000h
QUEUEBYTES equ 17700h           ; server side buffer, half a second
STDERR equ 2

.data
pulseServerKey db "PULSE_SERVER",0
pulseCookieKey db "PULSE_COOKIE",0
pulseRuntimeKey db "XDG_RUNTIME_DIR",0
pulseConfigKey db "XDG_CONFIG_HOME",0
pulseHomeKey db "HOME",0
pulsePathKey db "PULSE_RUNTIME_PATH",0
audioLogKey db "FH_AUDIO_LOG",0
unixPrefix db "unix:",0
nativeSuffix db "/native",0
pulseSuffix db "/pulse/native",0
cookieSuffix db "/pulse/cookie",0
configCookie db "/.config/pulse/cookie",0
oldCookie db "/.pulse-cookie",0
runUser db "/run/user/",0
underrunText db "audio underruns=",0
overflowText db " overflows=",0
droppedText db " dropped=",0
newLine db 10,0
pulseSocket dd -1
.data?
pulsePath db 256 dup(?)
pulseAddressSize dd ?
pulseAddress db 128 dup(?)
pulsePoll dd 4 dup(?)
pulseCookie db 256 dup(?)
pulsePacket db 1024 dup(?)
pulseWrite dd ?
pulseHeader db PA_HEADER dup(?)
pulseLength dd ?
pulseReply db 10000h dup(?)
pulseRead dd ?
streamIndex dd ?
streamCredit dd ?
streamReady dd ?
streamUnderruns dd ?
streamOverflows dd ?
streamHeader dd 5 dup(?)
numberText db 32 dup(?)
.code

; Append one byte to the packet.
PulsePutU8 proc uses edi,value:dword
    mov edi,pulseWrite
    mov eax,value
    mov [edi],al
    inc edi
    mov pulseWrite,edi
    ret
PulsePutU8 endp

; Append one big-endian dword.
PulsePutU32 proc uses edi,value:dword
    mov edi,pulseWrite
    mov eax,value
    bswap eax
    mov [edi],eax
    add edi,4
    mov pulseWrite,edi
    ret
PulsePutU32 endp

; Append the tag for a dword and the dword.
PulsePutU32Tagged proc uses edi,value:dword
    invoke PulsePutU8,PA_TAG_U32
    invoke PulsePutU32,value
    ret
PulsePutU32Tagged endp

; Append a boolean tag. Nothing calls this, PulseSetup writes the tags itself.
PulsePutBool proc uses edi,value:dword
    .if value
        push PA_TAG_TRUE
    .else
        push PA_TAG_FALSE
    .endif
    call PulsePutU8
    ret
PulsePutBool endp

; Append raw bytes.
PulsePutBytes proc uses esi edi,source:dword,amount:dword
    mov esi,source
    mov edi,pulseWrite
    mov ecx,amount
    rep movsb
    mov pulseWrite,edi
    ret
PulsePutBytes endp

; Start a new packet behind its descriptor.
PulseBeginPacket proc
    mov eax,offset pulsePacket[PA_HEADER]
    mov pulseWrite,eax
    ret
PulseBeginPacket endp

; Fill in the descriptor and send the packet on the command channel.
PulseSendPacket proc uses ebx esi edi
    mov eax,pulseWrite
    mov ecx,eax
    sub ecx,offset pulsePacket[PA_HEADER]
    mov edx,ecx
    bswap edx
    ; Descriptor: payload length, channel, 64-bit offset and flags.
    mov dword ptr pulsePacket,edx
    mov dword ptr pulsePacket[4],PA_COMMAND_CHANNEL
    mov dword ptr pulsePacket[8],0
    mov dword ptr pulsePacket[12],0
    mov dword ptr pulsePacket[16],0
    add ecx,PA_HEADER
    invoke WriteAll,pulseSocket,offset pulsePacket,ecx
    ret
PulseSendPacket endp

; Read one descriptor and its payload. Zero means success.
PulseReadPacket proc uses ebx esi edi
    invoke ReadExact,pulseSocket,offset pulseHeader,PA_HEADER
    test eax,eax
    jnz failed
    mov eax,dword ptr pulseHeader
    bswap eax
    mov pulseLength,eax
    cmp eax,sizeof pulseReply
    ja failed
    test eax,eax
    .if !zero?
        invoke ReadExact,pulseSocket,offset pulseReply,eax
        test eax,eax
        jnz failed
    .endif
    mov eax,offset pulseReply
    mov pulseRead,eax
    xor eax,eax
    ret
failed:
    mov eax,-1
    ret
PulseReadPacket endp

; Read a tagged dword, zero for any other tag.
PulseGetU32 proc uses esi
    mov esi,pulseRead
    .if byte ptr [esi] == PA_TAG_U32
        mov eax,[esi+1]
        bswap eax
        add esi,5
        mov pulseRead,esi
        ret
    .endif
    xor eax,eax
    mov pulseRead,esi
    ret
PulseGetU32 endp

; Connect to the socket in pulsePath. Zero means success.
PulseTryPath proc uses ebx esi edi
    mov edi,offset pulseAddress
    xor eax,eax
    mov ecx,sizeof pulseAddress/4
    rep stosd
    mov word ptr pulseAddress,AF_UNIX
    mov esi,offset pulsePath
    mov edi,offset pulseAddress[2]
    xor ecx,ecx
    .repeat
        mov al,[esi]
        mov [edi],al
        inc esi
        inc edi
        inc ecx
        test al,al
    .until zero?
    ; The size covers the family word, the path and its terminator.
    add ecx,2
    mov pulseAddressSize,ecx
    ; socketcall takes its arguments from memory.
    sub esp,16
    mov dword ptr [esp],AF_UNIX
    mov dword ptr [esp+4],SOCK_STREAM
    mov dword ptr [esp+8],0
    mov eax,SYS_SOCKETCALL
    mov ebx,SOCKET_CREATE
    mov ecx,esp
    int 80h
    add esp,16
    test eax,eax
    js failed
    mov pulseSocket,eax
    sub esp,16
    mov [esp],eax
    mov dword ptr [esp+4],offset pulseAddress
    mov eax,pulseAddressSize
    mov [esp+8],eax
    mov eax,SYS_SOCKETCALL
    mov ecx,esp
    mov ebx,SOCKET_CONNECT
    int 80h
    add esp,16
    test eax,eax
    .if !sign?
        xor eax,eax
        ret
    .endif
    mov ebx,pulseSocket
    mov eax,SYS_CLOSE
    int 80h
    mov pulseSocket,-1
failed:
    mov eax,-1
    ret
PulseTryPath endp

; Copy the string at ESI to EDI. EDI ends on the terminator.
PulseCopyString proc
    .repeat
        mov al,[esi]
        mov [edi],al
        inc esi
        inc edi
        test al,al
    .until zero?
    dec edi
    ret
PulseCopyString endp

; Try the known places of the PulseAudio socket. Zero means success.
PulseConnect proc uses ebx esi edi
    invoke FindEnv,offset pulseServerKey
    test eax,eax
    jz tryRuntimePath
    ; Skip the prefix unix: if it is there.
    mov esi,eax
    mov edi,offset unixPrefix
    mov ecx,sizeof unixPrefix-1
    push esi
    .repeat
        mov al,[esi]
        .break .if al != [edi]
        inc esi
        inc edi
        dec ecx
    .until zero?
    pop edx
    cmp ecx,0
    .if zero?
        ; ESI is already behind the prefix.
    .else
        mov esi,edx
    .endif
    ; A leading t means a tcp: server. Only local sockets are used.
    cmp byte ptr [esi],'t'
    je tryRuntimePath
    ; Only the first server of a list counts.
    mov edi,offset pulsePath
    .repeat
        mov al,[esi]
        test al,al
        .break .if zero?
        .break .if al == ' '
        mov [edi],al
        inc edi
        inc esi
    .until 0
    mov byte ptr [edi],0
    call PulseTryPath
    test eax,eax
    jz connected
tryRuntimePath:
    invoke FindEnv,offset pulsePathKey
    test eax,eax
    .if !zero?
        mov esi,eax
        mov edi,offset pulsePath
        call PulseCopyString
        mov esi,offset nativeSuffix
        call PulseCopyString
        mov byte ptr [edi],0
        call PulseTryPath
        test eax,eax
        jz connected
    .endif
    invoke FindEnv,offset pulseRuntimeKey
    test eax,eax
    .if !zero?
        mov esi,eax
        mov edi,offset pulsePath
        call PulseCopyString
        mov esi,offset pulseSuffix
        call PulseCopyString
        mov byte ptr [edi],0
        call PulseTryPath
        test eax,eax
        jz connected
    .endif
    ; The last place is /run/user/<uid>/pulse/native.
    mov eax,SYS_GETUID
    int 80h
    mov ebx,eax
    mov edi,offset pulsePath
    mov esi,offset runUser
    call PulseCopyString
    ; Write the decimal digits backwards into a small stack buffer.
    sub esp,16
    lea esi,[esp+15]
    mov byte ptr [esi],0
    mov eax,ebx
    mov ecx,10
    .repeat
        xor edx,edx
        div ecx
        add dl,'0'
        dec esi
        mov [esi],dl
        test eax,eax
    .until zero?
    .repeat
        mov al,[esi]
        test al,al
        .break .if zero?
        mov [edi],al
        inc edi
        inc esi
    .until 0
    add esp,16
    mov esi,offset pulseSuffix
    call PulseCopyString
    mov byte ptr [edi],0
    call PulseTryPath
    test eax,eax
    jz connected
    mov eax,-1
    ret
connected:
    xor eax,eax
    ret
PulseConnect endp

; Read up to 256 cookie bytes. Zero means the file could be opened.
PulseLoadCookieFile proc uses ebx esi edi,filename:dword
    mov ebx,filename
    mov eax,SYS_OPEN
    xor ecx,ecx                     ; read only
    xor edx,edx
    int 80h
    test eax,eax
    js failed
    mov ebx,eax
    mov esi,offset pulseCookie
    mov edi,sizeof pulseCookie
    .while 1
        test edi,edi
        .break .if zero?
        mov eax,SYS_READ
        mov ecx,esi
        mov edx,edi
        int 80h
        .continue .if eax == -EINTR
        test eax,eax
        jle fileEnd
        add esi,eax
        sub edi,eax
    .endw
fileEnd:
    mov eax,SYS_CLOSE
    int 80h
    xor eax,eax
    ret
failed:
    mov eax,-1
    ret
PulseLoadCookieFile endp

; Try the known places of the PulseAudio cookie. It stays zero without a file.
PulseLoadCookie proc uses ebx esi edi
    mov edi,offset pulseCookie
    xor eax,eax
    mov ecx,sizeof pulseCookie/4
    rep stosd
    invoke FindEnv,offset pulseCookieKey
    test eax,eax
    .if !zero?
        mov esi,eax
        mov edi,offset pulsePath
        call PulseCopyString
        mov byte ptr [edi],0
        invoke PulseLoadCookieFile,offset pulsePath
        test eax,eax
        jz finished
    .endif
    invoke FindEnv,offset pulseConfigKey
    test eax,eax
    .if !zero?
        mov esi,eax
        mov edi,offset pulsePath
        call PulseCopyString
        mov esi,offset cookieSuffix
        call PulseCopyString
        mov byte ptr [edi],0
        invoke PulseLoadCookieFile,offset pulsePath
        test eax,eax
        jz finished
    .endif
    invoke FindEnv,offset pulseHomeKey
    test eax,eax
    jz finished
    mov esi,eax
    mov edi,offset pulsePath
    call PulseCopyString
    mov esi,offset configCookie
    call PulseCopyString
    mov byte ptr [edi],0
    invoke PulseLoadCookieFile,offset pulsePath
    test eax,eax
    jz finished
    invoke FindEnv,offset pulseHomeKey
    test eax,eax
    jz finished
    mov esi,eax
    mov edi,offset pulsePath
    call PulseCopyString
    mov esi,offset oldCookie
    call PulseCopyString
    mov byte ptr [edi],0
    invoke PulseLoadCookieFile,offset pulsePath
finished:
    ret
PulseLoadCookie endp

; Authenticate, name the client and create the playback stream. Zero means success.
PulseSetup proc uses ebx esi edi
    call PulseConnect
    test eax,eax
    jnz failed
    call PulseLoadCookie

    ; Each request carries its command, a request number and the arguments.
    call PulseBeginPacket
    invoke PulsePutU32Tagged,PA_AUTH
    invoke PulsePutU32Tagged,1
    invoke PulsePutU32Tagged,PA_VERSION
    invoke PulsePutU8,PA_TAG_BYTES
    invoke PulsePutU32,sizeof pulseCookie
    invoke PulsePutBytes,offset pulseCookie,sizeof pulseCookie
    call PulseSendPacket
    test eax,eax
    jnz failed
    call PulseReadPacket
    test eax,eax
    jnz failed
    call PulseGetU32
    cmp eax,PA_REPLY
    jne failed
    call PulseGetU32                ; request number
    call PulseGetU32                ; server version

    ; An empty property list is enough for the client name.
    call PulseBeginPacket
    invoke PulsePutU32Tagged,PA_SET_NAME
    invoke PulsePutU32Tagged,2
    invoke PulsePutU8,PA_TAG_PROPERTIES
    invoke PulsePutU8,PA_TAG_NO_STRING
    call PulseSendPacket
    test eax,eax
    jnz failed
    call PulseReadPacket
    test eax,eax
    jnz failed
    call PulseGetU32
    cmp eax,PA_REPLY
    jne failed
    call PulseGetU32                ; request number
    call PulseGetU32                ; client index

    call PulseBeginPacket
    invoke PulsePutU32Tagged,PA_CREATE_PLAYBACK
    invoke PulsePutU32Tagged,3
    invoke PulsePutU8,PA_TAG_FORMAT
    invoke PulsePutU8,PA_S16LE
    invoke PulsePutU8,PA_CHANNELS
    invoke PulsePutU32,PA_RATE
    invoke PulsePutU8,PA_TAG_MAP
    invoke PulsePutU8,PA_CHANNELS
    invoke PulsePutU8,PA_FRONT_LEFT
    invoke PulsePutU8,PA_FRONT_RIGHT
    invoke PulsePutU8,PA_TAG_U32    ; any sink
    invoke PulsePutU32,PA_DEFAULT
    invoke PulsePutU8,PA_TAG_NO_STRING
    invoke PulsePutU8,PA_TAG_U32    ; largest buffer the server allows
    invoke PulsePutU32,PA_DEFAULT
    invoke PulsePutU8,PA_TAG_FALSE  ; not paused
    invoke PulsePutU8,PA_TAG_U32    ; target length
    invoke PulsePutU32,QUEUEBYTES
    invoke PulsePutU8,PA_TAG_U32    ; start once the buffer is full
    invoke PulsePutU32,QUEUEBYTES
    invoke PulsePutU8,PA_TAG_U32    ; smallest request
    invoke PulsePutU32,CHUNK
    invoke PulsePutU8,PA_TAG_U32    ; no synchronised stream
    invoke PulsePutU32,0
    invoke PulsePutU8,PA_TAG_VOLUME
    invoke PulsePutU8,PA_CHANNELS
    invoke PulsePutU32,PA_VOLUME_FULL
    invoke PulsePutU32,PA_VOLUME_FULL
    ; No remap, no remix, fixed format, rate and channels, no move, variable rate.
    mov ebx,7
    .repeat
        invoke PulsePutU8,PA_TAG_FALSE
        dec ebx
    .until zero?
    invoke PulsePutU8,PA_TAG_FALSE  ; muted
    invoke PulsePutU8,PA_TAG_FALSE  ; adjust latency
    invoke PulsePutU8,PA_TAG_PROPERTIES
    invoke PulsePutU8,PA_TAG_NO_STRING
    invoke PulsePutU8,PA_TAG_TRUE   ; volume is set
    invoke PulsePutU8,PA_TAG_FALSE  ; early requests
    invoke PulsePutU8,PA_TAG_FALSE  ; muted is set
    invoke PulsePutU8,PA_TAG_FALSE  ; do not inhibit suspend
    invoke PulsePutU8,PA_TAG_FALSE  ; fail on suspend
    invoke PulsePutU8,PA_TAG_FALSE  ; relative volume
    invoke PulsePutU8,PA_TAG_FALSE  ; passthrough
    invoke PulsePutU8,PA_TAG_U8     ; no list of formats
    invoke PulsePutU8,0
    call PulseSendPacket
    test eax,eax
    jnz failed
    call PulseReadPacket
    test eax,eax
    jnz failed
    call PulseGetU32
    cmp eax,PA_REPLY
    jne failed
    call PulseGetU32                ; request number
    call PulseGetU32
    mov streamIndex,eax
    call PulseGetU32                ; sink input index
    call PulseGetU32
    mov streamCredit,eax

    ; Every sound block uses the same descriptor on the channel of the stream.
    mov eax,CHUNK
    bswap eax
    mov streamHeader,eax
    mov eax,streamIndex
    bswap eax
    mov streamHeader[4],eax
    mov streamHeader[8],0
    mov streamHeader[12],0
    mov streamHeader[16],0
    mov streamReady,1
    mov streamUnderruns,0
    mov streamOverflows,0
    xor eax,eax
    ret
failed:
    mov streamReady,0
    mov eax,-1
    ret
PulseSetup endp

; Return one if the server has sent something.
PulsePollReadable proc uses ebx
    ; pollfd: descriptor, requested events and returned events.
    mov eax,pulseSocket
    mov pulsePoll,eax
    mov word ptr pulsePoll[4],POLLIN
    mov word ptr pulsePoll[6],0
    .repeat
        mov eax,SYS_POLL
        mov ebx,offset pulsePoll
        mov ecx,1
        xor edx,edx
        int 80h
    .until eax != -EINTR
    test eax,eax
    jle nothing
    movzx eax,word ptr pulsePoll[6]
    .if eax & POLLIN
        mov eax,1
        ret
    .endif
nothing:
    xor eax,eax
    ret
PulsePollReadable endp

; Handle a server message: request, underflow, overflow or end of stream.
PulseHandleMessage proc uses ebx esi edi
    call PulseGetU32
    mov ebx,eax
    call PulseGetU32                ; request number
    cmp ebx,PA_REQUEST
    je moreWanted
    cmp ebx,PA_UNDERFLOW
    je underflow
    cmp ebx,PA_OVERFLOW
    je overflow
    cmp ebx,PA_STREAM_KILLED
    je streamLost
    cmp ebx,PA_ERROR
    je streamLost
    ret
moreWanted:
    call PulseGetU32                ; stream index
    call PulseGetU32
    add streamCredit,eax
    .if streamCredit > QUEUEBYTES
        mov streamCredit,QUEUEBYTES
    .endif
    ret
underflow:
    inc streamUnderruns
    ret
overflow:
    inc streamOverflows
    ret
streamLost:
    mov streamReady,0
    ret
PulseHandleMessage endp

; Move queued buffers to the server whenever it asks for data.
AudioThread proc uses ebx esi edi ebp
    call PulseSetup
    test eax,eax
    jnz finished
    .repeat
        .if audioStop
            jmp finished
        .endif
        ; Handle everything the server has sent.
        .repeat
            call PulsePollReadable
            test eax,eax
            .break .if zero?
            call PulseReadPacket
            test eax,eax
            .break .if !zero?
            call PulseHandleMessage
        .until 0
        cmp streamReady,0
        je rest
        ; Send waiting buffers while the server has room for them.
        .repeat
            .if audioStop
                jmp finished
            .endif
            .if !streamReady
                jmp rest
            .endif
            cmp streamCredit,CHUNK
            jb rest
            mov eax,playSlot
            mov ebx,eax
            shl ebx,5
            add ebx,offset headers
            test dword ptr [ebx+16],WAITING
            jz rest
            invoke WriteAll,pulseSocket,offset streamHeader,PA_HEADER
            test eax,eax
            .break .if !zero?
            mov eax,playSlot
            imul eax,CHUNK
            add eax,offset audioQueue
            invoke WriteAll,pulseSocket,eax,CHUNK
            test eax,eax
            .break .if !zero?
            mov dword ptr [ebx+16],0
            mov eax,playSlot
            inc eax
            .if eax >= SLOTS
                xor eax,eax
            .endif
            mov playSlot,eax
            sub streamCredit,CHUNK
        .until 0
        ; A failed write ends the stream.
        mov streamReady,0
rest:
        invoke Sleep,1
    .until 0
finished:
    xor eax,eax
    ret
AudioThread endp

; Write a string to stderr.
PulseLogStr proc uses esi edi,text:dword
    mov esi,text
    xor ecx,ecx
    .repeat
        .break .if byte ptr [esi+ecx] == 0
        inc ecx
    .until 0
    test ecx,ecx
    .if !zero?
        invoke WriteAll,STDERR,esi,ecx
    .endif
    ret
PulseLogStr endp

; Write an unsigned decimal number to stderr.
PulseLogNum proc uses ebx esi edi,value:dword
    mov eax,value
    mov edi,offset numberText[sizeof numberText-1]
    mov byte ptr [edi],0
    mov ebx,10
    test eax,eax
    .if zero?
        dec edi
        mov byte ptr [edi],'0'
    .else
        .repeat
            xor edx,edx
            div ebx
            add dl,'0'
            dec edi
            mov [edi],dl
            test eax,eax
        .until zero?
    .endif
    lea ecx,numberText[sizeof numberText-1]
    sub ecx,edi
    invoke WriteAll,STDERR,edi,ecx
    ret
PulseLogNum endp

; Report the stream counters if FH_AUDIO_LOG is set.
PulseAudioLog proc uses ebx esi edi
    invoke FindEnv,offset audioLogKey
    test eax,eax
    .if !zero?
        invoke PulseLogStr,offset underrunText
        invoke PulseLogNum,streamUnderruns
        invoke PulseLogStr,offset overflowText
        invoke PulseLogNum,streamOverflows
        invoke PulseLogStr,offset droppedText
        invoke PulseLogNum,dropped
        invoke PulseLogStr,offset newLine
    .endif
    ret
PulseAudioLog endp

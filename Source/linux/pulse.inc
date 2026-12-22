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
PA_VERSION equ 35
PA_TAG_U32 equ 'L'              ; value tags
PA_TAG_STRING equ 't'
PA_TAG_NO_STRING equ 'N'
PA_TAG_TRUE equ '1'
PA_TAG_FALSE equ '0'
PA_TAG_BYTES equ 'x'
PA_TAG_FORMAT equ 'a'
PA_TAG_MAP equ 'm'
PA_TAG_VOLUME equ 'v'
PA_TAG_PROPERTIES equ 'P'
PA_TAG_U8 equ 'B'
PA_HEADER equ 20
PA_VOLUME_FULL equ 10000h
QUEUEBYTES equ 17700h           ; server side buffer, half a second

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
pulseHeader db 20 dup(?)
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
option prologue:none
PulsePutU8 proc uses edi,value:dword
    db 55h,8bh,0ech,57h,8bh,3dh,18h,7eh,09h,18h,8bh,45h,08h,88h,07h,47h
    db 89h,3dh,18h,7eh,09h,18h,5fh,0c9h,0c2h,04h,00h
PulsePutU8 endp
option prologue:prologuedef

; Append one big-endian dword.
option prologue:none
PulsePutU32 proc uses edi,value:dword
    db 55h,8bh,0ech,57h,8bh,3dh,18h,7eh,09h,18h,8bh,45h,08h,0fh,0c8h,89h
    db 07h,83h,0c7h,04h,89h,3dh,18h,7eh,09h,18h,5fh,0c9h,0c2h,04h,00h
PulsePutU32 endp
option prologue:prologuedef

; Append the tag for a dword and the dword.
option prologue:none
PulsePutU32Tagged proc uses edi,value:dword
    db 55h,8bh,0ech,57h,6ah,4ch,0e8h,0bbh,0ffh,0ffh,0ffh,0ffh,75h,08h,0e8h,0ceh
    db 0ffh,0ffh,0ffh,5fh,0c9h,0c2h,04h,00h
PulsePutU32Tagged endp
option prologue:prologuedef

; Append a boolean tag.
option prologue:none
PulsePutBool proc uses edi,value:dword
    db 55h,8bh,0ech,57h,83h,7dh,08h,00h,74h,04h,6ah,31h,0ebh,02h,6ah,30h
    db 0e8h,99h,0ffh,0ffh,0ffh,5fh,0c9h,0c2h,04h,00h
PulsePutBool endp
option prologue:prologuedef

; Append raw bytes.
option prologue:none
PulsePutBytes proc uses esi edi,source:dword,amount:dword
    db 55h,8bh,0ech,56h,57h,8bh,75h,08h,8bh,3dh,18h,7eh,09h,18h,8bh,4dh
    db 0ch,0f3h,0a4h,89h,3dh,18h,7eh,09h,18h,5fh,5eh,0c9h,0c2h,08h,00h
PulsePutBytes endp
option prologue:prologuedef

; Start a new packet behind its descriptor.
PulseBeginPacket proc
    db 0b8h,2ch,7ah,09h,18h,0a3h,18h,7eh,09h,18h,0c3h
PulseBeginPacket endp

; Fill in the descriptor and send the packet on the command channel.
PulseSendPacket proc uses ebx esi edi
    db 53h,56h,57h,0a1h,18h,7eh,09h,18h,8bh,0c8h,81h,0e9h,2ch,7ah,09h,18h
    db 8bh,0d1h,0fh,0cah,89h,15h,18h,7ah,09h,18h,0c7h,05h,1ch,7ah,09h,18h
    db 0ffh,0ffh,0ffh,0ffh,0c7h,05h,20h,7ah,09h,18h,00h,00h,00h,00h,0c7h,05h
    db 24h,7ah,09h,18h,00h,00h,00h,00h,0c7h,05h,28h,7ah,09h,18h,00h,00h
    db 00h,00h,83h,0c1h,14h,51h,68h,18h,7ah,09h,18h,0ffh,35h,0edh,40h,1ah
    db 08h,0e8h,0ah,0e2h,0ffh,0ffh,5fh,5eh,5bh,0c3h
PulseSendPacket endp

; Read one descriptor and its payload. Zero means success.
PulseReadPacket proc uses ebx esi edi
    db 53h,56h,57h,6ah,14h,68h,1ch,7eh,09h,18h,0ffh,35h,0edh,40h,1ah,08h
    db 0e8h,33h,0e2h,0ffh,0ffh,85h,0c0h,75h,3ch,0a1h,1ch,7eh,09h,18h,0fh,0c8h
    db 0a3h,30h,7eh,09h,18h,3dh,00h,00h,01h,00h,77h,29h,85h,0c0h,74h,15h
    db 50h,68h,34h,7eh,09h,18h,0ffh,35h,0edh,40h,1ah,08h,0e8h,07h,0e2h,0ffh
    db 0ffh,85h,0c0h,75h,10h,0b8h,34h,7eh,09h,18h,0a3h,34h,7eh,0ah,18h,33h
    db 0c0h,5fh,5eh,5bh,0c3h,0b8h,0ffh,0ffh,0ffh,0ffh,5fh,5eh,5bh,0c3h
PulseReadPacket endp

; Read a tagged dword, zero for any other tag.
PulseGetU32 proc uses esi
    db 56h,8bh,35h,34h,7eh,0ah,18h,80h,3eh,4ch,75h,10h,8bh,46h,01h,0fh
    db 0c8h,83h,0c6h,05h,89h,35h,34h,7eh,0ah,18h,5eh,0c3h,33h,0c0h,89h,35h
    db 34h,7eh,0ah,18h,5eh,0c3h
PulseGetU32 endp

; Connect to the socket in pulsePath. Zero means success.
PulseTryPath proc uses ebx esi edi
    db 53h,56h,57h,0bfh,88h,78h,09h,18h,33h,0c0h,0b9h,20h,00h,00h,00h,0f3h
    db 0abh,66h,0c7h,05h,88h,78h,09h,18h,01h,00h,0beh,84h,77h,09h,18h,0bfh
    db 8ah,78h,09h,18h,33h,0c9h,8ah,06h,88h,07h,46h,47h,41h,84h,0c0h,75h
    db 0f5h,83h,0c1h,02h,89h,0dh,84h,78h,09h,18h,83h,0ech,10h,0c7h,04h,24h
    db 01h,00h,00h,00h,0c7h,44h,24h,04h,01h,00h,00h,00h,0c7h,44h,24h,08h
    db 00h,00h,00h,00h,0b8h,66h,00h,00h,00h,0bbh,01h,00h,00h,00h,8bh,0cch
    db 0cdh,80h,83h,0c4h,10h,85h,0c0h,78h,4eh,0a3h,0edh,40h,1ah,08h,83h,0ech
    db 10h,89h,04h,24h,0c7h,44h,24h,04h,88h,78h,09h,18h,0a1h,84h,78h,09h
    db 18h,89h,44h,24h,08h,0b8h,66h,00h,00h,00h,8bh,0cch,0bbh,03h,00h,00h
    db 00h,0cdh,80h,83h,0c4h,10h,85h,0c0h,78h,06h,33h,0c0h,5fh,5eh,5bh,0c3h
    db 8bh,1dh,0edh,40h,1ah,08h,0b8h,06h,00h,00h,00h,0cdh,80h,0c7h,05h,0edh
    db 40h,1ah,08h,0ffh,0ffh,0ffh,0ffh,0b8h,0ffh,0ffh,0ffh,0ffh,5fh,5eh,5bh,0c3h
PulseTryPath endp

; Copy ESI to EDI. EDI ends on the terminator.
PulseCopyString proc
    db 8ah,06h,88h,07h,46h,47h,84h,0c0h,75h,0f6h,4fh,0c3h
PulseCopyString endp

; Try the known places of the PulseAudio socket.
PulseConnect proc uses ebx esi edi
    db 53h,56h,57h,68h,0bh,40h,1ah,08h,0e8h,60h,0e0h,0ffh,0ffh,85h,0c0h,74h
    db 4ch,8bh,0f0h,0bfh,6ah,40h,1ah,08h,0b9h,05h,00h,00h,00h,56h,8ah,06h
    db 3ah,07h,75h,05h,46h,47h,49h,75h,0f5h,5ah,83h,0f9h,00h,75h,02h,0ebh
    db 02h,8bh,0f2h,80h,3eh,74h,74h,25h,0bfh,84h,77h,09h,18h,8ah,06h,84h
    db 0c0h,74h,0ah,3ch,20h,74h,06h,88h,07h,47h,46h,0ebh,0f0h,0c6h,07h,00h
    db 0e8h,0dfh,0feh,0ffh,0ffh,85h,0c0h,0fh,84h,0c9h,00h,00h,00h,68h,4ah,40h
    db 1ah,08h,0e8h,06h,0e0h,0ffh,0ffh,85h,0c0h,74h,26h,8bh,0f0h,0bfh,84h,77h
    db 09h,18h,0e8h,7dh,0ffh,0ffh,0ffh,0beh,70h,40h,1ah,08h,0e8h,73h,0ffh,0ffh
    db 0ffh,0c6h,07h,00h,0e8h,0abh,0feh,0ffh,0ffh,85h,0c0h,0fh,84h,95h,00h,00h
    db 00h,68h,25h,40h,1ah,08h,0e8h,0d2h,0dfh,0ffh,0ffh,85h,0c0h,74h,22h,8bh
    db 0f0h,0bfh,84h,77h,09h,18h,0e8h,49h,0ffh,0ffh,0ffh,0beh,78h,40h,1ah,08h
    db 0e8h,3fh,0ffh,0ffh,0ffh,0c6h,07h,00h,0e8h,77h,0feh,0ffh,0ffh,85h,0c0h,74h
    db 65h,0b8h,18h,00h,00h,00h,0cdh,80h,8bh,0d8h,0bfh,84h,77h,09h,18h,0beh
    db 0b9h,40h,1ah,08h,0e8h,1bh,0ffh,0ffh,0ffh,83h,0ech,10h,8dh,74h,24h,0fh
    db 0c6h,06h,00h,8bh,0c3h,0b9h,0ah,00h,00h,00h,33h,0d2h,0f7h,0f1h,80h,0c2h
    db 30h,4eh,88h,16h,85h,0c0h,75h,0f2h,8ah,06h,84h,0c0h,74h,06h,88h,07h
    db 47h,46h,0ebh,0f4h,83h,0c4h,10h,0beh,78h,40h,1ah,08h,0e8h,0e3h,0feh,0ffh
    db 0ffh,0c6h,07h,00h,0e8h,1bh,0feh,0ffh,0ffh,85h,0c0h,74h,09h,0b8h,0ffh,0ffh
    db 0ffh,0ffh,5fh,5eh,5bh,0c3h,33h,0c0h,5fh,5eh,5bh,0c3h
PulseConnect endp

; Read up to 256 cookie bytes. Zero means the file could be opened.
option prologue:none
PulseLoadCookieFile proc uses ebx esi edi,filename:dword
    db 55h,8bh,0ech,53h,56h,57h,8bh,5dh,08h,0b8h,05h,00h,00h,00h,33h,0c9h
    db 33h,0d2h,0cdh,80h,85h,0c0h,78h,3ah,8bh,0d8h,0beh,18h,79h,09h,18h,0bfh
    db 00h,01h,00h,00h,85h,0ffh,74h,1ah,0b8h,03h,00h,00h,00h,8bh,0ceh,8bh
    db 0d7h,0cdh,80h,83h,0f8h,0fch,74h,0ech,85h,0c0h,7eh,06h,03h,0f0h,2bh,0f8h
    db 0ebh,0e2h,0b8h,06h,00h,00h,00h,0cdh,80h,33h,0c0h,5fh,5eh,5bh,0c9h,0c2h
    db 04h,00h,0b8h,0ffh,0ffh,0ffh,0ffh,5fh,5eh,5bh,0c9h,0c2h,04h,00h
PulseLoadCookieFile endp
option prologue:prologuedef

; Try the known places of the PulseAudio cookie.
PulseLoadCookie proc uses ebx esi edi
    db 53h,56h,57h,0bfh,18h,79h,09h,18h,33h,0c0h,0b9h,40h,00h,00h,00h,0f3h
    db 0abh,68h,18h,40h,1ah,08h,0e8h,0c8h,0deh,0ffh,0ffh,85h,0c0h,74h,21h,8bh
    db 0f0h,0bfh,84h,77h,09h,18h,0e8h,3fh,0feh,0ffh,0ffh,0c6h,07h,00h,68h,84h
    db 77h,09h,18h,0e8h,6ah,0ffh,0ffh,0ffh,85h,0c0h,0fh,84h,9bh,00h,00h,00h
    db 68h,35h,40h,1ah,08h,0e8h,99h,0deh,0ffh,0ffh,85h,0c0h,74h,27h,8bh,0f0h
    db 0bfh,84h,77h,09h,18h,0e8h,10h,0feh,0ffh,0ffh,0beh,86h,40h,1ah,08h,0e8h
    db 06h,0feh,0ffh,0ffh,0c6h,07h,00h,68h,84h,77h,09h,18h,0e8h,31h,0ffh,0ffh
    db 0ffh,85h,0c0h,74h,66h,68h,45h,40h,1ah,08h,0e8h,64h,0deh,0ffh,0ffh,85h
    db 0c0h,74h,58h,8bh,0f0h,0bfh,84h,77h,09h,18h,0e8h,0dbh,0fdh,0ffh,0ffh,0beh
    db 94h,40h,1ah,08h,0e8h,0d1h,0fdh,0ffh,0ffh,0c6h,07h,00h,68h,84h,77h,09h
    db 18h,0e8h,0fch,0feh,0ffh,0ffh,85h,0c0h,74h,31h,68h,45h,40h,1ah,08h,0e8h
    db 2fh,0deh,0ffh,0ffh,85h,0c0h,74h,23h,8bh,0f0h,0bfh,84h,77h,09h,18h,0e8h
    db 0a6h,0fdh,0ffh,0ffh,0beh,0aah,40h,1ah,08h,0e8h,9ch,0fdh,0ffh,0ffh,0c6h,07h
    db 00h,68h,84h,77h,09h,18h,0e8h,0c7h,0feh,0ffh,0ffh,5fh,5eh,5bh,0c3h
PulseLoadCookie endp

; Authenticate, name the client and create the playback stream.
PulseSetup proc uses ebx esi edi
    db 53h,56h,57h,0e8h,8fh,0fdh,0ffh,0ffh,85h,0c0h,0fh,85h,0a5h,02h,00h,00h
    db 0e8h,0ch,0ffh,0ffh,0ffh,0e8h,0c8h,0fbh,0ffh,0ffh,6ah,08h,0e8h,70h,0fbh,0ffh
    db 0ffh,6ah,01h,0e8h,69h,0fbh,0ffh,0ffh,6ah,23h,0e8h,62h,0fbh,0ffh,0ffh,6ah
    db 78h,0e8h,21h,0fbh,0ffh,0ffh,68h,00h,01h,00h,00h,0e8h,32h,0fbh,0ffh,0ffh
    db 68h,00h,01h,00h,00h,68h,18h,79h,09h,18h,0e8h,74h,0fbh,0ffh,0ffh,0e8h
    db 99h,0fbh,0ffh,0ffh,85h,0c0h,0fh,85h,59h,02h,00h,00h,0e8h,0e6h,0fbh,0ffh
    db 0ffh,85h,0c0h,0fh,85h,4ch,02h,00h,00h,0e8h,37h,0fch,0ffh,0ffh,83h,0f8h
    db 02h,0fh,85h,3eh,02h,00h,00h,0e8h,29h,0fch,0ffh,0ffh,0e8h,24h,0fch,0ffh
    db 0ffh,0e8h,5ch,0fbh,0ffh,0ffh,6ah,09h,0e8h,04h,0fbh,0ffh,0ffh,6ah,02h,0e8h
    db 0fdh,0fah,0ffh,0ffh,6ah,50h,0e8h,0bch,0fah,0ffh,0ffh,6ah,4eh,0e8h,0b5h,0fah
    db 0ffh,0ffh,0e8h,46h,0fbh,0ffh,0ffh,85h,0c0h,0fh,85h,06h,02h,00h,00h,0e8h
    db 93h,0fbh,0ffh,0ffh,85h,0c0h,0fh,85h,0f9h,01h,00h,00h,0e8h,0e4h,0fbh,0ffh
    db 0ffh,83h,0f8h,02h,0fh,85h,0ebh,01h,00h,00h,0e8h,0d6h,0fbh,0ffh,0ffh,0e8h
    db 0d1h,0fbh,0ffh,0ffh,0e8h,09h,0fbh,0ffh,0ffh,6ah,03h,0e8h,0b1h,0fah,0ffh,0ffh
    db 6ah,03h,0e8h,0aah,0fah,0ffh,0ffh,6ah,61h,0e8h,69h,0fah,0ffh,0ffh,6ah,03h
    db 0e8h,62h,0fah,0ffh,0ffh,6ah,02h,0e8h,5bh,0fah,0ffh,0ffh,68h,80h,0bbh,00h
    db 00h,0e8h,6ch,0fah,0ffh,0ffh,6ah,6dh,0e8h,4ah,0fah,0ffh,0ffh,6ah,02h,0e8h
    db 43h,0fah,0ffh,0ffh,6ah,01h,0e8h,3ch,0fah,0ffh,0ffh,6ah,02h,0e8h,35h,0fah
    db 0ffh,0ffh,6ah,4ch,0e8h,2eh,0fah,0ffh,0ffh,6ah,0ffh,0e8h,42h,0fah,0ffh,0ffh
    db 6ah,4eh,0e8h,20h,0fah,0ffh,0ffh,6ah,4ch,0e8h,19h,0fah,0ffh,0ffh,6ah,0ffh
    db 0e8h,2dh,0fah,0ffh,0ffh,6ah,30h,0e8h,0bh,0fah,0ffh,0ffh,6ah,4ch,0e8h,04h
    db 0fah,0ffh,0ffh,68h,00h,77h,01h,00h,0e8h,15h,0fah,0ffh,0ffh,6ah,4ch,0e8h
    db 0f3h,0f9h,0ffh,0ffh,68h,00h,77h,01h,00h,0e8h,04h,0fah,0ffh,0ffh,6ah,4ch
    db 0e8h,0e2h,0f9h,0ffh,0ffh,68h,80h,0ch,00h,00h,0e8h,0f3h,0f9h,0ffh,0ffh,6ah
    db 4ch,0e8h,0d1h,0f9h,0ffh,0ffh,6ah,00h,0e8h,0e5h,0f9h,0ffh,0ffh,6ah,76h,0e8h
    db 0c3h,0f9h,0ffh,0ffh,6ah,02h,0e8h,0bch,0f9h,0ffh,0ffh,68h,00h,00h,01h,00h
    db 0e8h,0cdh,0f9h,0ffh,0ffh,68h,00h,00h,01h,00h,0e8h,0c3h,0f9h,0ffh,0ffh,0bbh
    db 07h,00h,00h,00h,6ah,30h,0e8h,9ch,0f9h,0ffh,0ffh,4bh,75h,0f6h,6ah,30h
    db 0e8h,92h,0f9h,0ffh,0ffh,6ah,30h,0e8h,8bh,0f9h,0ffh,0ffh,6ah,50h,0e8h,84h
    db 0f9h,0ffh,0ffh,6ah,4eh,0e8h,7dh,0f9h,0ffh,0ffh,6ah,31h,0e8h,76h,0f9h,0ffh
    db 0ffh,6ah,30h,0e8h,6fh,0f9h,0ffh,0ffh,6ah,30h,0e8h,68h,0f9h,0ffh,0ffh,6ah
    db 30h,0e8h,61h,0f9h,0ffh,0ffh,6ah,30h,0e8h,5ah,0f9h,0ffh,0ffh,6ah,30h,0e8h
    db 53h,0f9h,0ffh,0ffh,6ah,30h,0e8h,4ch,0f9h,0ffh,0ffh,6ah,42h,0e8h,45h,0f9h
    db 0ffh,0ffh,6ah,00h,0e8h,3eh,0f9h,0ffh,0ffh,0e8h,0cfh,0f9h,0ffh,0ffh,85h,0c0h
    db 0fh,85h,8fh,00h,00h,00h,0e8h,1ch,0fah,0ffh,0ffh,85h,0c0h,0fh,85h,82h
    db 00h,00h,00h,0e8h,6dh,0fah,0ffh,0ffh,83h,0f8h,02h,75h,78h,0e8h,63h,0fah
    db 0ffh,0ffh,0e8h,5eh,0fah,0ffh,0ffh,0a3h,38h,7eh,0ah,18h,0e8h,54h,0fah,0ffh
    db 0ffh,0e8h,4fh,0fah,0ffh,0ffh,0a3h,3ch,7eh,0ah,18h,0b8h,80h,0ch,00h,00h
    db 0fh,0c8h,0a3h,4ch,7eh,0ah,18h,0a1h,38h,7eh,0ah,18h,0fh,0c8h,0a3h,50h
    db 7eh,0ah,18h,0c7h,05h,54h,7eh,0ah,18h,00h,00h,00h,00h,0c7h,05h,58h
    db 7eh,0ah,18h,00h,00h,00h,00h,0c7h,05h,5ch,7eh,0ah,18h,00h,00h,00h
    db 00h,0c7h,05h,40h,7eh,0ah,18h,01h,00h,00h,00h,0c7h,05h,44h,7eh,0ah
    db 18h,00h,00h,00h,00h,0c7h,05h,48h,7eh,0ah,18h,00h,00h,00h,00h,33h
    db 0c0h,5fh,5eh,5bh,0c3h,0c7h,05h,40h,7eh,0ah,18h,00h,00h,00h,00h,0b8h
    db 0ffh,0ffh,0ffh,0ffh,5fh,5eh,5bh,0c3h
PulseSetup endp

; Return one if the server has sent something.
PulsePollReadable proc uses ebx
    db 53h,0a1h,0edh,40h,1ah,08h,0a3h,08h,79h,09h,18h,66h,0c7h,05h,0ch,79h
    db 09h,18h,01h,00h,66h,0c7h,05h,0eh,79h,09h,18h,00h,00h,0b8h,0a8h,00h
    db 00h,00h,0bbh,08h,79h,09h,18h,0b9h,01h,00h,00h,00h,33h,0d2h,0cdh,80h
    db 83h,0f8h,0fch,74h,0e8h,85h,0c0h,7eh,15h,0fh,0b7h,05h,0eh,79h,09h,18h
    db 0a9h,01h,00h,00h,00h,74h,07h,0b8h,01h,00h,00h,00h,5bh,0c3h,33h,0c0h
    db 5bh,0c3h
PulsePollReadable endp

; Handle a server message: request, underflow, overflow or end of stream.
PulseHandleMessage proc uses ebx esi edi
    db 53h,56h,57h,0e8h,83h,0f9h,0ffh,0ffh,8bh,0d8h,0e8h,7ch,0f9h,0ffh,0ffh,83h
    db 0fbh,3dh,74h,18h,83h,0fbh,3fh,74h,3dh,83h,0fbh,3eh,74h,42h,83h,0fbh
    db 40h,74h,47h,83h,0fbh,00h,74h,42h,5fh,5eh,5bh,0c3h,0e8h,5ah,0f9h,0ffh
    db 0ffh,0e8h,55h,0f9h,0ffh,0ffh,01h,05h,3ch,7eh,0ah,18h,81h,3dh,3ch,7eh
    db 0ah,18h,00h,77h,01h,00h,76h,0ah,0c7h,05h,3ch,7eh,0ah,18h,00h,77h
    db 01h,00h,5fh,5eh,5bh,0c3h,0ffh,05h,44h,7eh,0ah,18h,5fh,5eh,5bh,0c3h
    db 0ffh,05h,48h,7eh,0ah,18h,5fh,5eh,5bh,0c3h,0c7h,05h,40h,7eh,0ah,18h
    db 00h,00h,00h,00h,5fh,5eh,5bh,0c3h
PulseHandleMessage endp

; Move queued buffers to the server whenever it asks for data.
AudioThread proc uses ebx esi edi ebp
    db 53h,56h,57h,55h,0e8h,65h,0fch,0ffh,0ffh,85h,0c0h,0fh,85h,0f2h,00h,00h
    db 00h,83h,3dh,90h,7eh,0ah,18h,00h,74h,05h,0e9h,0e4h,00h,00h,00h,0e8h
    db 12h,0ffh,0ffh,0ffh,85h,0c0h,74h,10h,0e8h,88h,0f8h,0ffh,0ffh,85h,0c0h,75h
    db 07h,0e8h,52h,0ffh,0ffh,0ffh,0ebh,0e7h,83h,3dh,40h,7eh,0ah,18h,00h,0fh
    db 84h,0b2h,00h,00h,00h,83h,3dh,90h,7eh,0ah,18h,00h,74h,05h,0e9h,0b0h
    db 00h,00h,00h,83h,3dh,40h,7eh,0ah,18h,00h,75h,05h,0e9h,96h,00h,00h
    db 00h,81h,3dh,3ch,7eh,0ah,18h,80h,0ch,00h,00h,0fh,82h,86h,00h,00h
    db 00h,0a1h,8ch,7eh,0ah,18h,8bh,0d8h,0c1h,0e3h,05h,81h,0c3h,98h,0eh,0ch
    db 18h,0f7h,43h,10h,10h,00h,00h,00h,74h,6dh,6ah,14h,68h,4ch,7eh,0ah
    db 18h,0ffh,35h,0edh,40h,1ah,08h,0e8h,1fh,0dah,0ffh,0ffh,85h,0c0h,75h,4dh
    db 0a1h,8ch,7eh,0ah,18h,69h,0c0h,80h,0ch,00h,00h,05h,98h,7eh,0ah,18h
    db 68h,80h,0ch,00h,00h,50h,0ffh,35h,0edh,40h,1ah,08h,0e8h,0fah,0d9h,0ffh
    db 0ffh,85h,0c0h,75h,28h,0c7h,43h,10h,00h,00h,00h,00h,0a1h,8ch,7eh,0ah
    db 18h,40h,83h,0f8h,20h,72h,02h,33h,0c0h,0a3h,8ch,7eh,0ah,18h,81h,2dh
    db 3ch,7eh,0ah,18h,80h,0ch,00h,00h,0e9h,58h,0ffh,0ffh,0ffh,0c7h,05h,40h
    db 7eh,0ah,18h,00h,00h,00h,00h,6ah,01h,0e8h,42h,50h,0feh,0ffh,0e9h,0eh
    db 0ffh,0ffh,0ffh,33h,0c0h,5dh,5fh,5eh,5bh,0c3h
AudioThread endp

; Write a string to stderr.
option prologue:none
PulseLogStr proc uses esi edi,text:dword
    db 55h,8bh,0ech,56h,57h,8bh,75h,08h,33h,0c9h,80h,3ch,0eh,00h,74h,03h
    db 41h,0ebh,0f7h,85h,0c9h,74h,09h,51h,56h,6ah,02h,0e8h,91h,0d9h,0ffh,0ffh
    db 5fh,5eh,0c9h,0c2h,04h,00h
PulseLogStr endp
option prologue:prologuedef

; Write an unsigned decimal number to stderr.
option prologue:none
PulseLogNum proc uses ebx esi edi,value:dword
    db 55h,8bh,0ech,53h,56h,57h,8bh,45h,08h,0bfh,7fh,7eh,0ah,18h,0c6h,07h
    db 00h,0bbh,0ah,00h,00h,00h,85h,0c0h,75h,06h,4fh,0c6h,07h,30h,0ebh,0eh
    db 33h,0d2h,0f7h,0f3h,80h,0c2h,30h,4fh,88h,17h,85h,0c0h,75h,0f2h,8dh,0dh
    db 7fh,7eh,0ah,18h,2bh,0cfh,51h,57h,6ah,02h,0e8h,4ch,0d9h,0ffh,0ffh,5fh
    db 5eh,5bh,0c9h,0c2h,04h,00h
PulseLogNum endp
option prologue:prologuedef

; Report the stream counters if FH_AUDIO_LOG is set.
PulseAudioLog proc uses ebx esi edi
    db 53h,56h,57h,68h,5dh,40h,1ah,08h,0e8h,0efh,0d8h,0ffh,0ffh,85h,0c0h,74h
    db 49h,68h,0c4h,40h,1ah,08h,0e8h,79h,0ffh,0ffh,0ffh,0ffh,35h,44h,7eh,0ah
    db 18h,0e8h,94h,0ffh,0ffh,0ffh,68h,0d5h,40h,1ah,08h,0e8h,64h,0ffh,0ffh,0ffh
    db 0ffh,35h,48h,7eh,0ah,18h,0e8h,7fh,0ffh,0ffh,0ffh,68h,0e1h,40h,1ah,08h
    db 0e8h,4fh,0ffh,0ffh,0ffh,0ffh,35h,0f4h,0f6h,0bfh,0ch,0e8h,6ah,0ffh,0ffh,0ffh
    db 68h,0ebh,40h,1ah,08h,0e8h,3ah,0ffh,0ffh,0ffh,5fh,5eh,5bh,0c3h
PulseAudioLog endp

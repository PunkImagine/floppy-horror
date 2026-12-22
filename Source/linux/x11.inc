; X11 client over the Unix socket: connection, window, input and pictures.
X_CREATE_WINDOW equ 1           ; core requests
X_MAP_WINDOW equ 8
X_CONFIGURE_WINDOW equ 12
X_CHANGE_PROPERTY equ 18
X_TRANSLATE_COORDS equ 40
X_WARP_POINTER equ 41
X_SET_INPUT_FOCUS equ 42
X_GET_INPUT_FOCUS equ 43
X_CREATE_GC equ 55
X_CLEAR_AREA equ 61
X_PUT_IMAGE equ 72
X_QUERY_EXTENSION equ 98
RANDR_GET_MONITORS equ 42       ; extension requests
XTEST_FAKE_INPUT equ 2
XE_KEY_PRESS equ 2              ; events
XE_KEY_RELEASE equ 3
XE_BUTTON_PRESS equ 4
XE_BUTTON_RELEASE equ 5
XE_MOTION equ 6
XE_FOCUS_IN equ 9
XE_FOCUS_OUT equ 10
XE_EXPOSE equ 12
XE_DESTROY equ 17
XE_CONFIGURE equ 22
XA_STRING equ 31
XA_WM_NAME equ 39
ESCAPE_ACTION equ 20000000h     ; internal actions beside the shared key bits
SCREEN_ACTION equ 10000000h

.data
xSocketPath db "/tmp/.X11-unix/X",0
xAuthFile db "/.Xauthority",0
xCookieName db "MIT-MAGIC-COOKIE-1",0
xDisplayKey db "DISPLAY",0
xAuthorityKey db "XAUTHORITY",0
xHomeKey db "HOME",0
wslKey db "WSL_DISTRO_NAME",0
xTitle db "Floppy Horror",0
xSocket dd -1
.data?
xRoot dd ?
xVisual dd ?
xDepth dd ?
xScreenW dd ?
xScreenH dd ?
xPixelBits dd ?
xScanPad dd ?
xMaxRequest dd ?
xIdBase dd ?
xIdMask dd ?
xNextId dd ?
xWindow dd ?
xContext dd ?
xWhitePixel dd ?
xBlackPixel dd ?
xMinKey dd ?
xMaxKey dd ?
xCenterX dd ?
xCenterY dd ?
xOriginX dd ?
xOriginY dd ?
xGrabbed dd ?
xFocusChanged dd ?
xWarpWanted dd ?
xDisplayDigits db 16 dup(?)
xDisplayLength dd ?
xDisplayNumber dd ?
xPath db 128 dup(?)
xAddressSize dd ?
xAuthPath db 256 dup(?)
xRequest db 512 dup(?)
xSetup db 8000h dup(?)
xAuthData db 10000h dup(?)
xAuthName db 64 dup(?)
xAuthCookie db 64 dup(?)
xAuthNameSize dd ?
xAuthCookieSize dd ?
xPacket db 32 dup(?)
xReplyData db 10000h dup(?)
xAddress db 128 dup(?)
xPoll dd 4 dup(?)
xKeyActions dd 256 dup(?)
xWindowX dd ?
xWindowY dd ?
xWindowW dd ?
xWindowH dd ?
xMonitorX dd ?
xMonitorY dd ?
xMonitorW dd ?
xMonitorH dd ?
xRandrOpcode dd ?
xTestOpcode dd ?
underWsl dd ?
.code

; Return the value of an environment variable or zero.
option prologue:none
FindEnv proc uses ebx esi edi edx,key:dword
    db 55h,8bh,0ech,53h,56h,57h,52h,8bh,35h,48h,7bh,1ah,08h,85h,0f6h,74h
    db 2eh,8bh,16h,85h,0d2h,74h,28h,8bh,5dh,08h,8bh,0fah,8ah,03h,84h,0c0h
    db 74h,08h,3ah,07h,75h,14h,43h,47h,0ebh,0f2h,80h,3fh,3dh,75h,0bh,8dh
    db 47h,01h,5ah,5fh,5eh,5bh,0c9h,0c2h,04h,00h,83h,0c6h,04h,0ebh,0d2h,33h
    db 0c0h,5ah,5fh,5eh,5bh,0c9h,0c2h,04h,00h
FindEnv endp
option prologue:prologuedef

; Write the whole buffer. Zero means success, -1 an error.
option prologue:none
WriteAll proc uses ebx esi edi,handle:dword,buffer:dword,amount:dword
    db 55h,8bh,0ech,53h,56h,57h,8bh,5dh,08h,8bh,75h,0ch,8bh,7dh,10h,85h
    db 0ffh,74h,1ah,0b8h,04h,00h,00h,00h,8bh,0ceh,8bh,0d7h,0cdh,80h,83h,0f8h
    db 0fch,74h,0ech,85h,0c0h,7eh,0fh,03h,0f0h,2bh,0f8h,0ebh,0e2h,33h,0c0h,5fh
    db 5eh,5bh,0c9h,0c2h,0ch,00h,0b8h,0ffh,0ffh,0ffh,0ffh,5fh,5eh,5bh,0c9h,0c2h
    db 0ch,00h
WriteAll endp
option prologue:prologuedef

; Read exactly this many bytes. Zero means success, -1 an error.
option prologue:none
ReadExact proc uses ebx esi edi,handle:dword,buffer:dword,amount:dword
    db 55h,8bh,0ech,53h,56h,57h,8bh,5dh,08h,8bh,75h,0ch,8bh,7dh,10h,85h
    db 0ffh,74h,1ah,0b8h,03h,00h,00h,00h,8bh,0ceh,8bh,0d7h,0cdh,80h,83h,0f8h
    db 0fch,74h,0ech,85h,0c0h,7eh,0fh,03h,0f0h,2bh,0f8h,0ebh,0e2h,33h,0c0h,5fh
    db 5eh,5bh,0c9h,0c2h,0ch,00h,0b8h,0ffh,0ffh,0ffh,0ffh,5fh,5eh,5bh,0c9h,0c2h
    db 0ch,00h
ReadExact endp
option prologue:prologuedef

; Return the next resource ID of this client.
X11AllocID proc
    db 0a1h,00h,0aeh,0ch,16h,0ffh,05h,00h,0aeh,0ch,16h,23h,05h,0fch,0adh,0ch
    db 16h,0bh,05h,0f8h,0adh,0ch,16h,0c3h
X11AllocID endp

; Send one request to the X server.
option prologue:none
X11SendRequest proc buffer:dword,amount:dword
    db 55h,8bh,0ech,0ffh,75h,0ch,0ffh,75h,08h,0ffh,35h,0eeh,3fh,1ah,08h,0e8h
    db 50h,0ffh,0ffh,0ffh,0c9h,0c2h,08h,00h
X11SendRequest endp
option prologue:prologuedef

; Wait for a reply. Dispatch events and skip errors that arrive before it.
X11ReadReply proc
    db 55h,8bh,0ech,83h,0c4h,0fch,8dh,05h,5ch,32h,0eh,16h,6ah,20h,50h,0ffh
    db 35h,0eeh,3fh,1ah,08h,0e8h,74h,0ffh,0ffh,0ffh,85h,0c0h,75h,47h,0a0h,5ch
    db 32h,0eh,16h,84h,0c0h,74h,3ch,3ch,01h,74h,07h,0e8h,61h,12h,00h,00h
    db 0ebh,0d4h,0a1h,60h,32h,0eh,16h,0c1h,0e0h,02h,89h,45h,0fch,85h,0c0h,74h
    db 1eh,3dh,00h,00h,01h,00h,77h,1dh,8dh,0dh,7ch,32h,0eh,16h,50h,51h
    db 0ffh,35h,0eeh,3fh,1ah,08h,0e8h,33h,0ffh,0ffh,0ffh,85h,0c0h,75h,06h,33h
    db 0c0h,0c9h,0c3h,0ebh,0a1h,0b8h,0ffh,0ffh,0ffh,0ffh,0c9h,0c3h
X11ReadReply endp

; Round trip with GetInputFocus, then serve a requested pointer warp.
X11Sync proc
    db 0c6h,05h,0d4h,0afh,0ch,16h,2bh,0c6h,05h,0d5h,0afh,0ch,16h,00h,66h,0c7h
    db 05h,0d6h,0afh,0ch,16h,01h,00h,6ah,04h,68h,0d4h,0afh,0ch,16h,0e8h,59h
    db 0ffh,0ffh,0ffh,0e8h,6ch,0ffh,0ffh,0ffh,0e8h,44h,0fh,00h,00h,0c3h
X11Sync endp

; Read one 32-byte packet.
X11ReadPacket proc
    db 6ah,20h,68h,5ch,32h,0eh,16h,0ffh,35h,0eeh,3fh,1ah,08h,0e8h,0e2h,0feh
    db 0ffh,0ffh,0c3h
X11ReadPacket endp

; Connect to the display socket, by path first, then in the abstract namespace.
X11Connect proc uses ebx esi edi
    db 53h,56h,57h,68h,0b8h,3fh,1ah,08h,0e8h,49h,0feh,0ffh,0ffh,85h,0c0h,0fh
    db 84h,0d5h,01h,00h,00h,8bh,0f0h,8ah,06h,84h,0c0h,0fh,84h,0c9h,01h,00h
    db 00h,3ch,3ah,74h,03h,46h,0ebh,0efh,46h,0bfh,38h,0aeh,0ch,16h,33h,0c9h
    db 33h,0d2h,8ah,06h,3ch,30h,72h,18h,3ch,39h,77h,14h,83h,0f9h,0eh,73h
    db 0fh,88h,04h,0fh,41h,6bh,0d2h,0ah,83h,0e8h,30h,03h,0d0h,46h,0ebh,0e2h
    db 85h,0c9h,74h,06h,0c6h,04h,0fh,00h,0ebh,0eh,0c6h,07h,30h,0c6h,47h,01h
    db 00h,0b9h,01h,00h,00h,00h,33h,0d2h,89h,0dh,48h,0aeh,0ch,16h,89h,15h
    db 4ch,0aeh,0ch,16h,0beh,87h,3fh,1ah,08h,0bfh,50h,0aeh,0ch,16h,0ach,84h
    db 0c0h,74h,03h,0aah,0ebh,0f8h,0beh,38h,0aeh,0ch,16h,0ach,84h,0c0h,74h,03h
    db 0aah,0ebh,0f8h,0c6h,07h,00h,0bfh,7ch,32h,0fh,16h,33h,0c0h,0b9h,20h,00h
    db 00h,00h,0f3h,0abh,66h,0c7h,05h,7ch,32h,0fh,16h,01h,00h,0beh,50h,0aeh
    db 0ch,16h,0bfh,7eh,32h,0fh,16h,0ach,84h,0c0h,74h,03h,0aah,0ebh,0f8h,83h
    db 0ech,10h,0c7h,04h,24h,01h,00h,00h,00h,0c7h,44h,24h,04h,01h,00h,00h
    db 00h,0c7h,44h,24h,08h,00h,00h,00h,00h,0b8h,66h,00h,00h,00h,0bbh,01h
    db 00h,00h,00h,8bh,0cch,0cdh,80h,83h,0c4h,10h,85h,0c0h,0fh,88h,0f8h,00h
    db 00h,00h,0a3h,0eeh,3fh,1ah,08h,83h,0ech,10h,89h,04h,24h,0c7h,44h,24h
    db 04h,7ch,32h,0fh,16h,0c7h,44h,24h,08h,6eh,00h,00h,00h,0b8h,66h,00h
    db 00h,00h,0bbh,03h,00h,00h,00h,8bh,0cch,0cdh,80h,83h,0c4h,10h,85h,0c0h
    db 0fh,89h,0a7h,00h,00h,00h,8bh,1dh,0eeh,3fh,1ah,08h,0b8h,06h,00h,00h
    db 00h,0cdh,80h,0bfh,7ch,32h,0fh,16h,33h,0c0h,0b9h,20h,00h,00h,00h,0f3h
    db 0abh,66h,0c7h,05h,7ch,32h,0fh,16h,01h,00h,0c6h,05h,7eh,32h,0fh,16h
    db 00h,0beh,50h,0aeh,0ch,16h,0bfh,7fh,32h,0fh,16h,33h,0c9h,0ach,0aah,41h
    db 84h,0c0h,75h,0f9h,83h,0c1h,02h,89h,0dh,0d0h,0aeh,0ch,16h,83h,0ech,10h
    db 0c7h,04h,24h,01h,00h,00h,00h,0c7h,44h,24h,04h,01h,00h,00h,00h,0c7h
    db 44h,24h,08h,00h,00h,00h,00h,0b8h,66h,00h,00h,00h,0bbh,01h,00h,00h
    db 00h,8bh,0cch,0cdh,80h,83h,0c4h,10h,85h,0c0h,78h,4eh,0a3h,0eeh,3fh,1ah
    db 08h,83h,0ech,10h,89h,04h,24h,0c7h,44h,24h,04h,7ch,32h,0fh,16h,0a1h
    db 0d0h,0aeh,0ch,16h,89h,44h,24h,08h,0b8h,66h,00h,00h,00h,0bbh,03h,00h
    db 00h,00h,8bh,0cch,0cdh,80h,83h,0c4h,10h,85h,0c0h,78h,06h,33h,0c0h,5fh
    db 5eh,5bh,0c3h,8bh,1dh,0eeh,3fh,1ah,08h,0b8h,06h,00h,00h,00h,0cdh,80h
    db 0c7h,05h,0eeh,3fh,1ah,08h,0ffh,0ffh,0ffh,0ffh,0b8h,0ffh,0ffh,0ffh,0ffh,5fh
    db 5eh,5bh,0c3h
X11Connect endp

; Look up the MIT-MAGIC-COOKIE-1 entry for this display.
X11LoadAuth proc uses ebx esi edi edx ecx
    db 55h,8bh,0ech,83h,0c4h,0e0h,53h,56h,57h,52h,51h,0c7h,05h,54h,32h,0eh
    db 16h,00h,00h,00h,00h,0c7h,05h,58h,32h,0eh,16h,00h,00h,00h,00h,68h
    db 0c0h,3fh,1ah,08h,0e8h,3ah,0fch,0ffh,0ffh,85h,0c0h,75h,47h,68h,0cbh,3fh
    db 1ah,08h,0e8h,2ch,0fch,0ffh,0ffh,85h,0c0h,0fh,84h,0ceh,01h,00h,00h,8bh
    db 0f0h,0bfh,0d4h,0aeh,0ch,16h,0b9h,0c8h,00h,00h,00h,8ah,06h,84h,0c0h,74h
    db 0dh,49h,0fh,84h,0b5h,01h,00h,00h,88h,07h,47h,46h,0ebh,0edh,0beh,98h
    db 3fh,1ah,08h,8ah,06h,88h,07h,47h,46h,84h,0c0h,75h,0f6h,0b8h,0d4h,0aeh
    db 0ch,16h,0ebh,27h,8bh,0f0h,0bfh,0d4h,0aeh,0ch,16h,0b9h,0c8h,00h,00h,00h
    db 8ah,06h,84h,0c0h,74h,0dh,49h,0fh,84h,80h,01h,00h,00h,88h,07h,47h
    db 46h,0ebh,0edh,0c6h,07h,00h,0b8h,0d4h,0aeh,0ch,16h,8bh,0d8h,0b8h,05h,00h
    db 00h,00h,33h,0c9h,33h,0d2h,0cdh,80h,85h,0c0h,0fh,88h,5dh,01h,00h,00h
    db 8bh,0d8h,0beh,0d4h,31h,0dh,16h,0bfh,0d4h,31h,0eh,16h,8bh,0d7h,2bh,0d6h
    db 7eh,16h,0b8h,03h,00h,00h,00h,8bh,0ceh,0cdh,80h,83h,0f8h,0fch,74h,0ech
    db 85h,0c0h,7eh,04h,03h,0f0h,0ebh,0e4h,8bh,0dbh,0b8h,06h,00h,00h,00h,0cdh
    db 80h,0c7h,45h,0fch,0d4h,31h,0dh,16h,89h,75h,0f8h,8bh,7dh,0fch,8dh,47h
    db 02h,3bh,45h,0f8h,0fh,87h,13h,01h,00h,00h,83h,0c7h,02h,0fh,0b7h,07h
    db 66h,0c1h,0c0h,08h,83h,0c7h,02h,03h,0f8h,3bh,7dh,0f8h,0fh,87h,0fbh,00h
    db 00h,00h,8dh,47h,02h,3bh,45h,0f8h,0fh,87h,0efh,00h,00h,00h,0fh,0b7h
    db 07h,66h,0c1h,0c0h,08h,83h,0c7h,02h,89h,7dh,0f4h,89h,45h,0f0h,03h,0f8h
    db 3bh,7dh,0f8h,0fh,87h,0d4h,00h,00h,00h,8dh,47h,02h,3bh,45h,0f8h,0fh
    db 87h,0c8h,00h,00h,00h,0fh,0b7h,07h,66h,0c1h,0c0h,08h,83h,0c7h,02h,89h
    db 7dh,0ech,89h,45h,0e8h,03h,0f8h,3bh,7dh,0f8h,0fh,87h,0adh,00h,00h,00h
    db 8dh,47h,02h,3bh,45h,0f8h,0fh,87h,0a1h,00h,00h,00h,0fh,0b7h,07h,66h
    db 0c1h,0c0h,08h,83h,0c7h,02h,89h,7dh,0e4h,89h,45h,0e0h,03h,0f8h,3bh,7dh
    db 0f8h,0fh,87h,86h,00h,00h,00h,89h,7dh,0fch,83h,7dh,0e8h,12h,0fh,85h
    db 57h,0ffh,0ffh,0ffh,8bh,75h,0ech,0bfh,0a5h,3fh,1ah,08h,0b9h,12h,00h,00h
    db 00h,0f3h,0a6h,0fh,85h,42h,0ffh,0ffh,0ffh,8bh,45h,0f0h,3bh,05h,48h,0aeh
    db 0ch,16h,0fh,85h,33h,0ffh,0ffh,0ffh,8bh,75h,0f4h,0bfh,38h,0aeh,0ch,16h
    db 8bh,0c8h,0f3h,0a6h,0fh,85h,21h,0ffh,0ffh,0ffh,8bh,45h,0e8h,83h,0f8h,40h
    db 76h,05h,0b8h,40h,00h,00h,00h,0a3h,54h,32h,0eh,16h,8bh,75h,0ech,0bfh
    db 0d4h,31h,0eh,16h,8bh,0c8h,0f3h,0a4h,8bh,45h,0e0h,83h,0f8h,40h,76h,05h
    db 0b8h,40h,00h,00h,00h,0a3h,58h,32h,0eh,16h,8bh,75h,0e4h,0bfh,14h,32h
    db 0eh,16h,8bh,0c8h,0f3h,0a4h,59h,5ah,5fh,5eh,5bh,0c9h,0c3h,59h,5ah,5fh
    db 5eh,5bh,0c9h,0c3h
X11LoadAuth endp

; Send the connection setup and keep the first screen of the answer.
X11SetupConnection proc uses ebx esi edi
    db 55h,8bh,0ech,83h,0c4h,0e0h,53h,56h,57h,0bfh,0d4h,0afh,0ch,16h,33h,0c0h
    db 0b9h,80h,00h,00h,00h,0f3h,0abh,0c6h,05h,0d4h,0afh,0ch,16h,6ch,0c6h,05h
    db 0d6h,0afh,0ch,16h,0bh,66h,0a1h,54h,32h,0eh,16h,66h,0a3h,0dah,0afh,0ch
    db 16h,66h,0a1h,58h,32h,0eh,16h,66h,0a3h,0dch,0afh,0ch,16h,8dh,3dh,0e0h
    db 0afh,0ch,16h,0beh,0d4h,31h,0eh,16h,8bh,0dh,54h,32h,0eh,16h,0f3h,0a4h
    db 8bh,0c7h,2dh,0d4h,0afh,0ch,16h,83h,0c0h,03h,83h,0e0h,0fch,8dh,0b8h,0d4h
    db 0afh,0ch,16h,0beh,14h,32h,0eh,16h,8bh,0dh,58h,32h,0eh,16h,0f3h,0a4h
    db 8bh,0c7h,2dh,0d4h,0afh,0ch,16h,83h,0c0h,03h,83h,0e0h,0fch,50h,68h,0d4h
    db 0afh,0ch,16h,0ffh,35h,0eeh,3fh,1ah,08h,0e8h,0ah,0fah,0ffh,0ffh,85h,0c0h
    db 0fh,85h,4ch,01h,00h,00h,6ah,08h,68h,7ch,32h,0eh,16h,0ffh,35h,0eeh
    db 3fh,1ah,08h,0e8h,32h,0fah,0ffh,0ffh,85h,0c0h,0fh,85h,32h,01h,00h,00h
    db 80h,3dh,7ch,32h,0eh,16h,01h,0fh,85h,25h,01h,00h,00h,0fh,0b7h,05h
    db 82h,32h,0eh,16h,0c1h,0e0h,02h,3dh,00h,80h,00h,00h,0fh,87h,10h,01h
    db 00h,00h,50h,68h,0d4h,0b1h,0ch,16h,0ffh,35h,0eeh,3fh,1ah,08h,0e8h,0f7h
    db 0f9h,0ffh,0ffh,85h,0c0h,0fh,85h,0f7h,00h,00h,00h,0beh,0d4h,0b1h,0ch,16h
    db 8bh,46h,04h,0a3h,0f8h,0adh,0ch,16h,8bh,46h,08h,0a3h,0fch,0adh,0ch,16h
    db 0fh,0b7h,46h,12h,0a3h,0f4h,0adh,0ch,16h,0fh,0b6h,46h,14h,89h,45h,0f0h
    db 0fh,0b6h,46h,15h,89h,45h,0f4h,0fh,0b6h,46h,1ah,0a3h,14h,0aeh,0ch,16h
    db 0fh,0b6h,46h,1bh,0a3h,18h,0aeh,0ch,16h,0fh,0b7h,46h,10h,89h,45h,0fch
    db 83h,0c0h,03h,83h,0e0h,0fch,89h,45h,0f8h,0b8h,20h,00h,00h,00h,03h,45h
    db 0f8h,89h,45h,0ech,8bh,45h,0f4h,0c1h,0e0h,03h,03h,45h,0ech,05h,0d4h,0b1h
    db 0ch,16h,89h,45h,0e8h,8bh,0f8h,8bh,07h,0a3h,0d8h,0adh,0ch,16h,8bh,47h
    db 08h,0a3h,0ch,0aeh,0ch,16h,8bh,47h,0ch,0a3h,10h,0aeh,0ch,16h,0fh,0b7h
    db 47h,14h,0a3h,0e4h,0adh,0ch,16h,0fh,0b7h,47h,16h,0a3h,0e8h,0adh,0ch,16h
    db 8bh,47h,20h,0a3h,0dch,0adh,0ch,16h,0fh,0b6h,47h,26h,0a3h,0e0h,0adh,0ch
    db 16h,0c7h,05h,0ech,0adh,0ch,16h,20h,00h,00h,00h,0c7h,05h,0f0h,0adh,0ch
    db 16h,20h,00h,00h,00h,33h,0dbh,8bh,75h,0ech,81h,0c6h,0d4h,0b1h,0ch,16h
    db 8bh,4dh,0f4h,85h,0c9h,74h,24h,8ah,06h,3ah,05h,0e0h,0adh,0ch,16h,75h
    db 14h,0fh,0b6h,46h,01h,0a3h,0ech,0adh,0ch,16h,0fh,0b6h,46h,02h,0a3h,0f0h
    db 0adh,0ch,16h,0ebh,06h,83h,0c6h,08h,49h,0ebh,0d8h,33h,0c0h,5fh,5eh,5bh
    db 0c9h,0c3h,0b8h,0ffh,0ffh,0ffh,0ffh,5fh,5eh,5bh,0c9h,0c3h
X11SetupConnection endp

; Set WM_NAME.
X11SetTitle proc uses ebx esi edi
    db 53h,56h,57h,0bfh,0d4h,0afh,0ch,16h,33h,0c0h,0b9h,10h,00h,00h,00h,0f3h
    db 0abh,0c6h,05h,0d4h,0afh,0ch,16h,12h,0c6h,05h,0d5h,0afh,0ch,16h,01h,66h
    db 0c7h,05h,0d6h,0afh,0ch,16h,0ah,00h,0a1h,04h,0aeh,0ch,16h,0a3h,0d8h,0afh
    db 0ch,16h,0c7h,05h,0dch,0afh,0ch,16h,27h,00h,00h,00h,0c7h,05h,0e0h,0afh
    db 0ch,16h,1fh,00h,00h,00h,0c6h,05h,0e4h,0afh,0ch,16h,08h,0c7h,05h,0e8h
    db 0afh,0ch,16h,0eh,00h,00h,00h,0beh,0e0h,3fh,1ah,08h,8dh,3dh,0ech,0afh
    db 0ch,16h,0b9h,0eh,00h,00h,00h,0f3h,0a4h,6ah,28h,68h,0d4h,0afh,0ch,16h
    db 0e8h,0d3h,0f8h,0ffh,0ffh,5fh,5eh,5bh,0c3h
X11SetTitle endp

; Use the first RandR monitor, otherwise the whole root window.
X11QueryMonitor proc uses ebx esi edi
    db 53h,56h,57h,0a1h,0e4h,0adh,0ch,16h,0a3h,24h,37h,0fh,16h,0a1h,0e8h,0adh
    db 0ch,16h,0a3h,28h,37h,0fh,16h,0c7h,05h,1ch,37h,0fh,16h,00h,00h,00h
    db 00h,0c7h,05h,20h,37h,0fh,16h,00h,00h,00h,00h,0bfh,0d4h,0afh,0ch,16h
    db 33h,0c0h,0b9h,08h,00h,00h,00h,0f3h,0abh,0c6h,05h,0d4h,0afh,0ch,16h,62h
    db 66h,0c7h,05h,0d6h,0afh,0ch,16h,04h,00h,66h,0c7h,05h,0d8h,0afh,0ch,16h
    db 05h,00h,0c7h,05h,0dch,0afh,0ch,16h,52h,41h,4eh,44h,0c6h,05h,0e0h,0afh
    db 0ch,16h,52h,6ah,10h,68h,0d4h,0afh,0ch,16h,0e8h,60h,0f8h,0ffh,0ffh,0e8h
    db 73h,0f8h,0ffh,0ffh,85h,0c0h,0fh,85h,0dah,00h,00h,00h,80h,3dh,64h,32h
    db 0eh,16h,00h,0fh,84h,0cdh,00h,00h,00h,0fh,0b6h,05h,65h,32h,0eh,16h
    db 0a3h,2ch,37h,0fh,16h,85h,0c0h,0fh,84h,0b9h,00h,00h,00h,0bfh,0d4h,0afh
    db 0ch,16h,33h,0c0h,0b9h,08h,00h,00h,00h,0f3h,0abh,0a0h,2ch,37h,0fh,16h
    db 0a2h,0d4h,0afh,0ch,16h,0c6h,05h,0d5h,0afh,0ch,16h,2ah,66h,0c7h,05h,0d6h
    db 0afh,0ch,16h,03h,00h,0a1h,0d8h,0adh,0ch,16h,0a3h,0d8h,0afh,0ch,16h,0c6h
    db 05h,0dch,0afh,0ch,16h,00h,6ah,0ch,68h,0d4h,0afh,0ch,16h,0e8h,0edh,0f7h
    db 0ffh,0ffh,0e8h,00h,0f8h,0ffh,0ffh,85h,0c0h,75h,6bh,0a1h,68h,32h,0eh,16h
    db 85h,0c0h,74h,62h,0fh,0b7h,05h,88h,32h,0eh,16h,85h,0c0h,74h,57h,0a3h
    db 24h,37h,0fh,16h,0fh,0b7h,05h,8ah,32h,0eh,16h,85h,0c0h,74h,1fh,0a3h
    db 28h,37h,0fh,16h,0fh,0bfh,05h,84h,32h,0eh,16h,0a3h,1ch,37h,0fh,16h
    db 0fh,0bfh,05h,86h,32h,0eh,16h,0a3h,20h,37h,0fh,16h,0ebh,28h,0a1h,0e4h
    db 0adh,0ch,16h,0a3h,24h,37h,0fh,16h,0a1h,0e8h,0adh,0ch,16h,0a3h,28h,37h
    db 0fh,16h,0c7h,05h,1ch,37h,0fh,16h,00h,00h,00h,00h,0c7h,05h,20h,37h
    db 0fh,16h,00h,00h,00h,00h,5fh,5eh,5bh,0c3h
X11QueryMonitor endp

; Remember the major opcode of XTEST, zero without the extension.
X11QueryXTest proc uses ebx esi edi
    db 53h,56h,57h,0c7h,05h,30h,37h,0fh,16h,00h,00h,00h,00h,0bfh,0d4h,0afh
    db 0ch,16h,33h,0c0h,0b9h,08h,00h,00h,00h,0f3h,0abh,0c6h,05h,0d4h,0afh,0ch
    db 16h,62h,66h,0c7h,05h,0d6h,0afh,0ch,16h,04h,00h,66h,0c7h,05h,0d8h,0afh
    db 0ch,16h,05h,00h,0c7h,05h,0dch,0afh,0ch,16h,58h,54h,45h,53h,0c6h,05h
    db 0e0h,0afh,0ch,16h,54h,6ah,10h,68h,0d4h,0afh,0ch,16h,0e8h,24h,0f7h,0ffh
    db 0ffh,0e8h,37h,0f7h,0ffh,0ffh,85h,0c0h,75h,15h,80h,3dh,64h,32h,0eh,16h
    db 00h,74h,0ch,0fh,0b6h,05h,65h,32h,0eh,16h,0a3h,30h,37h,0fh,16h,5fh
    db 5eh,5bh,0c3h
X11QueryXTest endp

; Create, title and map the centred window and give it the focus.
X11CreateWindow proc uses ebx esi edi
    db 53h,56h,57h,0b8h,0c0h,03h,00h,00h,0bah,1ch,02h,00h,00h,83h,3dh,40h
    db 7bh,1ah,08h,00h,75h,22h,81h,3dh,24h,37h,0fh,16h,56h,05h,00h,00h
    db 72h,16h,81h,3dh,28h,37h,0fh,16h,00h,03h,00h,00h,72h,0ah,0b8h,56h
    db 05h,00h,00h,0bah,00h,03h,00h,00h,0a3h,14h,37h,0fh,16h,89h,15h,18h
    db 37h,0fh,16h,8bh,0dh,24h,37h,0fh,16h,2bh,0c8h,79h,02h,33h,0c9h,0d1h
    db 0e9h,03h,0dh,1ch,37h,0fh,16h,89h,0dh,0ch,37h,0fh,16h,8bh,1dh,28h
    db 37h,0fh,16h,2bh,0dah,79h,02h,33h,0dbh,0d1h,0ebh,03h,1dh,20h,37h,0fh
    db 16h,89h,1dh,10h,37h,0fh,16h,0e8h,6eh,0f6h,0ffh,0ffh,0a3h,04h,0aeh,0ch
    db 16h,0e8h,64h,0f6h,0ffh,0ffh,0a3h,08h,0aeh,0ch,16h,0bfh,0d4h,0afh,0ch,16h
    db 33h,0c0h,0b9h,10h,00h,00h,00h,0f3h,0abh,0c6h,05h,0d4h,0afh,0ch,16h,01h
    db 0c6h,05h,0d5h,0afh,0ch,16h,00h,66h,0c7h,05h,0d6h,0afh,0ch,16h,0ah,00h
    db 0a1h,04h,0aeh,0ch,16h,0a3h,0d8h,0afh,0ch,16h,0a1h,0d8h,0adh,0ch,16h,0a3h
    db 0dch,0afh,0ch,16h,66h,0a1h,0ch,37h,0fh,16h,66h,0a3h,0e0h,0afh,0ch,16h
    db 66h,0a1h,10h,37h,0fh,16h,66h,0a3h,0e2h,0afh,0ch,16h,66h,0a1h,14h,37h
    db 0fh,16h,66h,0a3h,0e4h,0afh,0ch,16h,66h,0a1h,18h,37h,0fh,16h,66h,0a3h
    db 0e6h,0afh,0ch,16h,66h,0c7h,05h,0e8h,0afh,0ch,16h,00h,00h,66h,0c7h,05h
    db 0eah,0afh,0ch,16h,01h,00h,0c7h,05h,0ech,0afh,0ch,16h,00h,00h,00h,00h
    db 0c7h,05h,0f0h,0afh,0ch,16h,02h,08h,00h,00h,0c7h,05h,0f4h,0afh,0ch,16h
    db 00h,00h,00h,00h,0c7h,05h,0f8h,0afh,0ch,16h,7fh,80h,22h,00h,6ah,28h
    db 68h,0d4h,0afh,0ch,16h,0e8h,0c8h,0f5h,0ffh,0ffh,0bfh,0d4h,0afh,0ch,16h,33h
    db 0c0h,0b9h,08h,00h,00h,00h,0f3h,0abh,0c6h,05h,0d4h,0afh,0ch,16h,37h,66h
    db 0c7h,05h,0d6h,0afh,0ch,16h,04h,00h,0a1h,08h,0aeh,0ch,16h,0a3h,0d8h,0afh
    db 0ch,16h,0a1h,04h,0aeh,0ch,16h,0a3h,0dch,0afh,0ch,16h,0c7h,05h,0e0h,0afh
    db 0ch,16h,00h,00h,00h,00h,6ah,10h,68h,0d4h,0afh,0ch,16h,0e8h,80h,0f5h
    db 0ffh,0ffh,0e8h,33h,0fch,0ffh,0ffh,0c6h,05h,0d4h,0afh,0ch,16h,08h,66h,0c7h
    db 05h,0d6h,0afh,0ch,16h,02h,00h,0a1h,04h,0aeh,0ch,16h,0a3h,0d8h,0afh,0ch
    db 16h,6ah,08h,68h,0d4h,0afh,0ch,16h,0e8h,55h,0f5h,0ffh,0ffh,0e8h,0d4h,0f5h
    db 0ffh,0ffh,0c6h,05h,0d4h,0afh,0ch,16h,2ah,0c6h,05h,0d5h,0afh,0ch,16h,01h
    db 66h,0c7h,05h,0d6h,0afh,0ch,16h,03h,00h,0a1h,04h,0aeh,0ch,16h,0a3h,0d8h
    db 0afh,0ch,16h,0c7h,05h,0dch,0afh,0ch,16h,00h,00h,00h,00h,6ah,0ch,68h
    db 0d4h,0afh,0ch,16h,0e8h,19h,0f5h,0ffh,0ffh,5fh,5eh,5bh,0c3h
X11CreateWindow endp

; Open the connection and the window. Zero means success.
X11Open proc
    db 0e8h,0d5h,0f5h,0ffh,0ffh,85h,0c0h,75h,5ah,0c7h,05h,34h,37h,0fh,16h,00h
    db 00h,00h,00h,68h,0d0h,3fh,1ah,08h,0e8h,13h,0f4h,0ffh,0ffh,85h,0c0h,74h
    db 0ah,0c7h,05h,34h,37h,0fh,16h,01h,00h,00h,00h,0e8h,9dh,0f7h,0ffh,0ffh
    db 0e8h,0ach,0f9h,0ffh,0ffh,85h,0c0h,75h,2ah,83h,3dh,0ech,0adh,0ch,16h,20h
    db 75h,21h,0e8h,0ffh,0fbh,0ffh,0ffh,0e8h,54h,0fdh,0ffh,0ffh,0e8h,0c2h,0fdh,0ffh
    db 0ffh,0e8h,13h,00h,00h,00h,0e8h,3eh,0f5h,0ffh,0ffh,0e8h,3dh,03h,00h,00h
    db 33h,0c0h,0c3h,0b8h,0ffh,0ffh,0ffh,0ffh,0c3h
X11Open endp

; Fill the action table for the fixed evdev key codes.
X11GetKeyboardMapping proc uses edi
    db 57h,0bfh,0ch,33h,0fh,16h,33h,0c0h,0b9h,00h,01h,00h,00h,0f3h,0abh,0c7h
    db 05h,70h,33h,0fh,16h,01h,00h,00h,00h,0c7h,05h,0a8h,33h,0fh,16h,02h
    db 00h,00h,00h,0c7h,05h,0a4h,33h,0fh,16h,04h,00h,00h,00h,0c7h,05h,0ach
    db 33h,0fh,16h,08h,00h,00h,00h,0c7h,05h,74h,33h,0fh,16h,10h,00h,00h
    db 00h,0c7h,05h,0b0h,33h,0fh,16h,00h,08h,00h,00h,0c7h,05h,6ch,33h,0fh
    db 16h,00h,10h,00h,00h,0c7h,05h,0d4h,33h,0fh,16h,20h,00h,00h,00h,0c7h
    db 05h,9ch,33h,0fh,16h,40h,00h,00h,00h,0c7h,05h,30h,33h,0fh,16h,00h
    db 00h,00h,20h,0c7h,05h,10h,34h,0fh,16h,00h,04h,00h,00h,0c7h,05h,68h
    db 33h,0fh,16h,00h,01h,00h,00h,0c7h,05h,0a0h,33h,0fh,16h,00h,02h,00h
    db 00h,0c7h,05h,78h,33h,0fh,16h,80h,00h,00h,00h,0c7h,05h,88h,34h,0fh
    db 16h,00h,00h,00h,10h,0c7h,05h,0d0h,34h,0fh,16h,04h,00h,00h,00h,0c7h
    db 05h,0c8h,34h,0fh,16h,01h,00h,00h,00h,0c7h,05h,0d4h,34h,0fh,16h,08h
    db 00h,00h,00h,0c7h,05h,0dch,34h,0fh,16h,02h,00h,00h,00h,33h,0c0h,5fh
    db 0c3h
X11GetKeyboardMapping endp

; Translate a keysym into an action bit.
option prologue:none
X11KeysymToAction proc uses ebx,keysym:dword
    db 55h,8bh,0ech,53h,8bh,45h,08h,83h,0f8h,41h,72h,08h,83h,0f8h,5ah,77h
    db 03h,83h,0c0h,20h,83h,0f8h,77h,0fh,84h,0deh,00h,00h,00h,83h,0f8h,73h
    db 0fh,84h,0dfh,00h,00h,00h,83h,0f8h,61h,0fh,84h,0e0h,00h,00h,00h,83h
    db 0f8h,64h,0fh,84h,0e1h,00h,00h,00h,83h,0f8h,65h,0fh,84h,0e2h,00h,00h
    db 00h,83h,0f8h,66h,0fh,84h,0e3h,00h,00h,00h,83h,0f8h,71h,0fh,84h,0e4h
    db 00h,00h,00h,83h,0f8h,72h,0fh,84h,0e5h,00h,00h,00h,83h,0f8h,20h,0fh
    db 84h,0e6h,00h,00h,00h,3dh,0e1h,0ffh,00h,00h,0fh,84h,0e5h,00h,00h,00h
    db 3dh,0e2h,0ffh,00h,00h,0fh,84h,0dah,00h,00h,00h,3dh,0e3h,0ffh,00h,00h
    db 0fh,84h,0d9h,00h,00h,00h,3dh,0e4h,0ffh,00h,00h,0fh,84h,0ceh,00h,00h
    db 00h,3dh,0dh,0ffh,00h,00h,0fh,84h,0cdh,00h,00h,00h,3dh,8dh,0ffh,00h
    db 00h,0fh,84h,0c2h,00h,00h,00h,3dh,09h,0ffh,00h,00h,0fh,84h,0c1h,00h
    db 00h,00h,3dh,51h,0ffh,00h,00h,0fh,84h,0c0h,00h,00h,00h,3dh,52h,0ffh
    db 00h,00h,0fh,84h,0bfh,00h,00h,00h,3dh,53h,0ffh,00h,00h,0fh,84h,0beh
    db 00h,00h,00h,3dh,54h,0ffh,00h,00h,0fh,84h,0bdh,00h,00h,00h,3dh,1bh
    db 0ffh,00h,00h,0fh,84h,0bch,00h,00h,00h,3dh,0c8h,0ffh,00h,00h,0fh,84h
    db 0bbh,00h,00h,00h,33h,0c0h,5bh,0c9h,0c2h,04h,00h,0b8h,01h,00h,00h,00h
    db 5bh,0c9h,0c2h,04h,00h,0b8h,02h,00h,00h,00h,5bh,0c9h,0c2h,04h,00h,0b8h
    db 04h,00h,00h,00h,5bh,0c9h,0c2h,04h,00h,0b8h,08h,00h,00h,00h,5bh,0c9h
    db 0c2h,04h,00h,0b8h,10h,00h,00h,00h,5bh,0c9h,0c2h,04h,00h,0b8h,00h,08h
    db 00h,00h,5bh,0c9h,0c2h,04h,00h,0b8h,00h,10h,00h,00h,5bh,0c9h,0c2h,04h
    db 00h,0b8h,80h,00h,00h,00h,5bh,0c9h,0c2h,04h,00h,0b8h,00h,04h,00h,00h
    db 5bh,0c9h,0c2h,04h,00h,0b8h,20h,00h,00h,00h,5bh,0c9h,0c2h,04h,00h,0b8h
    db 00h,02h,00h,00h,5bh,0c9h,0c2h,04h,00h,0b8h,40h,00h,00h,00h,5bh,0c9h
    db 0c2h,04h,00h,0b8h,00h,01h,00h,00h,5bh,0c9h,0c2h,04h,00h,0b8h,04h,00h
    db 00h,00h,5bh,0c9h,0c2h,04h,00h,0b8h,01h,00h,00h,00h,5bh,0c9h,0c2h,04h
    db 00h,0b8h,08h,00h,00h,00h,5bh,0c9h,0c2h,04h,00h,0b8h,02h,00h,00h,00h
    db 5bh,0c9h,0c2h,04h,00h,0b8h,00h,00h,00h,20h,5bh,0c9h,0c2h,04h,00h,0b8h
    db 00h,00h,00h,10h,5bh,0c9h,0c2h,04h,00h
X11KeysymToAction endp
option prologue:prologuedef

; Apply a key or button change to the shared input state.
option prologue:none
X11ApplyAction proc uses ebx,action:dword,down:dword
    db 55h,8bh,0ech,53h,8bh,5dh,08h,8bh,45h,0ch,81h,0fbh,00h,00h,00h,20h
    db 75h,12h,85h,0c0h,74h,4ah,0c7h,05h,64h,0f7h,0bfh,0ch,00h,00h,00h,00h
    db 0ebh,3eh,0ebh,3ch,81h,0fbh,00h,00h,00h,10h,75h,12h,85h,0c0h,74h,30h
    db 0c7h,05h,50h,37h,0fh,16h,01h,00h,00h,00h,0ebh,24h,0ebh,22h,0bh,0dbh
    db 75h,04h,0ebh,1ch,0ebh,1ah,0bh,0c0h,74h,0eh,09h,1dh,48h,37h,0fh,16h
    db 09h,1dh,4ch,37h,0fh,16h,0ebh,08h,0f7h,0d3h,21h,1dh,48h,37h,0fh,16h
    db 5bh,0c9h,0c2h,08h,00h
X11ApplyAction endp
option prologue:prologuedef

; Return the monotonic clock in milliseconds.
X11NowMillis proc uses ebx ecx edx
    db 55h,8bh,0ech,83h,0c4h,0f8h,53h,51h,52h,0b8h,09h,01h,00h,00h,0bbh,01h
    db 00h,00h,00h,8dh,4dh,0f8h,0cdh,80h,8bh,45h,0f8h,69h,0c0h,0e8h,03h,00h
    db 00h,8bh,4dh,0fch,50h,8bh,0c1h,33h,0d2h,0b9h,40h,42h,0fh,00h,0f7h,0f1h
    db 5ah,03h,0c2h,5ah,59h,5bh,0c9h,0c3h
X11NowMillis endp

; Remember the time of this input event.
X11TouchInput proc uses eax
    db 50h,0e8h,0c2h,0ffh,0ffh,0ffh,0a3h,54h,8dh,9ah,08h,58h,0c3h
X11TouchInput endp

; Ask for the window origin on the root window.
X11QueryOrigin proc uses ebx esi edi
    db 53h,56h,57h,0bfh,0d4h,0afh,0ch,16h,33h,0c0h,0b9h,08h,00h,00h,00h,0f3h
    db 0abh,0c6h,05h,0d4h,0afh,0ch,16h,28h,66h,0c7h,05h,0d6h,0afh,0ch,16h,04h
    db 00h,0a1h,04h,0aeh,0ch,16h,0a3h,0d8h,0afh,0ch,16h,0a1h,0d8h,0adh,0ch,16h
    db 0a3h,0dch,0afh,0ch,16h,6ah,10h,68h,0d4h,0afh,0ch,16h,0e8h,37h,0f1h,0ffh
    db 0ffh,0e8h,4ah,0f1h,0ffh,0ffh,85h,0c0h,75h,28h,0fh,0b7h,05h,68h,32h,0eh
    db 16h,3bh,05h,0e4h,0adh,0ch,16h,73h,19h,0a3h,24h,0aeh,0ch,16h,0fh,0b7h
    db 05h,6ah,32h,0eh,16h,3bh,05h,0e8h,0adh,0ch,16h,73h,05h,0a3h,28h,0aeh
    db 0ch,16h,5fh,5eh,5bh,0c3h
X11QueryOrigin endp

; Centre the pointer with XTEST, otherwise with WarpPointer. Off under WSL.
X11WarpPointer proc uses ebx esi edi
    db 53h,56h,57h,83h,3dh,34h,37h,0fh,16h,00h,75h,7dh,0a1h,30h,37h,0fh
    db 16h,85h,0c0h,74h,78h,0bfh,0d4h,0afh,0ch,16h,33h,0c0h,0b9h,0ch,00h,00h
    db 00h,0f3h,0abh,0a0h,30h,37h,0fh,16h,0a2h,0d4h,0afh,0ch,16h,0c6h,05h,0d5h
    db 0afh,0ch,16h,02h,66h,0c7h,05h,0d6h,0afh,0ch,16h,09h,00h,0c6h,05h,0d8h
    db 0afh,0ch,16h,06h,0c6h,05h,0d9h,0afh,0ch,16h,00h,0a1h,24h,0aeh,0ch,16h
    db 03h,05h,1ch,0aeh,0ch,16h,3bh,05h,0e4h,0adh,0ch,16h,73h,2bh,66h,0a3h
    db 0ech,0afh,0ch,16h,0a1h,28h,0aeh,0ch,16h,03h,05h,20h,0aeh,0ch,16h,3bh
    db 05h,0e8h,0adh,0ch,16h,73h,12h,66h,0a3h,0eeh,0afh,0ch,16h,6ah,24h,68h
    db 0d4h,0afh,0ch,16h,0e8h,79h,0f0h,0ffh,0ffh,5fh,5eh,5bh,0c3h,0bfh,0d4h,0afh
    db 0ch,16h,33h,0c0h,0b9h,08h,00h,00h,00h,0f3h,0abh,0c6h,05h,0d4h,0afh,0ch
    db 16h,29h,0c6h,05h,0d5h,0afh,0ch,16h,01h,66h,0c7h,05h,0d6h,0afh,0ch,16h
    db 06h,00h,0c7h,05h,0d8h,0afh,0ch,16h,00h,00h,00h,00h,0a1h,04h,0aeh,0ch
    db 16h,0a3h,0dch,0afh,0ch,16h,0a1h,1ch,0aeh,0ch,16h,66h,0a3h,0e8h,0afh,0ch
    db 16h,0a1h,20h,0aeh,0ch,16h,66h,0a3h,0eah,0afh,0ch,16h,6ah,18h,68h,0d4h
    db 0afh,0ch,16h,0e8h,1ah,0f0h,0ffh,0ffh,5fh,5eh,5bh,0c3h
X11WarpPointer endp

; Ask for a pointer warp at the next safe point.
X11RequestWarp proc
    db 0c7h,05h,34h,0aeh,0ch,16h,01h,00h,00h,00h,0c3h
X11RequestWarp endp

; Carry out requested pointer warps.
X11FlushWarp proc uses ebx esi edi
    db 53h,56h,57h,0ebh,14h,0c7h,05h,34h,0aeh,0ch,16h,00h,00h,00h,00h,0e8h
    db 7fh,0feh,0ffh,0ffh,0e8h,0f0h,0feh,0ffh,0ffh,83h,3dh,34h,0aeh,0ch,16h,00h
    db 74h,09h,83h,3dh,04h,0aeh,0ch,16h,00h,75h,0dah,5fh,5eh,5bh,0c3h
X11FlushWarp endp

; Take the pointer for looking around.
X11GrabPointer proc
    db 0c7h,05h,2ch,0aeh,0ch,16h,01h,00h,00h,00h,0c3h
X11GrabPointer endp

; Release the pointer.
X11UngrabPointer proc
    db 0c7h,05h,2ch,0aeh,0ch,16h,00h,00h,00h,00h,0c3h
X11UngrabPointer endp

; Move and resize the window.
option prologue:none
X11ConfigureWindow proc uses ebx,left:dword,top:dword,wide:dword,tall:dword
    db 55h,8bh,0ech,53h,0bfh,0d4h,0afh,0ch,16h,33h,0c0h,0b9h,0ch,00h,00h,00h
    db 0f3h,0abh,0c6h,05h,0d4h,0afh,0ch,16h,0ch,66h,0c7h,05h,0d6h,0afh,0ch,16h
    db 08h,00h,0a1h,04h,0aeh,0ch,16h,0a3h,0d8h,0afh,0ch,16h,0c7h,05h,0dch,0afh
    db 0ch,16h,1fh,00h,00h,00h,8bh,45h,08h,0a3h,0e0h,0afh,0ch,16h,8bh,45h
    db 0ch,0a3h,0e4h,0afh,0ch,16h,8bh,45h,10h,0a3h,0e8h,0afh,0ch,16h,8bh,45h
    db 14h,0a3h,0ech,0afh,0ch,16h,0c7h,05h,0f0h,0afh,0ch,16h,00h,00h,00h,00h
    db 6ah,20h,68h,0d4h,0afh,0ch,16h,0e8h,5ah,0efh,0ffh,0ffh,5bh,0c9h,0c2h,10h
    db 00h
X11ConfigureWindow endp
option prologue:prologuedef

; Clear a part of the window. Zero sizes reach to the border.
option prologue:none
X11ClearArea proc uses ebx,left:dword,top:dword,wide:dword,tall:dword
    db 55h,8bh,0ech,53h,0bfh,0d4h,0afh,0ch,16h,33h,0c0h,0b9h,08h,00h,00h,00h
    db 0f3h,0abh,0c6h,05h,0d4h,0afh,0ch,16h,3dh,0c6h,05h,0d5h,0afh,0ch,16h,00h
    db 66h,0c7h,05h,0d6h,0afh,0ch,16h,04h,00h,0a1h,04h,0aeh,0ch,16h,0a3h,0d8h
    db 0afh,0ch,16h,66h,8bh,45h,08h,66h,0a3h,0dch,0afh,0ch,16h,66h,8bh,45h
    db 0ch,66h,0a3h,0deh,0afh,0ch,16h,66h,8bh,45h,10h,66h,0a3h,0e0h,0afh,0ch
    db 16h,66h,8bh,45h,14h,66h,0a3h,0e2h,0afh,0ch,16h,6ah,10h,68h,0d4h,0afh
    db 0ch,16h,0e8h,0eeh,0eeh,0ffh,0ffh,5bh,0c9h,0c2h,10h,00h
X11ClearArea endp
option prologue:prologuedef

; Send the picture in strips that fit into one request.
option prologue:none
X11PutImage proc uses ebx esi edi,pixels:dword,wide:dword,tall:dword,left:dword,top:dword
    db 55h,8bh,0ech,83h,0c4h,0ech,53h,56h,57h,8bh,45h,0ch,0c1h,0e0h,02h,89h
    db 45h,0fch,0b8h,40h,0dh,03h,00h,33h,0d2h,0f7h,75h,0fch,83h,0f8h,01h,73h
    db 05h,0b8h,01h,00h,00h,00h,3bh,45h,10h,76h,03h,8bh,45h,10h,89h,45h
    db 0f8h,0c7h,45h,0f4h,00h,00h,00h,00h,8bh,45h,0f4h,3bh,45h,10h,0fh,83h
    db 0c5h,00h,00h,00h,8bh,4dh,10h,2bh,0c8h,3bh,4dh,0f8h,76h,03h,8bh,4dh
    db 0f8h,89h,4dh,0f0h,0bfh,0d4h,0afh,0ch,16h,33h,0c0h,0b9h,08h,00h,00h,00h
    db 0f3h,0abh,0c6h,05h,0d4h,0afh,0ch,16h,48h,0c6h,05h,0d5h,0afh,0ch,16h,02h
    db 8bh,45h,0f0h,0fh,0afh,45h,0fch,83h,0c0h,18h,0c1h,0e8h,02h,66h,0a3h,0d6h
    db 0afh,0ch,16h,0a1h,04h,0aeh,0ch,16h,0a3h,0d8h,0afh,0ch,16h,0a1h,08h,0aeh
    db 0ch,16h,0a3h,0dch,0afh,0ch,16h,66h,8bh,45h,0ch,66h,0a3h,0e0h,0afh,0ch
    db 16h,66h,8bh,45h,0f0h,66h,0a3h,0e2h,0afh,0ch,16h,66h,8bh,45h,14h,66h
    db 0a3h,0e4h,0afh,0ch,16h,66h,8bh,45h,18h,66h,03h,45h,0f4h,66h,0a3h,0e6h
    db 0afh,0ch,16h,0c6h,05h,0e8h,0afh,0ch,16h,00h,0a0h,0e0h,0adh,0ch,16h,0a2h
    db 0e9h,0afh,0ch,16h,6ah,18h,68h,0d4h,0afh,0ch,16h,0e8h,09h,0eeh,0ffh,0ffh
    db 8bh,45h,0f4h,0fh,0afh,45h,0fch,03h,45h,08h,8bh,4dh,0f0h,0fh,0afh,4dh
    db 0fch,51h,50h,0ffh,35h,0eeh,3fh,1ah,08h,0e8h,4fh,0edh,0ffh,0ffh,8bh,45h
    db 0f0h,01h,45h,0f4h,0e9h,2fh,0ffh,0ffh,0ffh,5fh,5eh,5bh,0c9h,0c2h,14h,00h
X11PutImage endp
option prologue:prologuedef

; Handle all waiting packets, then a requested F11 switch.
X11PumpEvents proc uses ebx esi edi
    db 53h,56h,57h,0a1h,0eeh,3fh,1ah,08h,0a3h,0fch,32h,0fh,16h,66h,0c7h,05h
    db 00h,33h,0fh,16h,01h,00h,66h,0c7h,05h,02h,33h,0fh,16h,00h,00h,0b8h
    db 0a8h,00h,00h,00h,0bbh,0fch,32h,0fh,16h,0b9h,01h,00h,00h,00h,33h,0d2h
    db 0cdh,80h,83h,0f8h,0fch,74h,0cch,85h,0c0h,7eh,2bh,0fh,0b7h,05h,02h,33h
    db 0fh,16h,0a9h,01h,00h,00h,00h,74h,1dh,0e8h,3dh,0eeh,0ffh,0ffh,85h,0c0h
    db 75h,14h,0a0h,5ch,32h,0eh,16h,84h,0c0h,74h,0a8h,3ch,01h,74h,0a4h,0e8h
    db 1eh,00h,00h,00h,0ebh,9dh,83h,3dh,50h,37h,0fh,16h,00h,74h,0fh,0c7h
    db 05h,50h,37h,0fh,16h,00h,00h,00h,00h,0e8h,2ch,03h,00h,00h,5fh,5eh
    db 5bh,0c3h
X11PumpEvents endp

; Handle one X event.
X11HandleEvent proc uses ebx esi edi
    db 53h,56h,57h,0a0h,5ch,32h,0eh,16h,3ch,02h,74h,44h,3ch,03h,74h,5fh
    db 3ch,04h,74h,7ah,3ch,05h,0fh,84h,91h,00h,00h,00h,3ch,06h,0fh,84h
    db 0a8h,00h,00h,00h,3ch,09h,0fh,84h,09h,01h,00h,00h,3ch,0ah,0fh,84h
    db 19h,01h,00h,00h,3ch,0ch,0fh,84h,5fh,01h,00h,00h,3ch,11h,0fh,84h
    db 5bh,01h,00h,00h,3ch,16h,0fh,84h,61h,01h,00h,00h,5fh,5eh,5bh,0c3h
    db 0e8h,7dh,0fbh,0ffh,0ffh,0fh,0b6h,05h,5dh,32h,0eh,16h,8bh,04h,85h,0ch
    db 33h,0fh,16h,6ah,01h,50h,0e8h,0cah,0fah,0ffh,0ffh,5fh,5eh,5bh,0c3h,0e8h
    db 5eh,0fbh,0ffh,0ffh,0fh,0b6h,05h,5dh,32h,0eh,16h,8bh,04h,85h,0ch,33h
    db 0fh,16h,6ah,00h,50h,0e8h,0abh,0fah,0ffh,0ffh,5fh,5eh,5bh,0c3h,0e8h,3fh
    db 0fbh,0ffh,0ffh,80h,3dh,5dh,32h,0eh,16h,01h,0fh,85h,49h,01h,00h,00h
    db 6ah,01h,6ah,10h,0e8h,8ch,0fah,0ffh,0ffh,5fh,5eh,5bh,0c3h,0e8h,20h,0fbh
    db 0ffh,0ffh,80h,3dh,5dh,32h,0eh,16h,01h,0fh,85h,2ah,01h,00h,00h,6ah
    db 00h,6ah,10h,0e8h,6dh,0fah,0ffh,0ffh,5fh,5eh,5bh,0c3h,0e8h,01h,0fbh,0ffh
    db 0ffh,83h,3dh,40h,7bh,1ah,08h,00h,0fh,85h,0bh,01h,00h,00h,83h,3dh
    db 44h,37h,0fh,16h,00h,0fh,84h,0feh,00h,00h,00h,83h,3dh,2ch,0aeh,0ch
    db 16h,00h,0fh,84h,0f1h,00h,00h,00h,0fh,0b7h,05h,74h,32h,0eh,16h,0fh
    db 0b7h,15h,76h,32h,0eh,16h,8bh,0c8h,2bh,0dh,1ch,0aeh,0ch,16h,8bh,0dah
    db 2bh,1dh,20h,0aeh,0ch,16h,8bh,0c1h,0bh,0c3h,0fh,84h,0c9h,00h,00h,00h
    db 01h,0dh,0fch,0ach,51h,0bh,29h,1dh,00h,0adh,51h,0bh,0e8h,10h,0fch,0ffh
    db 0ffh,5fh,5eh,5bh,0c3h,0c7h,05h,44h,37h,0fh,16h,01h,00h,00h,00h,0c7h
    db 05h,30h,0aeh,0ch,16h,01h,00h,00h,00h,5fh,5eh,5bh,0c3h,0c7h,05h,44h
    db 37h,0fh,16h,00h,00h,00h,00h,0c7h,05h,48h,37h,0fh,16h,00h,00h,00h
    db 00h,0c7h,05h,4ch,37h,0fh,16h,00h,00h,00h,00h,0c7h,05h,0fch,0ach,51h
    db 0bh,00h,00h,00h,00h,0c7h,05h,00h,0adh,51h,0bh,00h,00h,00h,00h,0c7h
    db 05h,30h,0aeh,0ch,16h,00h,00h,00h,00h,83h,3dh,40h,7bh,1ah,08h,00h
    db 75h,57h,0e8h,0efh,0fbh,0ffh,0ffh,5fh,5eh,5bh,0c3h,5fh,5eh,5bh,0c3h,0c7h
    db 05h,64h,0f7h,0bfh,0ch,00h,00h,00h,00h,5fh,5eh,5bh,0c3h,0fh,0b7h,05h
    db 70h,32h,0eh,16h,85h,0c0h,74h,31h,0a3h,54h,37h,0fh,16h,0fh,0b7h,05h
    db 72h,32h,0eh,16h,85h,0c0h,74h,21h,0a3h,58h,37h,0fh,16h,0e8h,8eh,00h
    db 00h,00h,83h,3dh,40h,7bh,1ah,08h,00h,75h,0eh,83h,3dh,2ch,0aeh,0ch
    db 16h,00h,74h,05h,0e8h,58h,0fbh,0ffh,0ffh,5fh,5eh,5bh,0c3h
X11HandleEvent endp

; Release the pointer and close the connection.
X11Close proc
    db 83h,3dh,0eeh,3fh,1ah,08h,00h,72h,25h,83h,3dh,2ch,0aeh,0ch,16h,00h
    db 74h,05h,0e8h,82h,0fbh,0ffh,0ffh,8bh,1dh,0eeh,3fh,1ah,08h,0b8h,06h,00h
    db 00h,00h,0cdh,80h,0c7h,05h,0eeh,3fh,1ah,08h,0ffh,0ffh,0ffh,0ffh,0c7h,05h
    db 04h,0aeh,0ch,16h,00h,00h,00h,00h,0c7h,05h,08h,0aeh,0ch,16h,00h,00h
    db 00h,00h,0c7h,05h,2ch,0aeh,0ch,16h,00h,00h,00h,00h,0c3h
X11Close endp

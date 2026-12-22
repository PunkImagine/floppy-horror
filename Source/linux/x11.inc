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

; Values of the requests below.
COPY_FROM_PARENT equ 0          ; CreateWindow
INPUT_OUTPUT equ 1
CW_BACK_PIXEL equ 2h
CW_EVENT_MASK equ 800h
WINDOW_EVENTS equ 22807fh       ; keys, buttons, enter, leave, motion, exposure, structure and focus
CONFIGURE_ALL equ 1fh           ; ConfigureWindow: x, y, width, height and border width
REVERT_POINTER_ROOT equ 1       ; SetInputFocus
CURRENT_TIME equ 0
Z_PIXMAP equ 2                  ; PutImage
STRIPBYTES equ 200000           ; picture bytes in one PutImage, below the 16-bit length limit
WINDOWWIDTH equ 1366            ; window of normal play
WINDOWHEIGHT equ 768
SMALLWIDTH equ 960              ; window of the probes and of small monitors
SMALLHEIGHT equ 540
FORWARD_ACTION equ 1            ; shared key bits without a name in state.inc
BACK_ACTION equ 2
LEFT_ACTION equ 4
RIGHT_ACTION equ 8
KC_ESCAPE equ 9                 ; X11 key codes, evdev code plus 8
KC_TAB equ 23
KC_Q equ 24
KC_W equ 25
KC_E equ 26
KC_R equ 27
KC_RETURN equ 36
KC_CONTROL_L equ 37
KC_A equ 38
KC_S equ 39
KC_D equ 40
KC_F equ 41
KC_SHIFT_L equ 50
KC_SPACE equ 65
KC_F11 equ 95
KC_UP equ 111
KC_LEFT equ 113
KC_RIGHT equ 114
KC_DOWN equ 116
XK_TAB equ 0ff09h               ; keysyms
XK_RETURN equ 0ff0dh
XK_ESCAPE equ 0ff1bh
XK_LEFT equ 0ff51h
XK_UP equ 0ff52h
XK_RIGHT equ 0ff53h
XK_DOWN equ 0ff54h
XK_KP_ENTER equ 0ff8dh
XK_F11 equ 0ffc8h
XK_SHIFT_L equ 0ffe1h
XK_SHIFT_R equ 0ffe2h
XK_CONTROL_L equ 0ffe3h
XK_CONTROL_R equ 0ffe4h

; Create, title and map the centred window and give it the focus.
X11CreateWindow proc uses ebx esi edi
    mov eax,SMALLWIDTH
    mov edx,SMALLHEIGHT
    .if !mode && xMonitorW >= WINDOWWIDTH && xMonitorH >= WINDOWHEIGHT
        mov eax,WINDOWWIDTH
        mov edx,WINDOWHEIGHT
    .endif
    mov xWindowW,eax
    mov xWindowH,edx
    mov ecx,xMonitorW
    sub ecx,eax
    .if SIGN?
        xor ecx,ecx
    .endif
    shr ecx,1
    add ecx,xMonitorX
    mov xWindowX,ecx
    mov ebx,xMonitorH
    sub ebx,edx
    .if SIGN?
        xor ebx,ebx
    .endif
    shr ebx,1
    add ebx,xMonitorY
    mov xWindowY,ebx
    call X11AllocID
    mov xWindow,eax
    call X11AllocID
    mov xContext,eax

    mov edi,offset xRequest
    xor eax,eax
    mov ecx,16
    rep stosd
    mov xRequest,X_CREATE_WINDOW
    mov xRequest[1],COPY_FROM_PARENT        ; depth
    mov word ptr xRequest[2],10
    mov eax,xWindow
    mov dword ptr xRequest[4],eax
    mov eax,xRoot
    mov dword ptr xRequest[8],eax
    mov ax,word ptr xWindowX
    mov word ptr xRequest[12],ax
    mov ax,word ptr xWindowY
    mov word ptr xRequest[14],ax
    mov ax,word ptr xWindowW
    mov word ptr xRequest[16],ax
    mov ax,word ptr xWindowH
    mov word ptr xRequest[18],ax
    mov word ptr xRequest[20],0             ; border width
    mov word ptr xRequest[22],INPUT_OUTPUT
    mov dword ptr xRequest[24],COPY_FROM_PARENT ; visual
    mov dword ptr xRequest[28],CW_BACK_PIXEL or CW_EVENT_MASK
    mov dword ptr xRequest[32],0            ; black background
    mov dword ptr xRequest[36],WINDOW_EVENTS
    invoke X11SendRequest,offset xRequest,40

    mov edi,offset xRequest
    xor eax,eax
    mov ecx,8
    rep stosd
    mov xRequest,X_CREATE_GC
    mov word ptr xRequest[2],4
    mov eax,xContext
    mov dword ptr xRequest[4],eax
    mov eax,xWindow
    mov dword ptr xRequest[8],eax
    mov dword ptr xRequest[12],0            ; all values at their defaults
    invoke X11SendRequest,offset xRequest,16
    call X11SetTitle

    mov xRequest,X_MAP_WINDOW
    mov word ptr xRequest[2],2
    mov eax,xWindow
    mov dword ptr xRequest[4],eax
    invoke X11SendRequest,offset xRequest,8
    call X11Sync

    mov xRequest,X_SET_INPUT_FOCUS
    mov xRequest[1],REVERT_POINTER_ROOT
    mov word ptr xRequest[2],3
    mov eax,xWindow
    mov dword ptr xRequest[4],eax
    mov dword ptr xRequest[8],CURRENT_TIME
    invoke X11SendRequest,offset xRequest,12
    ret
X11CreateWindow endp

; Open the connection and the window. Zero means success.
X11Open proc
    call X11Connect
    test eax,eax
    jnz failed
    mov underWsl,0
    invoke FindEnv,offset wslKey
    test eax,eax
    jz native
    mov underWsl,1
native:
    call X11LoadAuth
    call X11SetupConnection
    test eax,eax
    jnz failed
    cmp xPixelBits,32
    jne failed
    call X11QueryMonitor
    call X11QueryXTest
    call X11CreateWindow
    call X11GetKeyboardMapping
    call X11Sync
    call X11QueryOrigin
    xor eax,eax
    ret
failed:
    mov eax,-1
    ret
X11Open endp

; Fill the action table for the fixed evdev key codes. The keys keep their
; place on the keyboard whatever the layout is.
X11GetKeyboardMapping proc uses edi
    mov edi,offset xKeyActions
    xor eax,eax
    mov ecx,256
    rep stosd
    mov xKeyActions[KC_W*4],FORWARD_ACTION
    mov xKeyActions[KC_S*4],BACK_ACTION
    mov xKeyActions[KC_A*4],LEFT_ACTION
    mov xKeyActions[KC_D*4],RIGHT_ACTION
    mov xKeyActions[KC_E*4],USE_KEY
    mov xKeyActions[KC_F*4],TORCH_KEY
    mov xKeyActions[KC_Q*4],HIDE_KEY
    mov xKeyActions[KC_SHIFT_L*4],RUN_KEY
    mov xKeyActions[KC_RETURN*4],ENTER_KEY
    mov xKeyActions[KC_ESCAPE*4],ESCAPE_ACTION
    mov xKeyActions[KC_SPACE*4],WHISTLE_KEY
    mov xKeyActions[KC_TAB*4],MAP_KEY
    mov xKeyActions[KC_CONTROL_L*4],QUIET_KEY
    mov xKeyActions[KC_R*4],RESTART_KEY
    mov xKeyActions[KC_F11*4],SCREEN_ACTION
    mov xKeyActions[KC_LEFT*4],LEFT_ACTION
    mov xKeyActions[KC_UP*4],FORWARD_ACTION
    mov xKeyActions[KC_RIGHT*4],RIGHT_ACTION
    mov xKeyActions[KC_DOWN*4],BACK_ACTION
    xor eax,eax
    ret
X11GetKeyboardMapping endp

; Translate a keysym into an action bit, zero for any other key. Nothing calls
; this now, the fixed key codes above do the work.
X11KeysymToAction proc uses ebx,keysym:dword
    mov eax,keysym
    .if eax >= 'A' && eax <= 'Z'
        add eax,'a'-'A'
    .endif
    cmp eax,'w'
    je walkForward
    cmp eax,'s'
    je walkBack
    cmp eax,'a'
    je walkLeft
    cmp eax,'d'
    je walkRight
    cmp eax,'e'
    je useThing
    cmp eax,'f'
    je switchTorch
    cmp eax,'q'
    je hideAway
    cmp eax,'r'
    je startAgain
    cmp eax,' '
    je blowWhistle
    cmp eax,XK_SHIFT_L
    je runFaster
    cmp eax,XK_SHIFT_R
    je runFaster
    cmp eax,XK_CONTROL_L
    je walkQuietly
    cmp eax,XK_CONTROL_R
    je walkQuietly
    cmp eax,XK_RETURN
    je confirmChoice
    cmp eax,XK_KP_ENTER
    je confirmChoice
    cmp eax,XK_TAB
    je showMap
    cmp eax,XK_LEFT
    je arrowLeft
    cmp eax,XK_UP
    je arrowUp
    cmp eax,XK_RIGHT
    je arrowRight
    cmp eax,XK_DOWN
    je arrowDown
    cmp eax,XK_ESCAPE
    je leaveGame
    cmp eax,XK_F11
    je switchScreen
    xor eax,eax
    ret
walkForward:
    mov eax,FORWARD_ACTION
    ret
walkBack:
    mov eax,BACK_ACTION
    ret
walkLeft:
    mov eax,LEFT_ACTION
    ret
walkRight:
    mov eax,RIGHT_ACTION
    ret
useThing:
    mov eax,USE_KEY
    ret
switchTorch:
    mov eax,TORCH_KEY
    ret
hideAway:
    mov eax,HIDE_KEY
    ret
startAgain:
    mov eax,RESTART_KEY
    ret
blowWhistle:
    mov eax,WHISTLE_KEY
    ret
runFaster:
    mov eax,RUN_KEY
    ret
walkQuietly:
    mov eax,QUIET_KEY
    ret
confirmChoice:
    mov eax,ENTER_KEY
    ret
showMap:
    mov eax,MAP_KEY
    ret
arrowLeft:
    mov eax,LEFT_ACTION
    ret
arrowUp:
    mov eax,FORWARD_ACTION
    ret
arrowRight:
    mov eax,RIGHT_ACTION
    ret
arrowDown:
    mov eax,BACK_ACTION
    ret
leaveGame:
    mov eax,ESCAPE_ACTION
    ret
switchScreen:
    mov eax,SCREEN_ACTION
    ret
X11KeysymToAction endp

; Apply a key or button change to the shared input state.
X11ApplyAction proc uses ebx,action:dword,down:dword
    mov ebx,action
    mov eax,down
    .if ebx == ESCAPE_ACTION
        test eax,eax
        jz done
        mov running,0
        jmp done
    .elseif ebx == SCREEN_ACTION
        test eax,eax
        jz done
        mov pendingF11,1
        jmp done
    .elseif !ebx
        jmp done
    .else
        .if eax
            or keyState,ebx
            or taps,ebx
        .else
            not ebx
            and keyState,ebx
        .endif
    .endif
done:
    ret
X11ApplyAction endp

; Return the monotonic clock in milliseconds.
X11NowMillis proc uses ebx ecx edx
    local now[2]:dword                      ; seconds, nanoseconds
    mov eax,SYS_CLOCK_GETTIME
    mov ebx,CLOCK_MONOTONIC
    lea ecx,now
    int 80h
    mov eax,now
    imul eax,eax,1000
    mov ecx,now[4]
    push eax
    mov eax,ecx
    xor edx,edx
    mov ecx,1000000
    div ecx
    pop edx
    add eax,edx
    ret
X11NowMillis endp

; Remember the time of this input event.
X11TouchInput proc uses eax
    call X11NowMillis
    mov inputTime,eax
    ret
X11TouchInput endp

; Ask for the window origin on the root window. Coordinates off the screen,
; also negative ones, are not taken over.
X11QueryOrigin proc uses ebx esi edi
    mov edi,offset xRequest
    xor eax,eax
    mov ecx,8
    rep stosd
    mov xRequest,X_TRANSLATE_COORDS         ; point 0,0 of the window
    mov word ptr xRequest[2],4
    mov eax,xWindow
    mov dword ptr xRequest[4],eax
    mov eax,xRoot
    mov dword ptr xRequest[8],eax
    invoke X11SendRequest,offset xRequest,16
    call X11ReadReply
    test eax,eax
    jnz done
    movzx eax,word ptr xPacket[12]
    cmp eax,xScreenW
    jae done
    mov xOriginX,eax
    movzx eax,word ptr xPacket[14]
    cmp eax,xScreenH
    jae done
    mov xOriginY,eax
done:
    ret
X11QueryOrigin endp

; Centre the pointer with XTEST, otherwise with WarpPointer. Off under WSL.
X11WarpPointer proc uses ebx esi edi
    cmp underWsl,0
    jne done
    mov eax,xTestOpcode
    test eax,eax
    jz coreWarp
    mov edi,offset xRequest
    xor eax,eax
    mov ecx,12
    rep stosd
    mov al,byte ptr xTestOpcode
    mov xRequest,al
    mov xRequest[1],XTEST_FAKE_INPUT
    mov word ptr xRequest[2],9
    mov xRequest[4],XE_MOTION
    mov xRequest[5],0                       ; absolute position on the current root
    mov eax,xOriginX
    add eax,xCenterX
    cmp eax,xScreenW
    jae done
    mov word ptr xRequest[24],ax
    mov eax,xOriginY
    add eax,xCenterY
    cmp eax,xScreenH
    jae done
    mov word ptr xRequest[26],ax
    invoke X11SendRequest,offset xRequest,36
done:
    ret
coreWarp:
    mov edi,offset xRequest
    xor eax,eax
    mov ecx,8
    rep stosd
    mov xRequest,X_WARP_POINTER
    mov xRequest[1],1                       ; unused byte of this request
    mov word ptr xRequest[2],6
    mov dword ptr xRequest[4],0             ; from anywhere
    mov eax,xWindow
    mov dword ptr xRequest[8],eax
    mov eax,xCenterX
    mov word ptr xRequest[20],ax
    mov eax,xCenterY
    mov word ptr xRequest[22],ax
    invoke X11SendRequest,offset xRequest,24
    ret
X11WarpPointer endp

; Ask for a pointer warp at the next safe point.
X11RequestWarp proc
    mov xWarpWanted,1
    ret
X11RequestWarp endp

; Carry out requested pointer warps. Events read while waiting for the origin
; can ask for another one.
X11FlushWarp proc uses ebx esi edi
    .while xWarpWanted && xWindow
        mov xWarpWanted,0
        call X11QueryOrigin
        call X11WarpPointer
    .endw
    ret
X11FlushWarp endp

; Let pointer motion turn the view. The server keeps the pointer free.
X11GrabPointer proc
    mov xGrabbed,1
    ret
X11GrabPointer endp

; Stop turning the view.
X11UngrabPointer proc
    mov xGrabbed,0
    ret
X11UngrabPointer endp

; Move and resize the window. Changes EDI.
X11ConfigureWindow proc uses ebx,left:dword,top:dword,wide:dword,tall:dword
    mov edi,offset xRequest
    xor eax,eax
    mov ecx,12
    rep stosd
    mov xRequest,X_CONFIGURE_WINDOW
    mov word ptr xRequest[2],8
    mov eax,xWindow
    mov dword ptr xRequest[4],eax
    mov dword ptr xRequest[8],CONFIGURE_ALL
    mov eax,left
    mov dword ptr xRequest[12],eax
    mov eax,top
    mov dword ptr xRequest[16],eax
    mov eax,wide
    mov dword ptr xRequest[20],eax
    mov eax,tall
    mov dword ptr xRequest[24],eax
    mov dword ptr xRequest[28],0            ; border width
    invoke X11SendRequest,offset xRequest,32
    ret
X11ConfigureWindow endp

; Clear a part of the window. Zero sizes reach to the border. Changes EDI.
X11ClearArea proc uses ebx,left:dword,top:dword,wide:dword,tall:dword
    mov edi,offset xRequest
    xor eax,eax
    mov ecx,8
    rep stosd
    mov xRequest,X_CLEAR_AREA
    mov xRequest[1],0                       ; no Expose events
    mov word ptr xRequest[2],4
    mov eax,xWindow
    mov dword ptr xRequest[4],eax
    mov ax,word ptr left
    mov word ptr xRequest[8],ax
    mov ax,word ptr top
    mov word ptr xRequest[10],ax
    mov ax,word ptr wide
    mov word ptr xRequest[12],ax
    mov ax,word ptr tall
    mov word ptr xRequest[14],ax
    invoke X11SendRequest,offset xRequest,16
    ret
X11ClearArea endp

; Send the picture in strips that fit into one request.
X11PutImage proc uses ebx esi edi,pixels:dword,wide:dword,tall:dword,left:dword,top:dword
    local stride:dword,maxRows:dword,row:dword,rows:dword,spare:dword
    mov eax,wide
    shl eax,2
    mov stride,eax
    mov eax,STRIPBYTES
    xor edx,edx
    div stride
    .if eax < 1
        mov eax,1
    .endif
    .if eax > tall
        mov eax,tall
    .endif
    mov maxRows,eax
    mov row,0
    .repeat
        mov eax,row
        .break .if eax >= tall
        mov ecx,tall
        sub ecx,eax
        .if ecx > maxRows
            mov ecx,maxRows
        .endif
        mov rows,ecx
        mov edi,offset xRequest
        xor eax,eax
        mov ecx,8
        rep stosd
        mov xRequest,X_PUT_IMAGE
        mov xRequest[1],Z_PIXMAP
        mov eax,rows                        ; request length in dwords
        imul eax,stride
        add eax,24
        shr eax,2
        mov word ptr xRequest[2],ax
        mov eax,xWindow
        mov dword ptr xRequest[4],eax
        mov eax,xContext
        mov dword ptr xRequest[8],eax
        mov ax,word ptr wide
        mov word ptr xRequest[12],ax
        mov ax,word ptr rows
        mov word ptr xRequest[14],ax
        mov ax,word ptr left
        mov word ptr xRequest[16],ax
        mov ax,word ptr top
        add ax,word ptr row
        mov word ptr xRequest[18],ax
        mov xRequest[20],0                  ; left pad
        mov al,byte ptr xDepth
        mov xRequest[21],al
        invoke X11SendRequest,offset xRequest,24
        mov eax,row
        imul eax,stride
        add eax,pixels
        mov ecx,rows
        imul ecx,stride
        invoke WriteAll,xSocket,eax,ecx
        mov eax,rows
        add row,eax
    .until 0
    ret
X11PutImage endp

; Handle all waiting packets, then a requested F11 switch.
X11PumpEvents proc uses ebx esi edi
nextPacket:
    mov eax,xSocket
    mov xPoll,eax
    mov word ptr xPoll[4],POLLIN
    mov word ptr xPoll[6],0
    mov eax,SYS_POLL
    mov ebx,offset xPoll
    mov ecx,1
    xor edx,edx                             ; do not wait
    int 80h
    cmp eax,-EINTR
    je nextPacket
    test eax,eax
    jle drained
    movzx eax,word ptr xPoll[6]
    test eax,POLLIN
    jz drained
    call X11ReadPacket
    test eax,eax
    jnz drained
    mov al,xPacket
    test al,al                              ; skip errors and stray replies
    jz nextPacket
    cmp al,1
    je nextPacket
    call X11HandleEvent
    jmp nextPacket
drained:
    .if pendingF11
        mov pendingF11,0
        call ToggleScreen
    .endif
    ret
X11PumpEvents endp

; Handle one X event.
X11HandleEvent proc uses ebx esi edi
    mov al,xPacket
    cmp al,XE_KEY_PRESS
    je keyPress
    cmp al,XE_KEY_RELEASE
    je keyRelease
    cmp al,XE_BUTTON_PRESS
    je buttonPress
    cmp al,XE_BUTTON_RELEASE
    je buttonRelease
    cmp al,XE_MOTION
    je motion
    cmp al,XE_FOCUS_IN
    je focusIn
    cmp al,XE_FOCUS_OUT
    je focusOut
    cmp al,XE_EXPOSE
    je exposed
    cmp al,XE_DESTROY
    je destroyed
    cmp al,XE_CONFIGURE
    je configured
    ret
keyPress:
    call X11TouchInput
    movzx eax,xPacket[1]
    mov eax,xKeyActions[eax*4]
    invoke X11ApplyAction,eax,1
    ret
keyRelease:
    call X11TouchInput
    movzx eax,xPacket[1]
    mov eax,xKeyActions[eax*4]
    invoke X11ApplyAction,eax,0
    ret
buttonPress:                                ; the left button works like E
    call X11TouchInput
    cmp xPacket[1],1
    jne done
    invoke X11ApplyAction,USE_KEY,1
    ret
buttonRelease:
    call X11TouchInput
    cmp xPacket[1],1
    jne done
    invoke X11ApplyAction,USE_KEY,0
    ret
motion:                                     ; look by the distance from the centre
    call X11TouchInput
    cmp mode,0
    jne done
    cmp active,0
    je done
    cmp xGrabbed,0
    je done
    movzx eax,word ptr xPacket[24]
    movzx edx,word ptr xPacket[26]
    mov ecx,eax
    sub ecx,xCenterX
    mov ebx,edx
    sub ebx,xCenterY
    mov eax,ecx
    or eax,ebx
    jz done
    add lookDX,ecx
    sub lookDY,ebx
    call X11RequestWarp
    ret
focusIn:
    mov active,1
    mov xFocusChanged,1
    ret
focusOut:
    mov active,0
    mov keyState,0
    mov taps,0
    mov lookDX,0
    mov lookDY,0
    mov xFocusChanged,0
    cmp mode,0
    jne done
    call X11UngrabPointer
    ret
exposed:                                    ; the next frame repaints the picture
    ret
destroyed:
    mov running,0
    ret
configured:
    movzx eax,word ptr xPacket[20]
    test eax,eax
    jz done
    mov clientW,eax
    movzx eax,word ptr xPacket[22]
    test eax,eax
    jz done
    mov clientH,eax
    call FitScreen
    cmp mode,0
    jne done
    cmp xGrabbed,0
    je done
    call X11RequestWarp
done:
    ret
X11HandleEvent endp

; Release the pointer and close the connection. Changes EBX.
X11Close proc
    .if xSocket >= 0                        ; unsigned, so this also runs for -1
        .if xGrabbed
            call X11UngrabPointer
        .endif
        mov ebx,xSocket
        mov eax,SYS_CLOSE
        int 80h
        mov xSocket,-1
    .endif
    mov xWindow,0
    mov xContext,0
    mov xGrabbed,0
    ret
X11Close endp

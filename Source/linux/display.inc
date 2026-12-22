; Window state, scaling and presentation on top of the X11 client.
include linux\x11.inc
MAXPIXELS equ 3840*2160

.data
lastInput dd 8,0
frameLogKey db "FH_FRAME_LOG",0
frameLog dd -1
.data?
hWnd dd ?
hDC dd ?
fullscreen dd ?
active dd ?
keyState dd ?
taps dd ?
pendingF11 dd ?
clientW dd ?
clientH dd ?
targetX dd ?
targetY dd ?
targetW dd ?
targetH dd ?
firstInput dd ?
frameLogReady dd ?
frameRecord dd 4 dup(?)
scaledFrame dd MAXPIXELS dup(?)
.code

; Hold the pointer while the window is active.
MouseBounds proc
    db 83h,3dh,40h,7bh,1ah,08h,00h,75h,1ch,83h,3dh,0eeh,3fh,1ah,08h,0ffh
    db 74h,13h,83h,3dh,44h,37h,0fh,16h,00h,74h,0ah,0e8h,21h,0fbh,0ffh,0ffh
    db 0e8h,0e2h,0fah,0ffh,0ffh,0c3h
MouseBounds endp

; Fit a 16:9 picture into the window and find its centre.
FitScreen proc uses ebx
    db 53h,0a1h,54h,37h,0fh,16h,8bh,15h,58h,37h,0fh,16h,85h,0c0h,0fh,84h
    db 8ah,00h,00h,00h,85h,0d2h,0fh,84h,82h,00h,00h,00h,0a3h,64h,37h,0fh
    db 16h,89h,15h,68h,37h,0fh,16h,8bh,0d8h,6bh,0dbh,09h,8bh,0cah,6bh,0c9h
    db 10h,3bh,0d9h,76h,15h,8bh,0c2h,6bh,0c0h,10h,33h,0d2h,0b9h,09h,00h,00h
    db 00h,0f7h,0f1h,0a3h,64h,37h,0fh,16h,0ebh,16h,0a1h,54h,37h,0fh,16h,6bh
    db 0c0h,09h,33h,0d2h,0b9h,10h,00h,00h,00h,0f7h,0f1h,0a3h,68h,37h,0fh,16h
    db 0a1h,54h,37h,0fh,16h,2bh,05h,64h,37h,0fh,16h,0d1h,0e8h,0a3h,5ch,37h
    db 0fh,16h,0a1h,58h,37h,0fh,16h,2bh,05h,68h,37h,0fh,16h,0d1h,0e8h,0a3h
    db 60h,37h,0fh,16h,0a1h,54h,37h,0fh,16h,0d1h,0e8h,0a3h,1ch,0aeh,0ch,16h
    db 0a1h,58h,37h,0fh,16h,0d1h,0e8h,0a3h,20h,0aeh,0ch,16h,5bh,0c3h,0c7h,05h
    db 5ch,37h,0fh,16h,00h,00h,00h,00h,0c7h,05h,60h,37h,0fh,16h,00h,00h
    db 00h,00h,0c7h,05h,64h,37h,0fh,16h,00h,00h,00h,00h,0c7h,05h,68h,37h
    db 0fh,16h,00h,00h,00h,00h,5bh,0c3h
FitScreen endp

; Switch between the window and the full monitor.
ToggleScreen proc
    db 83h,3dh,0eeh,3fh,1ah,08h,0ffh,75h,01h,0c3h,83h,3dh,40h,37h,0fh,16h
    db 00h,0fh,85h,84h,00h,00h,00h,0a1h,54h,37h,0fh,16h,0a3h,14h,37h,0fh
    db 16h,0a1h,58h,37h,0fh,16h,0a3h,18h,37h,0fh,16h,0ffh,35h,28h,37h,0fh
    db 16h,0ffh,35h,24h,37h,0fh,16h,0ffh,35h,20h,37h,0fh,16h,0ffh,35h,1ch
    db 37h,0fh,16h,0e8h,21h,0fah,0ffh,0ffh,0c7h,05h,40h,37h,0fh,16h,01h,00h
    db 00h,00h,0a1h,24h,37h,0fh,16h,0a3h,54h,37h,0fh,16h,0a1h,28h,37h,0fh
    db 16h,0a3h,58h,37h,0fh,16h,0e8h,0cdh,0feh,0ffh,0ffh,6ah,00h,6ah,00h,6ah
    db 00h,6ah,00h,0e8h,62h,0fah,0ffh,0ffh,0e8h,36h,0eah,0ffh,0ffh,0e8h,35h,0f8h
    db 0ffh,0ffh,83h,3dh,40h,7bh,1ah,08h,00h,75h,7eh,83h,3dh,2ch,0aeh,0ch
    db 16h,00h,74h,75h,0e8h,80h,0f9h,0ffh,0ffh,0ebh,6eh,0ffh,35h,18h,37h,0fh
    db 16h,0ffh,35h,14h,37h,0fh,16h,0ffh,35h,10h,37h,0fh,16h,0ffh,35h,0ch
    db 37h,0fh,16h,0e8h,0b1h,0f9h,0ffh,0ffh,0c7h,05h,40h,37h,0fh,16h,00h,00h
    db 00h,00h,0a1h,14h,37h,0fh,16h,0a3h,54h,37h,0fh,16h,0a1h,18h,37h,0fh
    db 16h,0a3h,58h,37h,0fh,16h,0e8h,5dh,0feh,0ffh,0ffh,6ah,00h,6ah,00h,6ah
    db 00h,6ah,00h,0e8h,0f2h,0f9h,0ffh,0ffh,0e8h,0c6h,0e9h,0ffh,0ffh,0e8h,0c5h,0f7h
    db 0ffh,0ffh,83h,3dh,40h,7bh,1ah,08h,00h,75h,0eh,83h,3dh,2ch,0aeh,0ch
    db 16h,00h,74h,05h,0e8h,10h,0f9h,0ffh,0ffh,0c3h
ToggleScreen endp

; Scale the frame with nearest neighbour sampling.
option prologue:none
X11ScaleFrame proc uses ebx esi edi,wide:dword,tall:dword
    db 55h,8bh,0ech,83h,0c4h,0dch,53h,56h,57h,8bh,45h,08h,0fh,0afh,45h,0ch
    db 3dh,00h,90h,7eh,00h,0fh,87h,81h,5eh,0feh,0ffh,0b8h,0c0h,03h,00h,00h
    db 0c1h,0e0h,10h,33h,0d2h,0f7h,75h,08h,89h,45h,0fch,0b8h,1ch,02h,00h,00h
    db 0c1h,0e0h,10h,33h,0d2h,0f7h,75h,0ch,89h,45h,0f8h,0c7h,45h,0f4h,00h,00h
    db 00h,00h,0c7h,45h,0f0h,00h,00h,00h,00h,8bh,45h,0f0h,3bh,45h,0ch,0fh
    db 83h,85h,00h,00h,00h,8bh,55h,0f4h,0c1h,0eah,10h,81h,0fah,1ch,02h,00h
    db 00h,72h,05h,0bah,1bh,02h,00h,00h,8bh,0c2h,69h,0c0h,00h,0fh,00h,00h
    db 05h,10h,0adh,11h,0ch,89h,45h,0e0h,8bh,45h,0f0h,0fh,0afh,45h,08h,0c1h
    db 0e0h,02h,05h,84h,37h,0fh,16h,89h,45h,0dch,0c7h,45h,0e8h,00h,00h,00h
    db 00h,0c7h,45h,0e4h,00h,00h,00h,00h,8bh,75h,0e0h,8bh,7dh,0dch,8bh,5dh
    db 0fch,8bh,45h,0e4h,3bh,45h,08h,73h,23h,8bh,55h,0e8h,0c1h,0eah,10h,81h
    db 0fah,0c0h,03h,00h,00h,72h,05h,0bah,0bfh,03h,00h,00h,8bh,0ch,96h,89h
    db 0fh,83h,0c7h,04h,01h,5dh,0e8h,0ffh,45h,0e4h,0ebh,0d5h,8bh,45h,0f8h,01h
    db 45h,0f4h,0ffh,45h,0f0h,0e9h,6fh,0ffh,0ffh,0ffh,5fh,5eh,5bh,0c9h,0c2h,08h
    db 00h
X11ScaleFrame endp
option prologue:prologuedef

; Append one record per presented frame to the file named by FH_FRAME_LOG.
LinuxLogFrame proc uses ebx esi edi
    db 53h,56h,57h,83h,3dh,70h,37h,0fh,16h,00h,75h,23h,0c7h,05h,70h,37h
    db 0fh,16h,01h,00h,00h,00h,68h,0fah,3fh,1ah,08h,0e8h,3fh,0e7h,0ffh,0ffh
    db 85h,0c0h,74h,58h,50h,0e8h,8dh,5eh,0feh,0ffh,0a3h,07h,40h,1ah,08h,83h
    db 3dh,07h,40h,1ah,08h,0ffh,74h,44h,0a1h,0f4h,0ach,51h,0bh,0a3h,74h,37h
    db 0fh,16h,68h,78h,37h,0fh,16h,0e8h,0ach,5dh,0feh,0ffh,0a1h,0fch,0f6h,0bfh
    db 0ch,0a3h,80h,37h,0fh,16h,0a1h,0e0h,0ach,51h,0bh,0a3h,84h,37h,0fh,16h
    db 0a1h,0e4h,0ach,51h,0bh,0a3h,88h,37h,0fh,16h,6ah,18h,68h,74h,37h,0fh
    db 16h,0ffh,35h,07h,40h,1ah,08h,0e8h,60h,5eh,0feh,0ffh,5fh,5eh,5bh,0c3h
LinuxLogFrame endp

; Show the frame and wait for the X server.
Present proc uses ebx esi edi
    db 53h,56h,57h,83h,3dh,0eeh,3fh,1ah,08h,0ffh,74h,12h,83h,3dh,64h,37h
    db 0fh,16h,00h,74h,09h,83h,3dh,68h,37h,0fh,16h,00h,75h,04h,5fh,5eh
    db 5bh,0c3h,81h,3dh,64h,37h,0fh,16h,0c0h,03h,00h,00h,75h,2eh,81h,3dh
    db 68h,37h,0fh,16h,1ch,02h,00h,00h,75h,22h,0ffh,35h,60h,37h,0fh,16h
    db 0ffh,35h,5ch,37h,0fh,16h,68h,1ch,02h,00h,00h,68h,0c0h,03h,00h,00h
    db 68h,10h,0adh,11h,0ch,0e8h,81h,0f8h,0ffh,0ffh,0ebh,33h,0ffh,35h,68h,37h
    db 0fh,16h,0ffh,35h,64h,37h,0fh,16h,0e8h,32h,0feh,0ffh,0ffh,0ffh,35h,60h
    db 37h,0fh,16h,0ffh,35h,5ch,37h,0fh,16h,0ffh,35h,68h,37h,0fh,16h,0ffh
    db 35h,64h,37h,0fh,16h,68h,84h,37h,0fh,16h,0e8h,4ch,0f8h,0ffh,0ffh,0e8h
    db 0b4h,0e7h,0ffh,0ffh,0e8h,0e7h,0feh,0ffh,0ffh,5fh,5eh,5bh,0c3h
Present endp

; Same key table as in the Windows build.
option prologue:none
KeyEvent proc vk:dword,down:dword
    db 55h,8bh,0ech,8bh,45h,08h,0bah,01h,00h,00h,00h,83h,0f8h,57h,74h,05h
    db 83h,0f8h,26h,75h,05h,0e9h,0ebh,00h,00h,00h,83h,0f8h,53h,74h,05h,83h
    db 0f8h,28h,75h,0ah,0bah,02h,00h,00h,00h,0e9h,0d7h,00h,00h,00h,83h,0f8h
    db 41h,74h,05h,83h,0f8h,25h,75h,0ah,0bah,04h,00h,00h,00h,0e9h,0c3h,00h
    db 00h,00h,83h,0f8h,44h,74h,05h,83h,0f8h,27h,75h,0ah,0bah,08h,00h,00h
    db 00h,0e9h,0afh,00h,00h,00h,83h,0f8h,45h,75h,0ah,0bah,10h,00h,00h,00h
    db 0e9h,0a0h,00h,00h,00h,83h,0f8h,46h,75h,0ah,0bah,00h,08h,00h,00h,0e9h
    db 91h,00h,00h,00h,83h,0f8h,51h,75h,0ah,0bah,00h,10h,00h,00h,0e9h,82h
    db 00h,00h,00h,83h,0f8h,10h,75h,07h,0bah,20h,00h,00h,00h,0ebh,76h,83h
    db 0f8h,0dh,75h,07h,0bah,40h,00h,00h,00h,0ebh,6ah,83h,0f8h,20h,75h,07h
    db 0bah,00h,04h,00h,00h,0ebh,5eh,83h,0f8h,09h,75h,07h,0bah,00h,01h,00h
    db 00h,0ebh,52h,83h,0f8h,11h,75h,07h,0bah,00h,02h,00h,00h,0ebh,46h,83h
    db 0f8h,52h,75h,07h,0bah,80h,00h,00h,00h,0ebh,3ah,83h,0f8h,1bh,75h,16h
    db 83h,7dh,0ch,00h,74h,10h,0c7h,05h,64h,0f7h,0bfh,0ch,00h,00h,00h,00h
    db 0c9h,0c2h,08h,00h,0ebh,1fh,83h,0f8h,7ah,75h,16h,83h,7dh,0ch,00h,74h
    db 10h,0c7h,05h,50h,37h,0fh,16h,01h,00h,00h,00h,0c9h,0c2h,08h,00h,0ebh
    db 04h,0c9h,0c2h,08h,00h,83h,7dh,0ch,00h,74h,0eh,09h,15h,48h,37h,0fh
    db 16h,09h,15h,4ch,37h,0fh,16h,0ebh,08h,0f7h,0d2h,21h,15h,48h,37h,0fh
    db 16h,0c9h,0c2h,08h,00h
KeyEvent endp
option prologue:prologuedef

; Handle window and input events.
PumpMessages proc
    db 83h,3dh,0eeh,3fh,1ah,08h,0ffh,74h,34h,0e8h,1bh,0f8h,0ffh,0ffh,83h,3dh
    db 30h,0aeh,0ch,16h,00h,74h,21h,83h,3dh,40h,7bh,1ah,08h,00h,75h,18h
    db 83h,3dh,44h,37h,0fh,16h,00h,74h,0fh,0c7h,05h,30h,0aeh,0ch,16h,00h
    db 00h,00h,00h,0e8h,0adh,0fah,0ffh,0ffh,0e8h,0bah,0f5h,0ffh,0ffh,0c3h
PumpMessages endp

; Reset the window state and open the window. Hidden probes only get a virtual size.
OpenDisplay proc uses ebx esi edi
    db 53h,56h,57h,0c7h,05h,64h,0f7h,0bfh,0ch,01h,00h,00h,00h,0c7h,05h,38h
    db 37h,0fh,16h,00h,00h,00h,00h,0c7h,05h,3ch,37h,0fh,16h,00h,00h,00h
    db 00h,0c7h,05h,40h,37h,0fh,16h,00h,00h,00h,00h,0c7h,05h,44h,37h,0fh
    db 16h,00h,00h,00h,00h,0c7h,05h,48h,37h,0fh,16h,00h,00h,00h,00h,0c7h
    db 05h,4ch,37h,0fh,16h,00h,00h,00h,00h,0c7h,05h,50h,37h,0fh,16h,00h
    db 00h,00h,00h,0c7h,05h,54h,37h,0fh,16h,00h,00h,00h,00h,0c7h,05h,58h
    db 37h,0fh,16h,00h,00h,00h,00h,0c7h,05h,5ch,37h,0fh,16h,00h,00h,00h
    db 00h,0c7h,05h,60h,37h,0fh,16h,00h,00h,00h,00h,0c7h,05h,64h,37h,0fh
    db 16h,00h,00h,00h,00h,0c7h,05h,68h,37h,0fh,16h,00h,00h,00h,00h,0c7h
    db 05h,6ch,37h,0fh,16h,00h,00h,00h,00h,0c7h,05h,0f2h,3fh,1ah,08h,08h
    db 00h,00h,00h,0c7h,05h,0f6h,3fh,1ah,08h,00h,00h,00h,00h,0c7h,05h,2ch
    db 0aeh,0ch,16h,00h,00h,00h,00h,0c7h,05h,0eeh,3fh,1ah,08h,0ffh,0ffh,0ffh
    db 0ffh,0c7h,05h,04h,0aeh,0ch,16h,00h,00h,00h,00h,0c7h,05h,08h,0aeh,0ch
    db 16h,00h,00h,00h,00h,0c7h,05h,1ch,0aeh,0ch,16h,00h,00h,00h,00h,0c7h
    db 05h,20h,0aeh,0ch,16h,00h,00h,00h,00h,83h,3dh,40h,7bh,1ah,08h,00h
    db 74h,48h,83h,3dh,40h,7bh,1ah,08h,73h,74h,3fh,83h,3dh,40h,7bh,1ah
    db 08h,70h,74h,36h,0c7h,05h,44h,37h,0fh,16h,01h,00h,00h,00h,0c7h,05h
    db 54h,37h,0fh,16h,0c0h,03h,00h,00h,0c7h,05h,58h,37h,0fh,16h,1ch,02h
    db 00h,00h,0c7h,05h,64h,37h,0fh,16h,0c0h,03h,00h,00h,0c7h,05h,68h,37h
    db 0fh,16h,1ch,02h,00h,00h,5fh,5eh,5bh,0c3h,0e8h,70h,0efh,0ffh,0ffh,85h
    db 0c0h,0fh,85h,0f4h,59h,0feh,0ffh,0a1h,14h,37h,0fh,16h,0a3h,54h,37h,0fh
    db 16h,0a1h,18h,37h,0fh,16h,0a3h,58h,37h,0fh,16h,0a1h,04h,0aeh,0ch,16h
    db 0a3h,38h,37h,0fh,16h,0c7h,05h,3ch,37h,0fh,16h,01h,00h,00h,00h,0e8h
    db 59h,0f9h,0ffh,0ffh,0c7h,05h,44h,37h,0fh,16h,01h,00h,00h,00h,0e8h,84h
    db 0f2h,0ffh,0ffh,0a3h,54h,8dh,9ah,08h,0a3h,0f6h,3fh,1ah,08h,0a3h,6ch,37h
    db 0fh,16h,83h,3dh,40h,7bh,1ah,08h,00h,74h,07h,0e8h,0f5h,0f9h,0ffh,0ffh
    db 0ebh,05h,0e8h,00h,0f9h,0ffh,0ffh,5fh,5eh,5bh,0c3h
OpenDisplay endp

; Close the window and the frame log.
CloseDisplay proc
    db 83h,3dh,0eeh,3fh,1ah,08h,0ffh,74h,05h,0e8h,0a1h,0f8h,0ffh,0ffh,83h,3dh
    db 07h,40h,1ah,08h,0ffh,74h,15h,0ffh,35h,07h,40h,1ah,08h,0e8h,0cah,5ah
    db 0feh,0ffh,0c7h,05h,07h,40h,1ah,08h,0ffh,0ffh,0ffh,0ffh,0c7h,05h,44h,37h
    db 0fh,16h,00h,00h,00h,00h,0c7h,05h,54h,37h,0fh,16h,00h,00h,00h,00h
    db 0c7h,05h,58h,37h,0fh,16h,00h,00h,00h,00h,0c7h,05h,38h,37h,0fh,16h
    db 00h,00h,00h,00h,0c7h,05h,3ch,37h,0fh,16h,00h,00h,00h,00h,0c7h,05h
    db 5ch,37h,0fh,16h,00h,00h,00h,00h,0c7h,05h,60h,37h,0fh,16h,00h,00h
    db 00h,00h,0c7h,05h,64h,37h,0fh,16h,00h,00h,00h,00h,0c7h,05h,68h,37h
    db 0fh,16h,00h,00h,00h,00h,0c3h
CloseDisplay endp

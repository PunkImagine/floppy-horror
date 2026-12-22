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
    db 53h,56h,57h,0c7h,05h,80h,7eh,0ah,18h,01h,00h,00h,00h,0c7h,05h,84h
    db 7eh,0ah,18h,20h,00h,00h,00h,0c7h,05h,88h,7eh,0ah,18h,00h,00h,00h
    db 00h,0c7h,05h,8ch,7eh,0ah,18h,00h,00h,00h,00h,0c7h,05h,90h,7eh,0ah
    db 18h,00h,00h,00h,00h,0c7h,05h,94h,7eh,0ah,18h,00h,00h,00h,00h,0bfh
    db 98h,0eh,0ch,18h,33h,0dbh,8bh,0c3h,69h,0c0h,80h,0ch,00h,00h,05h,98h
    db 7eh,0ah,18h,89h,07h,0c7h,47h,04h,80h,0ch,00h,00h,0c7h,47h,10h,00h
    db 00h,00h,00h,83h,0c7h,20h,43h,83h,0fbh,20h,72h,0dah,83h,3dh,40h,7bh
    db 1ah,08h,00h,75h,37h,6ah,00h,6ah,00h,6ah,00h,68h,18h,30h,06h,08h
    db 6ah,00h,6ah,00h,0e8h,89h,50h,0feh,0ffh,0c7h,05h,94h,7eh,0ah,18h,01h
    db 00h,00h,00h,68h,0f1h,40h,1ah,08h,0e8h,01h,0d8h,0ffh,0ffh,85h,0c0h,74h
    db 0bh,50h,0e8h,4fh,4fh,0feh,0ffh,0a3h,0feh,40h,1ah,08h,5fh,5eh,5bh,0c3h
OpenSound endp

; Queue one mixed buffer and copy it to the reference recording.
QueueSound proc uses ebx esi edi
    db 53h,56h,57h,83h,3dh,0feh,40h,1ah,08h,0ffh,74h,15h,68h,80h,0ch,00h
    db 00h,68h,34h,0ddh,0fdh,0dh,0ffh,35h,0feh,40h,1ah,08h,0e8h,4ah,4fh,0feh
    db 0ffh,83h,3dh,84h,7eh,0ah,18h,20h,75h,50h,8bh,1dh,88h,7eh,0ah,18h
    db 0c1h,0e3h,05h,81h,0c3h,98h,0eh,0ch,18h,0f7h,43h,10h,10h,00h,00h,00h
    db 75h,32h,0beh,34h,0ddh,0fdh,0dh,8bh,3bh,0b9h,20h,03h,00h,00h,0f3h,0a5h
    db 0c7h,43h,10h,10h,00h,00h,00h,0ffh,05h,88h,7eh,0ah,18h,83h,3dh,88h
    db 7eh,0ah,18h,20h,72h,0ah,0c7h,05h,88h,7eh,0ah,18h,00h,00h,00h,00h
    db 5fh,5eh,5bh,0c3h,0ffh,05h,0f4h,0f6h,0bfh,0ch,5fh,5eh,5bh,0c3h
QueueSound endp

; Close the reference recording, stop the audio thread and report its counters.
CloseSound proc uses edi
    db 57h,83h,3dh,0feh,40h,1ah,08h,0ffh,74h,15h,0ffh,35h,0feh,40h,1ah,08h
    db 0e8h,13h,4fh,0feh,0ffh,0c7h,05h,0feh,40h,1ah,08h,0ffh,0ffh,0ffh,0ffh,0c7h
    db 05h,90h,7eh,0ah,18h,01h,00h,00h,00h,83h,3dh,94h,7eh,0ah,18h,00h
    db 74h,0eh,83h,3dh,40h,7bh,1ah,08h,00h,75h,05h,0e8h,34h,0feh,0ffh,0ffh
    db 0c7h,05h,84h,7eh,0ah,18h,00h,00h,00h,00h,0c7h,05h,80h,7eh,0ah,18h
    db 00h,00h,00h,00h,5fh,0c3h
CloseSound endp

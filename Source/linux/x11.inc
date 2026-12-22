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
X_PROTOCOL equ 11               ; connection setup
X_SETUP_SUCCESS equ 1
X_REPLY equ 1                   ; packet types below the events, 0 is an error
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
PROP_PREPEND equ 1              ; ChangeProperty mode
UNIX_ADDRESS_BYTES equ 110      ; size of sockaddr_un
AUTH_PATH_LIMIT equ 200         ; paths of this length or more are ignored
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
FindEnv proc uses ebx esi edi edx,key:dword
    mov esi,environment
    test esi,esi
    jz missing
nextEntry:
    mov edx,[esi]
    test edx,edx
    jz missing
    mov ebx,key
    mov edi,edx
    .repeat
        mov al,[ebx]
        test al,al
        jz keyMatches
        cmp al,[edi]
        jne otherEntry
        inc ebx
        inc edi
    .until 0
keyMatches:
    .if byte ptr [edi] == '='
        lea eax,[edi+1]
        ret
    .endif
otherEntry:
    add esi,4
    jmp nextEntry
missing:
    xor eax,eax
    ret
FindEnv endp

; Write the whole buffer. Zero means success, -1 an error.
WriteAll proc uses ebx esi edi,handle:dword,buffer:dword,amount:dword
    mov ebx,handle
    mov esi,buffer
    mov edi,amount
writeMore:
    test edi,edi
    jz finished
    mov eax,SYS_WRITE
    mov ecx,esi
    mov edx,edi
    int 80h
    cmp eax,-EINTR
    je writeMore
    test eax,eax
    jle failed
    add esi,eax
    sub edi,eax
    jmp writeMore
finished:
    xor eax,eax
    ret
failed:
    mov eax,-1
    ret
WriteAll endp

; Read exactly this many bytes. Zero means success, -1 an error.
ReadExact proc uses ebx esi edi,handle:dword,buffer:dword,amount:dword
    mov ebx,handle
    mov esi,buffer
    mov edi,amount
readMore:
    test edi,edi
    jz finished
    mov eax,SYS_READ
    mov ecx,esi
    mov edx,edi
    int 80h
    cmp eax,-EINTR
    je readMore
    test eax,eax
    jle failed
    add esi,eax
    sub edi,eax
    jmp readMore
finished:
    xor eax,eax
    ret
failed:
    mov eax,-1
    ret
ReadExact endp

; Return the next resource ID of this client.
X11AllocID proc
    mov eax,xNextId
    inc xNextId
    and eax,xIdMask
    or eax,xIdBase
    ret
X11AllocID endp

; Send one request to the X server.
X11SendRequest proc buffer:dword,amount:dword
    invoke WriteAll,xSocket,buffer,amount
    ret
X11SendRequest endp

; Wait for a reply. Dispatch events and skip errors that arrive before it.
; The first 32 bytes land in xPacket, the rest in xReplyData.
X11ReadReply proc
    local replyBytes:dword
nextPacket:
    lea eax,xPacket
    invoke ReadExact,xSocket,eax,sizeof xPacket
    test eax,eax
    jnz failed
    mov al,xPacket
    test al,al                  ; X_ERROR
    jz skipError
    cmp al,X_REPLY
    je replyFound
    call X11HandleEvent
    jmp nextPacket
replyFound:
    mov eax,dword ptr xPacket[4]
    shl eax,2                   ; the length counts dwords
    mov replyBytes,eax
    test eax,eax
    .if !zero?
        cmp eax,sizeof xReplyData
        ja failed
        lea ecx,xReplyData
        invoke ReadExact,xSocket,ecx,eax
        test eax,eax
        jnz failed
    .endif
    xor eax,eax
    ret
skipError:
    jmp nextPacket
failed:
    mov eax,-1
    ret
X11ReadReply endp

; Round trip with GetInputFocus, then serve a requested pointer warp.
X11Sync proc
    mov xRequest,X_GET_INPUT_FOCUS
    mov xRequest[1],0
    mov word ptr xRequest[2],1
    invoke X11SendRequest,offset xRequest,4
    call X11ReadReply
    call X11FlushWarp
    ret
X11Sync endp

; Read one 32-byte packet.
X11ReadPacket proc
    invoke ReadExact,xSocket,offset xPacket,sizeof xPacket
    ret
X11ReadPacket endp

; socketcall with its arguments at ESP. Drops them and tests the result in EAX.
xSocketCall macro number
    mov eax,SYS_SOCKETCALL
    mov ebx,number
    mov ecx,esp
    int 80h
    add esp,16
    test eax,eax
endm

; Connect to the display socket, by path first, then in the abstract namespace.
; Zero means success. A host in front of the colon in DISPLAY is ignored.
X11Connect proc uses ebx esi edi
    invoke FindEnv,offset xDisplayKey
    test eax,eax
    jz failed
    mov esi,eax
    .repeat
        mov al,[esi]
        test al,al
        jz failed
        .break .if al == ':'
        inc esi
    .until 0
    inc esi
    mov edi,offset xDisplayDigits
    xor ecx,ecx
    xor edx,edx
    .repeat
        mov al,[esi]
        .break .if al < '0' || al > '9' || ecx >= sizeof xDisplayDigits-2
        mov [edi+ecx],al
        inc ecx
        imul edx,edx,10
        sub eax,'0'
        add edx,eax             ; inexact, EAX keeps upper address bytes; only the text is used
        inc esi
    .until 0
    test ecx,ecx
    .if !zero?
        mov byte ptr [edi+ecx],0
    .else
        mov byte ptr [edi],'0'
        mov byte ptr [edi+1],0
        mov ecx,1
        xor edx,edx
    .endif
    mov xDisplayLength,ecx
    mov xDisplayNumber,edx

    mov esi,offset xSocketPath
    mov edi,offset xPath
    .repeat
        lodsb
        test al,al
        .break .if zero?
        stosb
    .until 0
    mov esi,offset xDisplayDigits
    .repeat
        lodsb
        test al,al
        .break .if zero?
        stosb
    .until 0
    mov byte ptr [edi],0

    mov edi,offset xAddress
    xor eax,eax
    mov ecx,sizeof xAddress/4
    rep stosd
    mov word ptr xAddress,AF_UNIX
    mov esi,offset xPath
    mov edi,offset xAddress[2]
    .repeat
        lodsb
        test al,al
        .break .if zero?
        stosb
    .until 0
    sub esp,16
    mov dword ptr [esp],AF_UNIX
    mov dword ptr [esp+4],SOCK_STREAM
    mov dword ptr [esp+8],0
    xSocketCall SOCKET_CREATE
    js failed
    mov xSocket,eax
    sub esp,16
    mov [esp],eax
    mov dword ptr [esp+4],offset xAddress
    mov dword ptr [esp+8],UNIX_ADDRESS_BYTES
    xSocketCall SOCKET_CONNECT
    .if sign?
        mov ebx,xSocket
        mov eax,SYS_CLOSE
        int 80h
        ; An abstract name starts with a zero byte and ends with the address size.
        mov edi,offset xAddress
        xor eax,eax
        mov ecx,sizeof xAddress/4
        rep stosd
        mov word ptr xAddress,AF_UNIX
        mov xAddress[2],0
        mov esi,offset xPath
        mov edi,offset xAddress[3]
        xor ecx,ecx
        .repeat
            lodsb
            stosb
            inc ecx
            test al,al
        .until zero?
        add ecx,2               ; family and leading zero, without the terminator
        mov xAddressSize,ecx
        sub esp,16
        mov dword ptr [esp],AF_UNIX
        mov dword ptr [esp+4],SOCK_STREAM
        mov dword ptr [esp+8],0
        xSocketCall SOCKET_CREATE
        js failed
        mov xSocket,eax
        sub esp,16
        mov [esp],eax
        mov dword ptr [esp+4],offset xAddress
        mov eax,xAddressSize
        mov [esp+8],eax
        xSocketCall SOCKET_CONNECT
        js refused
    .endif
    xor eax,eax
    ret
refused:
    mov ebx,xSocket
    mov eax,SYS_CLOSE
    int 80h
    mov xSocket,-1
failed:
    mov eax,-1
    ret
X11Connect endp

; Take one counted field of the authority file at EDI: a big-endian word with
; the size, then the bytes. Leaves the loop at noEntry when the file ends early.
authField macro start,bytes
    lea eax,[edi+2]
    cmp eax,limit
    ja noEntry
    movzx eax,word ptr [edi]
    rol ax,8
    add edi,2
    mov start,edi
    mov bytes,eax
    add edi,eax
    cmp edi,limit
    ja noEntry
endm

; Look up the MIT-MAGIC-COOKIE-1 entry for this display. Only the display number
; is compared, not the host. Without an entry both sizes stay zero.
X11LoadAuth proc uses ebx esi edi edx ecx
    local cursor:dword,limit:dword,display:dword,displaySize:dword
    local authKind:dword,kindSize:dword,cookie:dword,cookieSize:dword
    mov xAuthNameSize,0
    mov xAuthCookieSize,0
    invoke FindEnv,offset xAuthorityKey
    test eax,eax
    .if zero?
        invoke FindEnv,offset xHomeKey
        test eax,eax
        jz noEntry
        mov esi,eax
        mov edi,offset xAuthPath
        mov ecx,AUTH_PATH_LIMIT
        .repeat
            mov al,[esi]
            test al,al
            .break .if zero?
            dec ecx
            jz noEntry
            mov [edi],al
            inc edi
            inc esi
        .until 0
        mov esi,offset xAuthFile
        .repeat
            mov al,[esi]
            mov [edi],al
            inc edi
            inc esi
            test al,al
        .until zero?
        mov eax,offset xAuthPath
    .else
        mov esi,eax
        mov edi,offset xAuthPath
        mov ecx,AUTH_PATH_LIMIT
        .repeat
            mov al,[esi]
            test al,al
            .break .if zero?
            dec ecx
            jz noEntry
            mov [edi],al
            inc edi
            inc esi
        .until 0
        mov byte ptr [edi],0
        mov eax,offset xAuthPath
    .endif
    mov ebx,eax
    mov eax,SYS_OPEN
    xor ecx,ecx                 ; O_RDONLY
    xor edx,edx
    int 80h
    test eax,eax
    js noEntry
    mov ebx,eax
    mov esi,offset xAuthData
    mov edi,offset xAuthData+sizeof xAuthData
readMore:
    mov edx,edi
    sub edx,esi
    jle fileRead
    mov eax,SYS_READ
    mov ecx,esi
    int 80h
    cmp eax,-EINTR
    je readMore
    test eax,eax
    jle fileRead
    add esi,eax
    jmp readMore
fileRead:
    mov ebx,ebx                 ; still the file descriptor
    mov eax,SYS_CLOSE
    int 80h
    mov cursor,offset xAuthData
    mov limit,esi

    ; An entry is a family word and four counted fields: host, display, kind, cookie.
nextEntry:
    mov edi,cursor
    lea eax,[edi+2]
    cmp eax,limit
    ja noEntry
    add edi,2                   ; any family
    movzx eax,word ptr [edi]
    rol ax,8
    add edi,2
    add edi,eax                 ; any host
    cmp edi,limit
    ja noEntry
    authField display,displaySize
    authField authKind,kindSize
    authField cookie,cookieSize
    mov cursor,edi
    cmp kindSize,sizeof xCookieName-1
    jne nextEntry
    mov esi,authKind
    mov edi,offset xCookieName
    mov ecx,sizeof xCookieName-1
    repe cmpsb
    jne nextEntry
    mov eax,displaySize
    cmp eax,xDisplayLength
    jne nextEntry
    mov esi,display
    mov edi,offset xDisplayDigits
    mov ecx,eax
    repe cmpsb
    jne nextEntry
    mov eax,kindSize
    .if eax > sizeof xAuthName
        mov eax,sizeof xAuthName
    .endif
    mov xAuthNameSize,eax
    mov esi,authKind
    mov edi,offset xAuthName
    mov ecx,eax
    rep movsb
    mov eax,cookieSize
    .if eax > sizeof xAuthCookie
        mov eax,sizeof xAuthCookie
    .endif
    mov xAuthCookieSize,eax
    mov esi,cookie
    mov edi,offset xAuthCookie
    mov ecx,eax
    rep movsb
    ret
noEntry:
    ret
X11LoadAuth endp

; Send the connection setup and keep the first screen of the answer.
; Zero means success, -1 a refused or broken connection.
X11SetupConnection proc uses ebx esi edi
    local vendorSize:dword,vendorPadded:dword,formatCount:dword,screenCount:dword
    local formatOffset:dword,screen:dword,spare[2]:dword ; spare is unused
    mov edi,offset xRequest
    xor eax,eax
    mov ecx,sizeof xRequest/4
    rep stosd
    mov xRequest,'l'            ; little-endian client
    mov xRequest[2],X_PROTOCOL
    mov ax,word ptr xAuthNameSize
    mov word ptr xRequest[6],ax
    mov ax,word ptr xAuthCookieSize
    mov word ptr xRequest[8],ax
    lea edi,xRequest[12]
    mov esi,offset xAuthName
    mov ecx,xAuthNameSize
    rep movsb
    mov eax,edi
    sub eax,offset xRequest
    add eax,3                   ; name and cookie are padded to dwords
    and eax,-4
    lea edi,xRequest[eax]
    mov esi,offset xAuthCookie
    mov ecx,xAuthCookieSize
    rep movsb
    mov eax,edi
    sub eax,offset xRequest
    add eax,3
    and eax,-4
    invoke WriteAll,xSocket,offset xRequest,eax
    test eax,eax
    jnz failed
    invoke ReadExact,xSocket,offset xReplyData,8
    test eax,eax
    jnz failed
    cmp xReplyData,X_SETUP_SUCCESS
    jne failed
    movzx eax,word ptr xReplyData[6]
    shl eax,2
    cmp eax,sizeof xSetup
    ja failed
    invoke ReadExact,xSocket,offset xSetup,eax
    test eax,eax
    jnz failed

    mov esi,offset xSetup
    mov eax,[esi+4]
    mov xIdBase,eax
    mov eax,[esi+8]
    mov xIdMask,eax
    movzx eax,word ptr [esi+18]
    mov xMaxRequest,eax
    movzx eax,byte ptr [esi+20]
    mov screenCount,eax
    movzx eax,byte ptr [esi+21]
    mov formatCount,eax
    movzx eax,byte ptr [esi+26]
    mov xMinKey,eax
    movzx eax,byte ptr [esi+27]
    mov xMaxKey,eax
    movzx eax,word ptr [esi+16]
    mov vendorSize,eax
    add eax,3
    and eax,-4
    mov vendorPadded,eax
    ; The vendor name follows the 32 fixed bytes, then the formats, then the screens.
    mov eax,32
    add eax,vendorPadded
    mov formatOffset,eax
    mov eax,formatCount
    shl eax,3
    add eax,formatOffset
    add eax,offset xSetup
    mov screen,eax
    mov edi,eax
    mov eax,[edi]
    mov xRoot,eax
    mov eax,[edi+8]
    mov xWhitePixel,eax
    mov eax,[edi+12]
    mov xBlackPixel,eax
    movzx eax,word ptr [edi+20]
    mov xScreenW,eax
    movzx eax,word ptr [edi+22]
    mov xScreenH,eax
    mov eax,[edi+32]
    mov xVisual,eax
    movzx eax,byte ptr [edi+38]
    mov xDepth,eax

    ; Find the pixel size of the root depth. Each format has 8 bytes.
    mov xPixelBits,32
    mov xScanPad,32
    xor ebx,ebx
    mov esi,formatOffset
    add esi,offset xSetup
    mov ecx,formatCount
    .repeat
        test ecx,ecx
        .break .if zero?
        mov al,[esi]
        .if al == byte ptr xDepth
            movzx eax,byte ptr [esi+1]
            mov xPixelBits,eax
            movzx eax,byte ptr [esi+2]
            mov xScanPad,eax
            .break
        .endif
        add esi,8
        dec ecx
    .until 0
    xor eax,eax
    ret
failed:
    mov eax,-1
    ret
X11SetupConnection endp

; Set WM_NAME.
X11SetTitle proc uses ebx esi edi
    mov edi,offset xRequest
    xor eax,eax
    mov ecx,16
    rep stosd
    mov xRequest,X_CHANGE_PROPERTY
    mov xRequest[1],PROP_PREPEND ; the new window has no title yet
    mov word ptr xRequest[2],10
    mov eax,xWindow
    mov dword ptr xRequest[4],eax
    mov dword ptr xRequest[8],XA_WM_NAME
    mov dword ptr xRequest[12],XA_STRING
    mov xRequest[16],8          ; bits per unit
    mov dword ptr xRequest[20],sizeof xTitle
    mov esi,offset xTitle
    lea edi,xRequest[24]
    mov ecx,sizeof xTitle
    rep movsb
    invoke X11SendRequest,offset xRequest,40
    ret
X11SetTitle endp

; Ask for an extension with a five-letter name, given as its first four letters
; in reverse order and the last one. EAX is its major opcode. Jumps to missing
; when the server does not have it.
queryExtension macro firstFour,last,missing
    mov edi,offset xRequest
    xor eax,eax
    mov ecx,8
    rep stosd
    mov xRequest,X_QUERY_EXTENSION
    mov word ptr xRequest[2],4
    mov word ptr xRequest[4],5
    mov dword ptr xRequest[8],firstFour
    mov xRequest[12],last
    invoke X11SendRequest,offset xRequest,16
    call X11ReadReply
    test eax,eax
    jnz missing
    cmp xPacket[8],0            ; present
    je missing
    movzx eax,xPacket[9]
endm

; Use the first RandR monitor, otherwise the whole root window.
X11QueryMonitor proc uses ebx esi edi
    mov eax,xScreenW
    mov xMonitorW,eax
    mov eax,xScreenH
    mov xMonitorH,eax
    mov xMonitorX,0
    mov xMonitorY,0
    queryExtension 'DNAR','R',finished
    mov xRandrOpcode,eax
    test eax,eax
    jz finished
    mov edi,offset xRequest
    xor eax,eax
    mov ecx,8
    rep stosd
    mov al,byte ptr xRandrOpcode
    mov xRequest,al
    mov xRequest[1],RANDR_GET_MONITORS
    mov word ptr xRequest[2],3
    mov eax,xRoot
    mov dword ptr xRequest[4],eax
    mov xRequest[8],0           ; inactive monitors too
    invoke X11SendRequest,offset xRequest,12
    call X11ReadReply
    test eax,eax
    jnz finished
    mov eax,dword ptr xPacket[12]
    test eax,eax                ; number of monitors
    jz finished
    movzx eax,word ptr xReplyData[12]
    test eax,eax
    jz finished
    mov xMonitorW,eax
    movzx eax,word ptr xReplyData[14]
    test eax,eax
    .if !zero?
        mov xMonitorH,eax
        movsx eax,word ptr xReplyData[8]
        mov xMonitorX,eax
        movsx eax,word ptr xReplyData[10]
        mov xMonitorY,eax
    .else
        mov eax,xScreenW
        mov xMonitorW,eax
        mov eax,xScreenH
        mov xMonitorH,eax
        mov xMonitorX,0
        mov xMonitorY,0
    .endif
finished:
    ret
X11QueryMonitor endp

; Remember the major opcode of XTEST, zero without the extension.
X11QueryXTest proc uses ebx esi edi
    mov xTestOpcode,0
    queryExtension 'SETX','T',finished
    mov xTestOpcode,eax
finished:
    ret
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

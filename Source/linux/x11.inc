; X11 client over the Unix socket: connection, window, input and pictures.
; Every request starts with its opcode, one detail byte and its length in dwords.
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
X_ERROR equ 0                   ; packet types below the events
X_REPLY equ 1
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
COPY_FROM_PARENT equ 0          ; CreateWindow
INPUT_OUTPUT equ 1
CW_BACK_PIXEL equ 2h
CW_EVENT_MASK equ 800h
WINDOW_EVENTS equ 22807fh       ; keys, buttons, enter, leave, motion, expose, structure, focus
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
; Visual, scan line pad, request limit, both pixels, both key limits and the
; display number are stored but never read.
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
    .while 1
        test edi,edi
        .break .if zero?
        mov eax,SYS_WRITE
        mov ecx,esi
        mov edx,edi
        int 80h
        .continue .if eax == -EINTR
        test eax,eax
        jle failed
        add esi,eax
        sub edi,eax
    .endw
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
    .while 1
        test edi,edi
        .break .if zero?
        mov eax,SYS_READ
        mov ecx,esi
        mov edx,edi
        int 80h
        .continue .if eax == -EINTR
        test eax,eax
        jle failed
        add esi,eax
        sub edi,eax
    .endw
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
    test al,al                      ; X_ERROR
    jz skipError
    cmp al,X_REPLY
    je replyFound
    call X11HandleEvent
    jmp nextPacket
replyFound:
    mov eax,dword ptr xPacket[4]
    shl eax,2                       ; the length counts dwords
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
        add edx,eax                 ; inexact, EAX keeps upper address bytes; only the text is used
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
        add ecx,2                   ; family and leading zero, without the terminator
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
    xor ecx,ecx                     ; O_RDONLY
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
    mov ebx,ebx                     ; still the file descriptor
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
    add edi,2                       ; any family
    movzx eax,word ptr [edi]
    rol ax,8
    add edi,2
    add edi,eax                     ; any host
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

; Send the connection setup and keep the first screen of the answer. Zero means
; success, -1 a refused or broken connection.
X11SetupConnection proc uses ebx esi edi
    local vendorSize:dword,vendorPadded:dword,formatCount:dword,screenCount:dword
    local formatOffset:dword,screen:dword,spare[2]:dword ; spare: unused
    mov edi,offset xRequest
    xor eax,eax
    mov ecx,sizeof xRequest/4
    rep stosd
    mov xRequest,'l'                ; little-endian client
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
    add eax,3                       ; name and cookie are padded to dwords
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
    mov xRequest[1],PROP_PREPEND    ; the new window has no title yet
    mov word ptr xRequest[2],10
    mov eax,xWindow
    mov dword ptr xRequest[4],eax
    mov dword ptr xRequest[8],XA_WM_NAME
    mov dword ptr xRequest[12],XA_STRING
    mov xRequest[16],8              ; bits per unit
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
    cmp xPacket[8],0                ; present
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
    mov xRequest[8],0               ; inactive monitors too
    invoke X11SendRequest,offset xRequest,12
    call X11ReadReply
    test eax,eax
    jnz finished
    mov eax,dword ptr xPacket[12]
    test eax,eax                    ; number of monitors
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
    .if sign?
        xor ecx,ecx
    .endif
    shr ecx,1
    add ecx,xMonitorX
    mov xWindowX,ecx
    mov ebx,xMonitorH
    sub ebx,edx
    .if sign?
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
    mov xRequest[1],COPY_FROM_PARENT ; depth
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
    mov word ptr xRequest[20],0     ; border width
    mov word ptr xRequest[22],INPUT_OUTPUT
    mov dword ptr xRequest[24],COPY_FROM_PARENT ; visual
    mov dword ptr xRequest[28],CW_BACK_PIXEL or CW_EVENT_MASK
    mov dword ptr xRequest[32],0    ; black background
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
    mov dword ptr xRequest[12],0    ; all values at their defaults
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
    local now[2]:dword              ; seconds, nanoseconds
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
    mov ecx,NANOS_PER_MILLI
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
    mov xRequest,X_TRANSLATE_COORDS ; point 0,0 of the window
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
    mov xRequest[5],0               ; absolute position on the current root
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
    mov xRequest[1],1               ; unused byte of this request
    mov word ptr xRequest[2],6
    mov dword ptr xRequest[4],0     ; from anywhere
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
    mov dword ptr xRequest[28],0    ; border width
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
    mov xRequest[1],0               ; no Expose events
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
    local stride:dword,maxRows:dword,row:dword,rows:dword
    local spare:dword               ; unused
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
        mov eax,rows                ; request length in dwords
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
        mov xRequest[20],0          ; left pad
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
    xor edx,edx                     ; do not wait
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
    test al,al                      ; skip errors and stray replies
    jz nextPacket
    cmp al,X_REPLY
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
buttonPress:                    ; the left button works like E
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
motion:                         ; look by the distance from the centre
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
exposed:                        ; the next frame repaints the picture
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
    .if xSocket >= 0                ; unsigned, so this also runs for -1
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

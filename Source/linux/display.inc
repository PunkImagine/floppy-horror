; Window state, scaling and presentation on top of the X11 client.
include linux\x11.inc
MAXPIXELS equ 3840*2160
RECORDBYTES equ 24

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
; A record holds six dwords. The last two reach into scaledFrame, which is
; already on screen when the record is written.
frameRecord dd 4 dup(?)         ; tick, clock (qword), game state
scaledFrame dd MAXPIXELS dup(?)
.code

; Turn on mouse look and ask for a centred pointer while the window is active.
MouseBounds proc
    .if !mode && xSocket != -1 && active
        call X11GrabPointer
        call X11RequestWarp
    .endif
    ret
MouseBounds endp

; Fit a 16:9 picture into the window and find its centre.
FitScreen proc uses ebx
    mov eax,clientW
    mov edx,clientH
    test eax,eax
    jz noWindow
    test edx,edx
    jz noWindow
    mov targetW,eax
    mov targetH,edx
    mov ebx,eax
    imul ebx,9
    mov ecx,edx
    imul ecx,16
    .if ebx > ecx
        mov eax,edx
        imul eax,16
        xor edx,edx
        mov ecx,9
        div ecx
        mov targetW,eax
    .else
        mov eax,clientW
        imul eax,9
        xor edx,edx
        mov ecx,16
        div ecx
        mov targetH,eax
    .endif
    mov eax,clientW
    sub eax,targetW
    shr eax,1
    mov targetX,eax
    mov eax,clientH
    sub eax,targetH
    shr eax,1
    mov targetY,eax
    mov eax,clientW
    shr eax,1
    mov xCenterX,eax
    mov eax,clientH
    shr eax,1
    mov xCenterY,eax
    ret
noWindow:
    mov targetX,0
    mov targetY,0
    mov targetW,0
    mov targetH,0
    ret
FitScreen endp

; Switch between the window and the full monitor.
ToggleScreen proc
    .if xSocket == -1
        ret
    .endif
    .if !fullscreen
        mov eax,clientW
        mov xWindowW,eax
        mov eax,clientH
        mov xWindowH,eax
        invoke X11ConfigureWindow,xMonitorX,xMonitorY,xMonitorW,xMonitorH
        mov fullscreen,1
        mov eax,xMonitorW
        mov clientW,eax
        mov eax,xMonitorH
        mov clientH,eax
        call FitScreen
        invoke X11ClearArea,0,0,0,0
        call X11Sync
        call X11QueryOrigin
        cmp mode,0
        jne done
        cmp xGrabbed,0
        je done
        call X11RequestWarp
    .else
        invoke X11ConfigureWindow,xWindowX,xWindowY,xWindowW,xWindowH
        mov fullscreen,0
        mov eax,xWindowW
        mov clientW,eax
        mov eax,xWindowH
        mov clientH,eax
        call FitScreen
        invoke X11ClearArea,0,0,0,0
        call X11Sync
        call X11QueryOrigin
        cmp mode,0
        jne done
        cmp xGrabbed,0
        je done
        call X11RequestWarp
    .endif
done:
    ret
ToggleScreen endp

; Scale the frame with nearest neighbour sampling. Positions are 16.16 fixed point.
X11ScaleFrame proc uses ebx esi edi,wide:dword,tall:dword
    local stepX:dword,stepY:dword,sourceY:dword,row:dword
    local spare:dword               ; unused
    local sourceX:dword,column:dword,sourceRow:dword,targetRow:dword
    mov eax,wide
    imul eax,tall
    cmp eax,MAXPIXELS
    ja Fatal
    mov eax,SWIDTH
    shl eax,16
    xor edx,edx
    div wide
    mov stepX,eax
    mov eax,SHEIGHT
    shl eax,16
    xor edx,edx
    div tall
    mov stepY,eax
    mov sourceY,0
    mov row,0
    .repeat
        mov eax,row
        .break .if eax >= tall
        mov edx,sourceY
        shr edx,16
        .if edx >= SHEIGHT
            mov edx,SHEIGHT-1
        .endif
        mov eax,edx
        imul eax,SWIDTH*4
        add eax,offset frame
        mov sourceRow,eax
        mov eax,row
        imul eax,wide
        shl eax,2
        add eax,offset scaledFrame
        mov targetRow,eax
        mov sourceX,0
        mov column,0
        mov esi,sourceRow
        mov edi,targetRow
        mov ebx,stepX
        .repeat
            mov eax,column
            .break .if eax >= wide
            mov edx,sourceX
            shr edx,16
            .if edx >= SWIDTH
                mov edx,SWIDTH-1
            .endif
            mov ecx,[esi+edx*4]
            mov [edi],ecx
            add edi,4
            add sourceX,ebx
            inc column
        .until 0
        mov eax,stepY
        add sourceY,eax
        inc row
    .until 0
    ret
X11ScaleFrame endp

; Append one record per presented frame to the file named by FH_FRAME_LOG.
LinuxLogFrame proc uses ebx esi edi
    .if !frameLogReady
        mov frameLogReady,1
        invoke FindEnv,offset frameLogKey
        test eax,eax
        jz noLog
        invoke OpenOutput,eax
        mov frameLog,eax
    .endif
    .if frameLog != -1
        mov eax,tick
        mov frameRecord,eax
        invoke QueryPerformanceCounter,offset frameRecord+4
        mov eax,gameState
        mov frameRecord[12],eax
        mov eax,yaw
        mov frameRecord[16],eax
        mov eax,pitch
        mov frameRecord[20],eax
        invoke OutputBytes,frameLog,offset frameRecord,RECORDBYTES
    .endif
noLog:
    ret
LinuxLogFrame endp

; Show the frame and wait for the X server.
Present proc uses ebx esi edi
    .if xSocket == -1 || !targetW || !targetH
        ret
    .endif
    .if targetW == SWIDTH && targetH == SHEIGHT
        invoke X11PutImage,offset frame,SWIDTH,SHEIGHT,targetX,targetY
    .else
        invoke X11ScaleFrame,targetW,targetH
        invoke X11PutImage,offset scaledFrame,targetW,targetH,targetX,targetY
    .endif
    call X11Sync
    call LinuxLogFrame
    ret
Present endp

; Same key table as in the Windows build. Nothing calls it here, X11 keys go
; through xKeyActions.
KeyEvent proc vk:dword,down:dword
    mov eax,vk
    mov edx,1
    .if eax == 'W' || eax == 26h
    .elseif eax == 'S' || eax == 28h
        mov edx,2
    .elseif eax == 'A' || eax == 25h
        mov edx,4
    .elseif eax == 'D' || eax == 27h
        mov edx,8
    .elseif eax == 'E'
        mov edx,16
    .elseif eax == 'F'
        mov edx,TORCH_KEY
    .elseif eax == 'Q'
        mov edx,HIDE_KEY
    .elseif eax == 10h
        mov edx,32
    .elseif eax == 13
        mov edx,ENTER_KEY
    .elseif eax == 32
        mov edx,WHISTLE_KEY
    .elseif eax == 9
        mov edx,MAP_KEY
    .elseif eax == 11h
        mov edx,QUIET_KEY
    .elseif eax == 'R'
        mov edx,128
    .elseif eax == 1bh && down
        mov running,0
        ret
    .elseif eax == 7ah && down
        mov pendingF11,1
        ret
    .else
        ret
    .endif
    .if down
        or keyState,edx
        or taps,edx
    .else
        not edx
        and keyState,edx
    .endif
    ret
KeyEvent endp

; Handle window and input events. A new focus takes the pointer again.
PumpMessages proc
    .if xSocket != -1
        call X11PumpEvents
        .if xFocusChanged && !mode && active
            mov xFocusChanged,0
            call MouseBounds
        .endif
        call X11FlushWarp
    .endif
    ret
PumpMessages endp

; Reset the window state and open the window. Hidden probes only get a virtual size.
OpenDisplay proc uses ebx esi edi
    mov running,1
    mov hWnd,0
    mov hDC,0
    mov fullscreen,0
    mov active,0
    mov keyState,0
    mov taps,0
    mov pendingF11,0
    mov clientW,0
    mov clientH,0
    mov targetX,0
    mov targetY,0
    mov targetW,0
    mov targetH,0
    mov firstInput,0
    mov lastInput,8
    mov lastInput[4],0
    mov xGrabbed,0
    mov xSocket,-1
    mov xWindow,0
    mov xContext,0
    mov xCenterX,0
    mov xCenterY,0
    .if mode && mode != 's' && mode != 'p'
        mov active,1
        mov clientW,SWIDTH
        mov clientH,SHEIGHT
        mov targetW,SWIDTH
        mov targetH,SHEIGHT
        ret
    .endif
    call X11Open
    test eax,eax
    jnz Fatal
    mov eax,xWindowW
    mov clientW,eax
    mov eax,xWindowH
    mov clientH,eax
    mov eax,xWindow
    mov hWnd,eax
    mov hDC,1
    call FitScreen
    mov active,1
    call X11NowMillis
    mov inputTime,eax
    mov lastInput[4],eax
    mov firstInput,eax
    .if mode
        call ToggleScreen           ; the visible probes run on the full monitor
    .else
        call MouseBounds
    .endif
    ret
OpenDisplay endp

; Close the window and the frame log.
CloseDisplay proc
    .if xSocket != -1
        call X11Close
    .endif
    .if frameLog != -1
        invoke CloseHandle,frameLog
        mov frameLog,-1
    .endif
    mov active,0
    mov clientW,0
    mov clientH,0
    mov hWnd,0
    mov hDC,0
    mov targetX,0
    mov targetY,0
    mov targetW,0
    mov targetH,0
    ret
CloseDisplay endp

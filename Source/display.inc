; GDI only receives the final CPU image. F11 is a borderless monitor-sized
; window, retaining the native display mode. Unused aspect ratios get bars.
WINSTYLE equ 00cf0000h
POPSTYLE equ 80000000h
.data
className db "FHBathWindow",0
rawMouse dw 1,2
dd 0,0
ifndef GAME_ONLY
lastInput dd 8,0
endif
.data?
windowClass dd 10 dup(?)
monitorInfo dd 10 dup(?)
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
savedRect dd 4 dup(?)
rc dd 4 dup(?)
msgBuffer dd 8 dup(?)
rawBytes dd ?
rawBuffer db 256 dup(?)
benchBmi dd 10 dup(?)
benchSurface dd ?
oldSurface dd ?
benchPtr dd ?
firstInput dd ?
.code

MouseBounds proc
ifndef GAME_ONLY
    .if mode
        ret
    .endif
endif
    .if active && clientW && clientH
        invoke GetClientRect,hWnd,offset rc
        invoke ClientToScreen,hWnd,offset rc
        invoke ClientToScreen,hWnd,offset rc+8
        invoke ClipCursor,offset rc
        invoke SetCursor,0
    .else
        invoke ClipCursor,0
    .endif
    ret
MouseBounds endp

FitScreen proc
    invoke GetClientRect,hWnd,offset rc
    mov eax,rc[8]
    mov edx,rc[12]
    mov clientW,eax
    mov clientH,edx
    mov targetW,eax
    mov targetH,edx
    imul eax,9
    imul edx,16
    .if eax > edx
        mov eax,edx
        xor edx,edx
        mov ecx,9
        div ecx
        mov targetW,eax
    .else
        shr eax,4
        mov targetH,eax
    .endif
    mov eax,clientW
    mov edx,clientH
    sub eax,targetW
    sub edx,targetH
    shr eax,1
    shr edx,1
    mov targetX,eax
    mov targetY,edx
    .if hDC && clientW && clientH
        invoke PatBlt,hDC,0,0,clientW,clientH,42h
    .endif
    call MouseBounds
    ret
FitScreen endp

ToggleScreen proc
    local isVisible:dword
    mov eax,10000000h
ifndef GAME_ONLY
    .if mode
        xor eax,eax
    .endif
endif
    mov isVisible,eax
    .if !fullscreen
        invoke GetWindowRect,hWnd,offset savedRect
        invoke MonitorFromWindow,hWnd,2
        invoke GetMonitorInfoA,eax,offset monitorInfo
        test eax,eax
        jz Fatal
        mov eax,isVisible
        or eax,POPSTYLE
        invoke SetWindowLongA,hWnd,-16,eax
        mov eax,monitorInfo[12]
        mov edx,monitorInfo[16]
        sub eax,monitorInfo[4]
        sub edx,monitorInfo[8]
        invoke SetWindowPos,hWnd,0,monitorInfo[4],monitorInfo[8],eax,edx,34h
        mov fullscreen,1
    .else
        mov eax,isVisible
        or eax,WINSTYLE
        invoke SetWindowLongA,hWnd,-16,eax
        mov eax,savedRect[8]
        mov edx,savedRect[12]
        sub eax,savedRect
        sub edx,savedRect[4]
        invoke SetWindowPos,hWnd,0,savedRect,savedRect[4],eax,edx,34h
        mov fullscreen,0
    .endif
    call FitScreen
    ret
ToggleScreen endp

Present proc
    .if targetW && targetH
        invoke StretchDIBits,hDC,targetX,targetY,targetW,targetH,0,0,SWIDTH,SHEIGHT,offset frame,offset bmi,0,00cc0020h
        cmp eax,0
        jle Fatal
        invoke GdiFlush
ifndef GAME_ONLY
        .if mode == 'p' || mode == 'v'
            invoke DwmFlush
            test eax,eax
            js Fatal
        .endif
endif
    .endif
    ret
Present endp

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

WindowProc proc wnd:dword,message:dword,wParam:dword,lParam:dword
    mov eax,message
    .if eax == 10h || eax == 2
        mov running,0
    .elseif eax == 5 || eax == 3
        .if hWnd
            call FitScreen
        .endif
    .elseif eax == 14h
        mov eax,1
        ret
    .elseif eax == 7 && !mode
        mov active,1
        call MouseBounds
    .elseif eax == 8 && !mode
        mov active,0
        mov keyState,0
        mov taps,0
        mov lookDX,0
        mov lookDY,0
        invoke ClipCursor,0
    .elseif eax == 20h && active && !mode
        movzx eax,word ptr lParam
        .if eax == 1
            invoke SetCursor,0
            mov eax,1
            ret
        .endif
        jmp useDefault
    .elseif eax == 100h
        .if !(lParam & 40000000h)
            invoke KeyEvent,wParam,1
        .endif
    .elseif eax == 101h
        invoke KeyEvent,wParam,0
    .elseif eax == 201h
        invoke KeyEvent,'E',1
    .elseif eax == 202h
        invoke KeyEvent,'E',0
    .elseif eax == 0ffh && active && !mode
        mov rawBytes,256
        invoke GetRawInputData,lParam,10000003h,offset rawBuffer,offset rawBytes,16
        .if eax >= 40 && eax <= 256 && dword ptr rawBuffer == 0 && !(word ptr rawBuffer[16] & 1)
            mov eax,dword ptr rawBuffer[28]
            add lookDX,eax
            mov eax,dword ptr rawBuffer[32]
            sub lookDY,eax
        .endif
        jmp useDefault
    .else
    useDefault:
        invoke DefWindowProcA,wnd,message,wParam,lParam
        ret
    .endif
    xor eax,eax
    ret
WindowProc endp

PumpMessages proc
    .repeat
        invoke PeekMessageA,offset msgBuffer,0,0,0,1
        .break .if !eax
        invoke TranslateMessage,offset msgBuffer
        invoke DispatchMessageA,offset msgBuffer
    .until 0
    .if pendingF11
        mov pendingF11,0
        call ToggleScreen
    .endif
    ret
PumpMessages endp

OpenDisplay proc uses ebx esi edi
    mov windowClass,23h
    mov windowClass[36],offset className
    mov monitorInfo,40
    invoke GetModuleHandleA,0
    mov windowClass[16],eax
    mov windowClass[4],offset WindowProc
    invoke RegisterClassA,addr windowClass
    test eax,eax
    jz Fatal
    invoke GetSystemMetrics,0
    mov esi,eax
    invoke GetSystemMetrics,1
    mov edi,eax
    mov rc,0
    mov rc[4],0
    mov rc[8],1280
    mov rc[12],720
    .if esi < 1320 || edi < 819
        mov rc[8],960
        mov rc[12],540
    .endif
    invoke AdjustWindowRect,offset rc,WINSTYLE,0
    mov eax,rc[8]
    mov edx,rc[12]
    sub eax,rc
    sub edx,rc[4]
    sub esi,eax
    sub edi,edx
    sar esi,1
    sar edi,1
    xor ebx,ebx
ifndef GAME_ONLY
    .if mode
        mov ebx,080000a8h
    .endif
endif
    invoke CreateWindowExA,ebx,offset className,offset titleText,WINSTYLE,esi,edi,eax,edx,0,0,windowClass[16],0
    mov hWnd,eax
    test eax,eax
    jz Fatal
    mov running,1
ifndef GAME_ONLY
    .if mode
        ; Exercise the actual HWND callback, including F11 in both directions.
        invoke SendMessageA,hWnd,100h,7ah,0
        call PumpMessages
        cmp fullscreen,1
        jne Fatal
        call ToggleScreen
        call ToggleScreen
        invoke SendMessageA,hWnd,100h,'W',0
        cmp keyState,1
        jne Fatal
        invoke SendMessageA,hWnd,101h,'W',0
        cmp keyState,0
        jne Fatal
        mov taps,0
    .else
endif
        mov eax,hWnd
        mov dword ptr rawMouse[8],eax
        invoke RegisterRawInputDevices,addr rawMouse,1,12
        test eax,eax
        jz Fatal
ifndef GAME_ONLY
    .endif
    call FitScreen
    .if mode && mode != 's' && mode != 'p'
        ; Full-size offscreen path for a busy workstation.
        invoke CreateCompatibleDC,0
        mov hDC,eax
        mov benchBmi,40
        mov eax,clientW
        mov benchBmi[4],eax
        mov eax,clientH
        neg eax
        mov benchBmi[8],eax
        mov benchBmi[12],200001h
        invoke CreateDIBSection,hDC,offset benchBmi,0,offset benchPtr,0,0
        test eax,eax
        jz Fatal
        mov benchSurface,eax
        invoke SelectObject,hDC,eax
        mov oldSurface,eax
    .else
endif
        invoke GetDC,hWnd
        mov hDC,eax
ifndef GAME_ONLY
        .if !mode
endif
            invoke ShowWindow,hWnd,5
ifndef GAME_ONLY
        .else
            invoke GetLastInputInfo,addr lastInput
            mov eax,lastInput[4]
            mov firstInput,eax
            invoke ShowWindow,hWnd,4
            invoke IsWindowVisible,hWnd
            test eax,eax
            jz Fatal
        .endif
    .endif
endif
    call FitScreen
    ret
OpenDisplay endp

CloseDisplay proc
ifndef GAME_ONLY
    .if !mode
endif
        invoke ClipCursor,0
ifndef GAME_ONLY
    .else
        invoke SendMessageA,hWnd,100h,1bh,0
        cmp running,0
        jne Fatal
    .endif
    .if benchSurface
        invoke SelectObject,hDC,oldSurface
        invoke DeleteObject,benchSurface
        invoke DeleteDC,hDC
    .else
endif
        invoke ReleaseDC,hWnd,hDC
ifndef GAME_ONLY
    .endif
endif
    mov hDC,0
    invoke DestroyWindow,hWnd
    ret
CloseDisplay endp

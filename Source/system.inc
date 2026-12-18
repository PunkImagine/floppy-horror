; Win32 imports. Only Windows system DLLs.
ExitProcess proto :dword
GetModuleHandleA proto :dword
GetCommandLineA proto
IsWindowVisible proto :dword
QueryPerformanceCounter proto :dword
QueryPerformanceFrequency proto :dword
CreateThread proto :dword,:dword,:dword,:dword,:dword,:dword
CreateEventA proto :dword,:dword,:dword,:dword
SetEvent proto :dword
WaitForSingleObject proto :dword,:dword
WaitForMultipleObjects proto :dword,:dword,:dword,:dword
CreateFileA proto :dword,:dword,:dword,:dword,:dword,:dword,:dword
WriteFile proto :dword,:dword,:dword,:dword,:dword
CloseHandle proto :dword
Sleep proto :dword
SetProcessDPIAware proto
GetSystemMetrics proto :dword
RegisterClassA proto :dword
CreateWindowExA proto :dword,:dword,:dword,:dword,:dword,:dword,:dword,:dword,:dword,:dword,:dword,:dword
AdjustWindowRect proto :dword,:dword,:dword
DefWindowProcA proto :dword,:dword,:dword,:dword
PostQuitMessage proto :dword
DestroyWindow proto :dword
ShowWindow proto :dword,:dword
GetDC proto :dword
ReleaseDC proto :dword,:dword
GetClientRect proto :dword,:dword
PeekMessageA proto :dword,:dword,:dword,:dword,:dword
DispatchMessageA proto :dword
TranslateMessage proto :dword
SetWindowLongA proto :dword,:dword,:dword
SetWindowPos proto :dword,:dword,:dword,:dword,:dword,:dword,:dword
GetWindowRect proto :dword,:dword
MonitorFromWindow proto :dword,:dword
GetMonitorInfoA proto :dword,:dword
ClientToScreen proto :dword,:dword
SetCursor proto :dword
ClipCursor proto :dword
StretchDIBits proto :dword,:dword,:dword,:dword,:dword,:dword,:dword,:dword,:dword,:dword,:dword,:dword,:dword
PatBlt proto :dword,:dword,:dword,:dword,:dword,:dword
CreateCompatibleDC proto :dword
CreateDIBSection proto :dword,:dword,:dword,:dword,:dword,:dword
SelectObject proto :dword,:dword
DeleteObject proto :dword
DeleteDC proto :dword
GdiFlush proto
DwmFlush proto
GetDeviceCaps proto :dword,:dword
waveOutOpen proto :dword,:dword,:dword,:dword,:dword,:dword
waveOutPrepareHeader proto :dword,:dword,:dword
waveOutWrite proto :dword,:dword,:dword
waveOutReset proto :dword
waveOutUnprepareHeader proto :dword,:dword,:dword
waveOutClose proto :dword
timeBeginPeriod proto :dword
timeEndPeriod proto :dword

.data
titleText db "Floppy Horror",0
.data?
frequency dq ?
startup dq ?
ifndef GAME_ONLY
mode dd ?
else
mode equ 0
endif
retcode dd ?
.code
Fatal proc
    invoke ExitProcess,13
Fatal endp

ifndef GAME_ONLY
OpenOutput proc filename:dword
    ; Only create new probe files. Never truncate an existing recording.
    invoke CreateFileA,filename,40000000h,0,0,1,80h,0
    cmp eax,-1
    je Fatal
    ret
OpenOutput endp

OutputBytes proc handle:dword,buffer:dword,amount:dword
    local actual:dword
    invoke WriteFile,handle,buffer,amount,addr actual,0
    test eax,eax
    jz Fatal
    mov eax,actual
    cmp eax,amount
    jne Fatal
    ret
OutputBytes endp
endif
RegisterRawInputDevices proto :dword,:dword,:dword
GetRawInputData proto :dword,:dword,:dword,:dword,:dword
GetLastInputInfo proto :dword
SendMessageA proto :dword,:dword,:dword,:dword
waveOutPause proto :dword

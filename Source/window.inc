ifdef LINUX
include linux\display.inc
include linux\device.inc
else
include device.inc
include display.inc
endif

.data?
simStart dq ?
lastTime dd ?
fixedDebt dd ?
paintDebt dd ?
.code

StepGame proc
    call UpdateWorld
    call MixSound
    inc tick
    ret
StepGame endp

; EAX is elapsed microseconds since the current counter origin. Return
; the delta in EDX and rebase before the signed conversion could overflow.
consumeElapsed macro
    mov edx,eax
    sub edx,lastTime
    mov lastTime,eax
    .if eax >= 1000000000
        push edx
        invoke QueryPerformanceCounter,addr simStart
        pop edx
        mov lastTime,0
    .endif
endm

RunWindow proc
    call OpenDisplay
    call OpenSound
ifndef GAME_ONLY
    call StartJournal
endif
    invoke timeBeginPeriod,1
    invoke QueryPerformanceCounter,addr simStart
    mov fixedDebt,2000000
    .while running
        call PumpMessages
        .break .if !running
        invoke ElapsedUS,addr simStart
        consumeElapsed
        .if !active || !clientW || !clientH
            invoke Sleep,25
            mov fixedDebt,0
            .continue
        .endif
        .if edx > 100000
            mov edx,100000
        .endif
        add paintDebt,edx
        imul edx,60
        add fixedDebt,edx
        .while fixedDebt >= 1000000
            mov eax,keyState
            or eax,taps
            mov actions,eax
            mov taps,0
            call StepGame
            call QueueSound
            sub fixedDebt,1000000
        .endw
        .if paintDebt >= 8333
            sub paintDebt,8333
            .if paintDebt >= 8333
                mov paintDebt,0
            .endif
            call DrawFrame
            call Present
ifndef GAME_ONLY
            call LogPresentation
endif
        .else
            invoke Sleep,1
        .endif
    .endw
    invoke timeEndPeriod,1
ifndef GAME_ONLY
    call StopJournal
endif
    call CloseSound
    call CloseDisplay
    ret
RunWindow endp

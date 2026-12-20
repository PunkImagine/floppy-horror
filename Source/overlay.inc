include lettering.inc
include interface.inc
include map.inc
.code
DrawOverlay proc
    call ScreenPaper
    .if gameState == TITLE_SCREEN
        call TitleCard
    .elseif gameState == CAUGHT
        mov eax,sceneTicks
        shl eax,1
        neg eax
        add eax,116
        invoke DimScene,eax,480303h
    .elseif gameState == IN_BATHS
        .if blackout
            mov eax,blackout
            imul eax,3
            neg eax
            add eax,127
            invoke DimScene,eax,0
        .endif
        .if photoFlash
            imul eax,photoFlash,18
            imul eax,10101h
            invoke DimScene,80,eax
        .endif
        .if actions & MAP_KEY
            call EvacuationPlan
        .elseif inspection
            invoke DimScene,32,0
            .if inspection == 9 && !(jobFlags & 4)
                call Misregistered
            .else
                mov eax,inspection
                dec eax
                invoke ViewPrint,eax
            .endif
        .else
            call PlayHUD
        .endif
    .else
        call EndCard
    .endif
    ret
DrawOverlay endp

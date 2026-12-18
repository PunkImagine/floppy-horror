; Floppy Horror - single translation unit, no runtime library.
.686
.xmm
.model flat, stdcall
option casemap:none

include system.inc
include math.inc
include state.inc

segmentMark macro tag
    .data
    public tag&Data
    tag&Data label byte
    .code
    public tag&Code
    tag&Code label byte
endm

segmentMark Image
include type.inc
include decals.inc
include texture.inc
include camera.inc
include project.inc
include raster.inc
include shade.inc
include effects.inc
include render.inc

segmentMark World
include geometry.inc
include tubes.inc
include bake.inc
include baths.inc
include motion.inc

segmentMark Sound
include sound.inc

segmentMark Enemy
include navigation.inc
include hunt.inc
include shelter.inc
include attendant.inc
include visions.inc
segmentMark Host
include play.inc
include overlay.inc
include window.inc
ifdef ROUTE_LAB
include lab.inc
endif
segmentMark Diagnostics
include probes.inc
include telemetry.inc
segmentMark Entry

main proc
    local fpControl:dword
    ; Let vanishing filter tails decay to silence instead of subnormal values.
    stmxcsr fpControl
    or fpControl,8040h
    ldmxcsr fpControl
    invoke SetProcessDPIAware
    invoke QueryPerformanceFrequency,addr frequency
    invoke QueryPerformanceCounter,addr startup
ifdef ROUTE_LAB
    mov mode,'z'
    call MakeBaths
    call StartGame
    call TrialLoop
else
    call ParseMode
    call MakeTextures
    call MakeBaths
    call BakeWorld
    call StartWorkers
    call StartGame
    .if mode
        call RunProbe
    .else
        call RunWindow
    .endif
endif
    invoke ExitProcess,retcode
main endp
segmentMark Last
end main

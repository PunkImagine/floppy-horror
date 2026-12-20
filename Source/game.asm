; Floppy Horror - single translation unit, no runtime library.
.686
.xmm
.model flat, stdcall
option casemap:none

segmentMark macro tag
    .data
    public tag&Data
    tag&Data label byte
    .code
    public tag&Code
    tag&Code label byte
endm

segmentMark Framework
include system.inc
segmentMark Shared
include math.inc
include state.inc

segmentMark Prints
.data
printSource label byte
include prints.inc
printLimit label byte
segmentMark Tracks
.data
trackSource label byte
include trackdata.inc
trackLimit label byte
segmentMark Skins
.data
skinSource label byte
include skins.inc
skinLimit label byte
segmentMark Fields
.data
fieldSource label byte
include fields.inc
fieldLimit label byte
segmentMark Artwork
include type.inc
include album.inc
include refraction.inc
include decals.inc
include boards.inc
include dial.inc
include texture.inc
segmentMark Image
include camera.inc
include project.inc
include raster.inc
include shade.inc
include effects.inc
include render.inc

segmentMark Geometry
include geometry.inc
include tubes.inc
segmentMark Light
include bake.inc
segmentMark World
include baths.inc
include archive.inc
include plant.inc
include receiver.inc
include therapy.inc
include dynamo.inc
include tanks.inc
include rescue.inc
include records.inc
include ticket.inc
segmentMark Movement
include motion.inc

segmentMark Sound
include sound.inc

segmentMark Enemy
include navigation.inc
include hunt.inc
include shelter.inc
segmentMark Actors
include attendant.inc
include visions.inc
segmentMark Journey
include layers.inc
include play.inc
segmentMark Overlay
include overlay.inc
segmentMark Host
include window.inc
ifdef ROUTE_LAB
include lab.inc
endif
segmentMark Diagnostics
ifndef GAME_ONLY
include probes.inc
include telemetry.inc
endif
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
    call BuildLevels
    call StartGame
    call TrialLoop
else
ifndef GAME_ONLY
    call ParseMode
endif
    call MakeTextures
    call BuildLevels
    call StartWorkers
    call StartGame
ifndef GAME_ONLY
    .if mode
        call RunProbe
    .else
endif
        call RunWindow
ifndef GAME_ONLY
    .endif
endif
endif
    invoke ExitProcess,retcode
main endp
segmentMark Last
end main

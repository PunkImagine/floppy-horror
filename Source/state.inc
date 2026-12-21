; Geometry and frame contracts shared by the software pipeline.
SWIDTH equ 960
SHEIGHT equ 540
NPIX equ SWIDTH*SHEIGHT
NWORK equ 8
MAXFACE equ 49152
MAXBOX equ 4096
MAXLAMP equ 160
MAXLUX equ 4194304

; Face origins and spans are xyz vectors. Values in the fourth lane are zero.
F_O equ 0
F_U equ 16
F_V equ 32
F_N equ 48
F_W equ 64
F_H equ 68
F_M equ 72
F_FLAGS equ 76
F_LUX equ 80
F_STRIDE equ 84
F_S equ 88
F_T equ 92
F_CENTER equ 96
F_RAD equ 108
F_COLOR equ 112
F_SIZE equ 128
; Surface properties
WET equ 1
GLOW equ 2
TWOSIDE equ 4
LIVE equ 8
BENT equ 16
SURGE equ 32
FIELD_COUNT equ 4
FIELD_FRAMES equ 12
FIELD_PIXELS equ 128*128
F_DELTA equ 116
; Collision and shadow boxes
SOLID equ 1
CASTS equ 2
B_MIN equ 0
B_MAX equ 16
B_ATTR equ 32
B_SIZE equ 48
; Lights
L_POS equ 0
L_TINT equ 16
L_INV equ 32
L_RAD equ 36
L_GLOW equ 40
L_SIZE equ 48
; Projected convex polygon and edges
P_FACE equ 0
P_Y0 equ 4
P_Y1 equ 8
P_COUNT equ 12
P_EDGE equ 16
E_P equ 0
E_STEP equ 16
E_Y0 equ 32
E_Y1 equ 36
E_SIDE equ 40
E_SIZE equ 48
P_SIZE equ 16+5*E_SIZE

; Texture pages: 256,128,64,32
PAGEBYTES equ 348160
NTEX equ 64
T_TILE equ 0
T_FLOOR equ 1
T_PLASTER equ 2
T_RUST equ 3
T_LAMP equ 4
T_RED equ 5
T_BLACK equ 6
T_POOL equ 7

segmentMark Target
.data
align 16
frontCut real4 4.0
farCut real4 2350.0
focal real4 526.0
bmi dd 40,SWIDTH,-SHEIGHT,200001h,0,NPIX*4,0,0,0,0
.data?
imageW dd ?
imageH dd ?
lens real4 ?
midX real4 ?
midY real4 ?
align 16
faces db MAXFACE*F_SIZE dup(?)
boxes db MAXBOX*B_SIZE dup(?)
lamps db MAXLAMP*L_SIZE dup(?)
numFaces dd ?
numStatic dd ?
numBoxes dd ?
numLights dd ?
endLux dd ?
align 16
lightAtlas dd MAXLUX dup(?)
pages db NTEX*PAGEBYTES dup(?)
texFlags dd NTEX dup(?)
align 16
eye real4 4 dup(?)
look real4 4 dup(?)
rightVec real4 4 dup(?)
downVec real4 4 dup(?)
player real4 4 dup(?)
yaw real4 ?
pitch real4 ?
bob real4 ?
walkPhase real4 ?
isWalking dd ?
tick dd ?
actions dd ?
lookDX dd ?
lookDY dd ?
reflected dd ?
numPolys dd ?
align 16
polygons db MAXFACE*P_SIZE dup(?)
frame dd NPIX dup(?)
mirror dd NPIX/4 dup(?)
portrait dd NPIX/4 dup(?)
zBuffer real4 NPIX dup(?)
faceIds dd NPIX dup(?)
uBuffer real4 NPIX dup(?)
vBuffer real4 NPIX dup(?)
edgeA real4 SHEIGHT*4 dup(?)
edgeB real4 SHEIGHT*4 dup(?)
startEvents dd (NWORK-1) dup(?)
passReady dd ?
openBands dd ?
pendingBands dd ?
; Additional materials
T_ENAMEL equ 8
T_WOOD equ 9
T_STEEL equ 10
T_CONCRETE equ 11
T_GRATE equ 12
T_STRIPE equ 13
T_PANE equ 14
T_AQUA equ 15
T_STAIN equ 16
T_FLUOR equ 17
T_EMBER equ 18
T_LOCKER equ 19
T_PAINT equ 20
T_PIPE equ 21
T_GOLD equ 22
T_BORDER equ 23
T_GAUZE equ 24
T_FLESH equ 25
T_INK equ 26
T_BONE equ 27
T_DARKRED equ 28
T_CHECK equ 29
T_WHITE equ 30
T_CEIL equ 31
T_SIGNS equ 32
T_MARKS equ 33
T_POSTER equ 34
T_CLOCK equ 35
T_STEPS equ 36
T_VALVE equ 37
T_PRINT equ 38
PRINT_COUNT equ 9
LEVELS equ 9
T_DIRECTORY equ T_PRINT+PRINT_COUNT
T_SKIN equ T_DIRECTORY+LEVELS-1
T_VITREOUS equ T_SKIN
T_BAFFLE equ T_SKIN+1
T_MOSAIC equ T_SKIN+2
T_SILVER equ T_SKIN+3
T_FERRIC equ T_SKIN+4
T_MATTING equ T_SKIN+5
T_SINTER equ T_SKIN+6
T_DRESSING equ T_SKIN+7
SKIN_COUNT equ 8
T_DIAL equ T_SKIN+SKIN_COUNT
T_OTHER equ T_DIAL+1
if T_OTHER GT NTEX
    .err
endif
PLATE_W equ 384
PLATE_H equ 256
PLATE_SIZE equ PLATE_W*PLATE_H

; Play states and common inputs
TITLE_SCREEN equ 0
IN_BATHS equ 1
CAUGHT equ 2
DROWNED equ 3
ESCAPED equ 4
USE_KEY equ 16
RUN_KEY equ 32
ENTER_KEY equ 64
RESTART_KEY equ 128
MAP_KEY equ 256
QUIET_KEY equ 512
TORCH_KEY equ 2048
HIDE_KEY equ 4096
VALVE_TIME equ 126
; Keep the counters and all their instructions out of the game-only build.
tally macro instruction:vararg
ifndef GAME_ONLY
    instruction
endif
endm
ifndef GAME_ONLY
.data?
mistakes dd ?
visited dd ?
artSeen dd ?
zoneBits dd ?
huntEvents dd ?
huntSteps dd ?
huntFailures dd ?
winCount dd ?
lostCount dd ?
restartCount dd ?
whistles dd ?
moves dd ?
bumps dd ?
turnEvents dd ?
mixOverflow dd ?
dropped dd ?
tapeMask dd ?
endif
segmentMark Rules
.data
valveX dd -1780,2256,0,0
valveY dd 2966,1726,4696,-170
sprintRate real4 5.85
quietRate real4 1.80
.data?
gameState dd ?
area dd ?
areaTime dd ?
jobFlags dd ?
station sdword ?
inspection dd ?
stripRow db 4 dup(?)
stripChoice dd ?
workHint dd ?
minute dd ?
onClock dd ?
nightShift dd ?
lastGlimpse dd ?
workDelay dd ?
refuges dd ?
hideCount dd ?
legendWords dd ?
legendSize dd ?
hornTone dd ?
heldGaze dd ?
photoFlash dd ?
shutter dd ?
waveAge dd ?
waterBand dd ?
underTime dd ?
tideSignal dd ?
running dd ?
choice dd ?
helpPage dd ?
menuSound dd ?
torch dd ?
hiddenIn dd ?
coverDoor dd ?
coverSeen dd ?
lossReason dd ?
scareType dd ?
scareTicks dd ?
scareCount dd ?
runSeed dd ?
frightVoice dd ?
frightSide dd ?
coverTime dd ?
lampExposure dd ?
chaseTime dd ?
doorSound dd ?
sceneTicks dd ?
playTicks dd ?
valveMask dd ?
valveCount dd ?
nearValve sdword ?
operating sdword ?
crank dd ?
stamina dd ?
runLock dd ?
sprinting dd ?
quiet dd ?
hintTicks dd ?
cue dd ?
blackout dd ?
previousKeys dd ?
pressed dd ?
actualSpeed real4 ?
stepRate real4 ?
eyeShift real4 ?
align 16
hunter real4 4 dup(?)
hunterDir real4 4 dup(?)
hunterGoal real4 4 dup(?)
hunterAge dd ?
hunterSeen dd ?
hunterHeard dd ?
hunterDistance dd ?
hunterSpeed real4 ?
hunterPhase real4 ?
hunterState dd ?
hunterAlert dd ?
hunterTouch dd ?
hunterNext dd ?
patrolID dd ?
agitation dd ?
valveNoise dd ?

WHISTLE_KEY equ 1024
WHISTLE_WAIT equ 1200
.data?
whistleDelay dd ?
stunned dd ?
whistleSound dd ?
gateFlash dd ?

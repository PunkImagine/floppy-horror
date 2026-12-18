; Input scripts. Each entry applies the same mouse counts and action bits
; as the live game, then holds those keys for the specified simulation ticks.
.data
; Unsigned duration and key mask, signed mouse deltas, optional BMP name.
INPUT_BYTES equ 12
stepInput macro holdTicks,buttons,horizontal:=<0>,vertical:=<0>,capture:=<0>
    dw holdTicks,buttons,horizontal,vertical
    dd capture
endm
backName db "pressure.bmp",0
lockedName db "locked.bmp",0
posterName db "poster.bmp",0
titleName db "title.bmp",0
aName db "valve-a.bmp",0
bName db "valve-b.bmp",0
cName db "valve-c.bmp",0
spinAName db "spin-a.bmp",0
spinBName db "spin-b.bmp",0
spinCName db "spin-c.bmp",0
doneAName db "open-a.bmp",0
doneBName db "open-b.bmp",0
doneCName db "open-c.bmp",0
exitName db "exit.bmp",0
escapeName db "won.bmp",0
planName db "plan.bmp",0
scareName db "scare.bmp",0
chaseName db "chase.bmp",0
caughtName db "caught.bmp",0
lostName db "lost.bmp",0
resetName db "reset.bmp",0
standName db "stand.bmp",0
walkName db "walk.bmp",0
closeName db "close.bmp",0
basinName db "basin.bmp",0
towerName db "tower.bmp",0
bayName db "bay.bmp",0
doorName db "door.bmp",0
roomName db "room.bmp",0
nearName db "near.bmp",0
farName db "far.bmp",0
align 4
shortRoute label dword
    stepInput 30,0,0,0,standName
    stepInput 43,1,0,-36,walkName
    stepInput 65,1,0,36
    stepInput 42,4,-234,-12,closeName
    dd 0
hallRoute label dword
    stepInput 30,0,0,0,standName
    stepInput 48,1,0,-42,walkName
    stepInput 106,1,0,42,closeName
    stepInput 134,1,0,0,basinName
    stepInput 43,0,0,88,towerName
    stepInput 113,1,669,-88
    stepInput 21,0,-515,48,bayName
    dd 0

walkHall macro
    stepInput 30,0,0,0,standName
    stepInput 72,1,0,-43,walkName
    stepInput 78,1,0,43,closeName
    stepInput 178,1
endm
finishRoute label dword
    stepInput 11,0,0,0,titleName
    stepInput 1,ENTER_KEY,0,0,0
    stepInput 30,0,0,0,standName
    stepInput 72,1,0,-30,walkName
    stepInput 78,1,0,30,closeName
    stepInput 178,1,0,0,0
    stepInput 372,1,668,0,0
    stepInput 66,1,-668,0,0
    stepInput 112,1,668,0,0
    stepInput 111,1,-668,0,0
    stepInput 93,1,668,0,bName
    stepInput 72,USE_KEY,0,0,spinBName
    stepInput 60,USE_KEY,0,0,doneBName
    stepInput 100,1,-1337,0,0
    stepInput 108,1,2006,0,0
    stepInput 102,1,-2006,0,0
    stepInput 68,1,2006,0,0
    stepInput 365,1,-2006,0,0
    stepInput 372,1,0,0,0
    stepInput 76,1,669,0,0
    stepInput 210,1,-669,0,0
    stepInput 319,1,669,0,0
    stepInput 75,1,668,0,0
    stepInput 94,1,-668,0,aName
    stepInput 72,USE_KEY,0,0,spinAName
    stepInput 60,USE_KEY,0,0,doneAName
    stepInput 61,33,1337,0,0
    stepInput 1,1,0,0,0
    stepInput 85,33,-669,0,0
    stepInput 40,33,-668,0,0
    stepInput 3,1,0,0,0
    stepInput 104,33,668,0,0
    stepInput 483,1,-668,0,0
    stepInput 1,WHISTLE_KEY,0,0,0
    stepInput 184,1,668,0,0
    stepInput 26,1,-668,0,cName
    stepInput 72,USE_KEY,0,0,spinCName
    stepInput 60,USE_KEY,0,0,doneCName
    stepInput 116,33,668,0,0
    stepInput 1,1,0,0,0
    stepInput 173,33,669,0,0
    stepInput 693,1,0,0,0
    stepInput 84,33,-2006,0,0
    stepInput 42,1,0,0,0
    stepInput 96,33,2006,0,0
    stepInput 158,1,0,0,exitName
    stepInput 73,USE_KEY,0,0,escapeName
    stepInput 3,RESTART_KEY,0,0,resetName
    dd 0
journeyRoute label dword
    stepInput 58,0,0,0,titleName
    stepInput 1,64,0,0,0
    stepInput 97,0,0,0,standName
    stepInput 81,0,-247,0,0
    stepInput 88,0,-649,0,0
    stepInput 75,16,-441,0,lockedName
    stepInput 165,256,0,0,planName
    stepInput 55,0,468,0,0
    stepInput 24,0,468,0,0
    stepInput 91,513,401,-70,walkName
    stepInput 83,513,0,38,0
    stepInput 66,0,-281,41,0
    stepInput 76,513,-387,-9,closeName
    stepInput 78,0,461,48,0
    stepInput 47,1,875,-48,0
    stepInput 36,0,-447,0,0
    stepInput 125,513,-221,0,0
    stepInput 62,513,668,0,0
    stepInput 108,0,0,45,posterName
    stepInput 57,0,-494,-45,0
    stepInput 62,1,-174,0,0
    stepInput 42,1,-668,0,0
    stepInput 91,0,180,-13,0
    stepInput 76,0,922,32,0
    stepInput 58,0,-434,71,0
    stepInput 116,1,0,-90,basinName
    stepInput 110,0,0,79,towerName
    stepInput 64,0,-735,-79,0
    stepInput 71,0,1317,0,0
    stepInput 75,256,86,0,doorName
    stepInput 368,1,0,0,0
    stepInput 68,1,-668,0,0
    stepInput 118,1,668,0,0
    stepInput 112,1,-668,0,0
    stepInput 93,1,668,0,bName
    stepInput 72,16,0,0,spinBName
    stepInput 60,16,0,0,doneBName
    stepInput 100,1,-1336,0,0
    stepInput 2,1024,668,0,0
    stepInput 140,33,0,0,0
    stepInput 54,1,0,0,0
    stepInput 148,1,-668,0,0
    stepInput 159,1,0,0,0
    stepInput 138,1,668,0,0
    stepInput 78,0,-321,45,0
    stepInput 194,1,321,-45,0
    stepInput 152,1,0,0,0
    stepInput 181,1,-668,0,0
    stepInput 1,1024,1336,0,0
    stepInput 21,1,-668,0,cName
    stepInput 72,16,0,0,spinCName
    stepInput 60,16,0,0,doneCName
    stepInput 114,33,-668,0,0
    stepInput 162,33,-669,0,0
    stepInput 245,1,0,0,0
    stepInput 461,1,0,0,0
    stepInput 122,33,-668,0,0
    stepInput 123,33,668,0,0
    stepInput 114,1,0,0,0
    stepInput 48,16,0,0,backName
    stepInput 58,256,0,0,0
    stepInput 2,0,1337,0,0
    stepInput 145,33,0,0,0
    stepInput 82,1,0,0,0
    stepInput 169,1,668,0,0
    ; The attendant is coming down the same side of the pool. Freeze it
    ; before contact, sidestep along the columns, then regain the lane.
    stepInput 126,1,-668,0,0
    stepInput 1,WHISTLE_KEY
    stepInput 20,8
    stepInput 115,1
    stepInput 157,33,0,0,0
    stepInput 20,4
    stepInput 55,33,-668,0,0
    stepInput 277,1,0,0,0
    stepInput 35,1,-669,0,0
    stepInput 167,1,669,0,0
    stepInput 66,1,-669,0,0
    stepInput 137,1,669,0,0
    stepInput 97,1,668,0,aName
    stepInput 72,16,0,0,spinAName
    stepInput 1,USE_KEY or WHISTLE_KEY
    stepInput 59,16,0,0,doneAName
    stepInput 59,33,1337,0,0
    stepInput 47,33,-2005,0,0
    stepInput 180,33,2005,0,0
    stepInput 33,1,0,0,0
    stepInput 210,1,-669,0,0
    stepInput 72,1,669,0,0
    stepInput 1,0,-669,0,0
    stepInput 363,1,0,0,0
    stepInput 175,33,669,0,0
    stepInput 30,1,0,0,exitName
    stepInput 175,16,0,0,escapeName
    stepInput 3,128,0,0,resetName
    dd 0
lossRoute label dword
    stepInput 58,0,0,0,titleName
    stepInput 1,ENTER_KEY
    walkHall
    stepInput 5,MAP_KEY,-668,0,planName
    stepInput 179,1
    stepInput 1,0,668,0,scareName
    stepInput 1200,0,0,0,chaseName
    stepInput 600,0,0,0,lostName
    stepInput 2,RESTART_KEY,0,0,resetName
    dd 0
westRoute label dword
    walkHall
    stepInput 170,1,-668,0,doorName
    stepInput 194,1
    stepInput 76,1,668,0,roomName
    stepInput 121,1,-668
    stepInput 18,0,668,-35,nearName
    stepInput 89,1,-668,35
    stepInput 319,1,668
    stepInput 77,1,668
    stepInput 1,0,-668,0,farName
    dd 0
eastRoute label dword
    walkHall
    stepInput 149,1,668,0,doorName
    stepInput 224,1
    stepInput 91,1,-668,0,roomName
    stepInput 48,1
    stepInput 15,0,463,54,nearName
    stepInput 199,1,-463,-54
    stepInput 1,0,864,0,farName
    dd 0
northRoute label dword
    walkHall
    stepInput 171,1,668,0,doorName
    stepInput 351,1,-668
    stepInput 175,1,0,21,roomName
    stepInput 21,1
    stepInput 15,1,-260,-21,nearName
    ; Press against the tank, sidestep its rim, then return to the aisle.
    stepInput 199,1,260
    stepInput 10,8
    stepInput 95,1
    stepInput 10,4
    stepInput 1,0,-630,0,farName
    dd 0

.data?
route dd ?
routeTicks dd ?
entryTicks dd ?
entryFile dd ?
sampleOnly dd ?
traceFile dd ?
traceRow dd 8 dup(?)
gameTrace dd 12 dup(?)
gameFile dd ?
.data
gameName db "game.bin",0
traceName db "path.bin",0
include endurance.inc
.code
SelectRoute proc
    mov eax,offset shortRoute
    .if mode == 'h' || mode == 's' || mode == 'p' || mode == 'v'
        mov eax,offset hallRoute
    .elseif mode == 'r'
        mov eax,offset journeyRoute
    .elseif mode == 'j'
        mov eax,offset journeyRoute
        mov sampleOnly,1
    .elseif mode == 'f'
        mov eax,offset finishRoute
        mov sampleOnly,1
    .elseif mode == 'l'
        mov eax,offset lossRoute
        mov sampleOnly,1
    .elseif mode == 'b'
        mov eax,offset edgeRoute
        mov sampleOnly,1
    .elseif mode == 'c'
        mov eax,offset cornerRoute
        mov sampleOnly,1
    .elseif mode == 'd'
        mov eax,offset diveRoute
        mov sampleOnly,1
    .elseif mode == 'u'
        mov eax,offset menuRoute
        mov sampleOnly,1
    .elseif mode == 'w'
        mov eax,offset westRoute
        mov sampleOnly,1
    .elseif mode == 'e'
        mov eax,offset eastRoute
        mov sampleOnly,1
    .elseif mode == 'n'
        mov eax,offset northRoute
        mov sampleOnly,1
    .endif
    mov route,eax
    xor edx,edx
    .while word ptr [eax]
        movzx ecx,word ptr [eax]
        add edx,ecx
        add eax,INPUT_BYTES
    .endw
    mov routeTicks,edx
    .if mode == 'm'
        call SeriesLength
        mov sampleOnly,1
    .endif
    invoke OpenOutput,addr traceName
    mov traceFile,eax
    invoke OpenOutput,addr gameName
    mov gameFile,eax
    ret
SelectRoute endp
ReadEntry proc
    .if !entryTicks
        mov ecx,route
        .if mode == 'm' && !word ptr [ecx]
            mov eax,seriesIndex
            cmp eax,seriesEnd
            jae Fatal
            mov ecx,[eax]
            mov route,ecx
            add seriesIndex,4
        .endif
        movzx eax,word ptr [ecx]
        mov entryTicks,eax
        movzx eax,word ptr [ecx+2]
        mov actions,eax
        movsx eax,word ptr [ecx+4]
        mov lookDX,eax
        movsx eax,word ptr [ecx+6]
        mov lookDY,eax
        mov eax,[ecx+8]
        mov entryFile,eax
        .if mode == 'm' && seriesIndex != offset series+4
            mov entryFile,0
        .endif
        add route,INPUT_BYTES
    .endif
    dec entryTicks
    ret
ReadEntry endp
TraceEntry proc
    mov eax,tick
    mov traceRow,eax
    mov eax,actions
    mov traceRow[4],eax
    movss xmm0,player
    cvtss2si eax,xmm0
    mov traceRow[8],eax
    movss xmm0,player[4]
    cvtss2si eax,xmm0
    mov traceRow[12],eax
    mov eax,bumps
    mov traceRow[16],eax
    movss xmm0,yaw
    divss xmm0,degrees
    cvtss2si eax,xmm0
    mov traceRow[20],eax
    mov eax,numPolys
    mov traceRow[24],eax
    mov eax,gameState
    mov traceRow[28],eax
    invoke OutputBytes,traceFile,offset traceRow,32
    mov eax,valveMask
    mov gameTrace,eax
    mov eax,crank
    mov gameTrace[4],eax
    mov eax,nearValve
    mov gameTrace[8],eax
    mov eax,hunterState
    mov gameTrace[12],eax
    cvtss2si eax,hunter
    mov gameTrace[16],eax
    cvtss2si eax,hunter[4]
    mov gameTrace[20],eax
    mov eax,hunterDistance
    mov gameTrace[24],eax
    mov eax,huntFailures
    mov gameTrace[28],eax
    mov eax,winCount
    mov gameTrace[32],eax
    mov eax,lostCount
    mov gameTrace[36],eax
    mov eax,restartCount
    mov gameTrace[40],eax
    mov eax,mixOverflow
    mov gameTrace[44],eax
    invoke OutputBytes,gameFile,offset gameTrace,48
    ret
TraceEntry endp

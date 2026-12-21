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
include workroute.inc
include visit.inc
align 4
shortRoute label dword
    stepInput 30,0,0,0,standName
    stepInput 43,1,0,-36,walkName
    stepInput 65,1,0,36
    stepInput 42,4,-234,-12,closeName
    dd 0
darkRoute label dword
    stepInput 30,TORCH_KEY,0,0,standName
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
sightName db "sight.bmp",0
slitName db "slit.bmp",0
align 4
; These two approaches differ only in switching the light back on.
firstLocker macro lampKey
    stepInput 58,0,0,0,titleName
    stepInput 1,64
    stepInput 30,0,0,0,standName
    stepInput 72,1,0,-43,walkName
    stepInput 78,1,0,43,closeName
    stepInput 178,1
    stepInput 1,2048
    stepInput 362,1,-668
    stepInput 74,1,667
    stepInput 121,1,-667
    stepInput 1,256,0,0,roomName
    stepInput 89,1,-1
    stepInput 318,1,669
    stepInput 75,1,669
    stepInput 96,1,-671
    stepInput 1,0,2,0,aName
    stepInput 72,16,0,0,spinAName
    stepInput 60,16,0,0,doneAName
    stepInput 80,33,-1331
    stepInput 1,lampKey,-870,0,sightName
    stepInput 1,HIDE_KEY
    stepInput 26,0,0,0,slitName
endm
ambushRoute label dword
    firstLocker TORCH_KEY
    stepInput 290,0,0,0,lostName
    stepInput 1,RESTART_KEY,0,0,resetName
    dd 0
sprintRoute label dword
    stepInput 58,0,0,0,titleName
    stepInput 1,64,0,0,standName
    stepInput 205,33,0,0,walkName
    stepInput 134,33,-670,0,closeName
    stepInput 426,33,670
    stepInput 300,33,669
    stepInput 372,33,668
    stepInput 304,33,668
    stepInput 425,33,669,0,chaseName
    stepInput 304,33,668
    stepInput 375,33,669
    stepInput 297,33,668
    stepInput 425,33,669
    stepInput 90,33,0,0,lostName
    stepInput 1,128,0,0,resetName
    dd 0
finishRoute label dword
    firstLocker 0
    stepInput 629,0,0,0,nearName
    stepInput 1,4096
    stepInput 283,513,113
    stepInput 157,513,-586
    stepInput 173,1,668
    stepInput 102,1,-128
    stepInput 164,1,129
    stepInput 102,1,129
    stepInput 314,1,-117
    stepInput 278,1,657
    stepInput 94,1,-669
    stepInput 1,0,0,0,bName
    stepInput 72,16,0,0,spinBName
    stepInput 60,16,0,0,doneBName
    stepInput 79,33,-689
    stepInput 1,4096
    stepInput 930,0,0,0,farName
    stepInput 1,4096
    stepInput 126,1,-1316
    stepInput 93,1,666
    stepInput 279,1,670
    stepInput 170,1,-668
    stepInput 281,513,68
    stepInput 597,513,600
    stepInput 168,1
    stepInput 180,1,-668
    stepInput 23,1,661
    stepInput 1,0,7,0,cName
    stepInput 72,16,0,0,spinCName
    stepInput 60,16,0,0,doneCName
    stepInput 1,1024
    stepInput 123,33,676
    stepInput 146,33,662
    stepInput 184,1,26
    stepInput 543,1,-27
    stepInput 175,1,668
    stepInput 315,1,-668
    stepInput 1,0,0,0,exitName
    stepInput 65535,0,0,0,serviceRoute
journeyRoute label dword
    stepInput 71,0,0,0,titleName
    stepInput 1,64
    stepInput 97,0,0,0,standName
    stepInput 81,0,-247
    stepInput 88,0,-649
    stepInput 75,16,-441,0,lockedName
    stepInput 165,256,0,0,planName
    stepInput 55,0,468
    stepInput 24,0,468
    stepInput 91,513,401,-70,walkName
    stepInput 83,513,0,38
    stepInput 66,0,-281,41
    stepInput 76,513,-387,-9,closeName
    stepInput 78,0,461,48
    stepInput 47,1,875,-48
    stepInput 36,0,-447
    stepInput 125,513,-221
    stepInput 62,513,668
    stepInput 108,0,0,45,posterName
    stepInput 57,0,-494,-45
    stepInput 62,1,-174
    stepInput 42,1,-668
    stepInput 91,0,180,-13
    stepInput 76,0,922,32
    stepInput 58,0,-434,71
    stepInput 1,2048
    stepInput 116,1,0,-90,basinName
    stepInput 110,0,0,79,towerName
    stepInput 64,0,-735,-79
    stepInput 71,0,1317
    stepInput 75,256,86,0,doorName
    stepInput 368,1
    stepInput 68,1,-668
    stepInput 118,1,668
    stepInput 112,1,-668
    stepInput 93,1,668,0,bName
    stepInput 72,16,0,0,spinBName
    stepInput 60,16,0,0,doneBName
    stepInput 79,33,-690
    stepInput 1,4096
    stepInput 280,0
    stepInput 1,4096
    stepInput 127,1,-1314
    stepInput 93,1,667
    stepInput 279,1,669
    stepInput 307,1,-668
    stepInput 484,1,668
    stepInput 181,1,-668
    stepInput 23,1,673
    stepInput 1,0,-5,0,cName
    stepInput 72,16,0,0,spinCName
    stepInput 60,16,0,0,doneCName
    stepInput 1,1024
    stepInput 120,33,-676
    stepInput 161,33,-660
    stepInput 160,1,-33
    stepInput 543,1,32
    stepInput 191,1,-668
    stepInput 316,1,668
    stepInput 1,0
    stepInput 48,16,0,0,backName
    stepInput 316,1,1337
    stepInput 362,1,-668
    stepInput 74,1,666
    stepInput 210,1,-666
    stepInput 318,1,668
    stepInput 75,1,669
    stepInput 96,1,-670
    stepInput 1,0,1,0,aName
    stepInput 72,16,0,0,spinAName
    stepInput 60,16,0,0,doneAName
    stepInput 68,33,-1336
    stepInput 1,4096
    stepInput 455,0
    stepInput 1,4096
    stepInput 74,1,663
    stepInput 304,1,-663
    stepInput 210,1,-669
    stepInput 74,1,668
    stepInput 362,1,-668
    stepInput 316,1,668
    stepInput 1,0,0,0,exitName
    stepInput 65535,0,0,0,serviceRoute
; Reach and leave every hiding place in a single ordinary walk.
cover1Name db "cover1.bmp",0
cover2Name db "cover2.bmp",0
cover3Name db "cover3.bmp",0
cover4Name db "cover4.bmp",0
cover5Name db "cover5.bmp",0
cover6Name db "cover6.bmp",0
cover7Name db "cover7.bmp",0
cover8Name db "cover8.bmp",0
cover9Name db "cover9.bmp",0
cover10Name db "cover10.bmp",0
cover11Name db "cover11.bmp",0
align 4
insideRoute label dword
    stepInput 58,0,0,0,titleName
    stepInput 1,64
    stepInput 30,0,0,0,standName
    stepInput 72,1,0,-43,walkName
    stepInput 78,1,0,43,closeName
    stepInput 178,1
    stepInput 362,1,-668
    stepInput 74,1,667
    stepInput 121,1,-667
    stepInput 1,4096
    stepInput 52,0,0,0,cover1Name
    stepInput 1,4096
    stepInput 89,1,-1
    stepInput 25,1,-670
    stepInput 38,1,675
    stepInput 1,4096
    stepInput 52,0,0,0,cover4Name
    stepInput 1,4096
    stepInput 38,1,1332
    stepInput 225,1,-668
    stepInput 89,1,670
    stepInput 1,4096
    stepInput 52,0,0,0,cover2Name
    stepInput 1,4096
    stepInput 89,1,1335
    stepInput 170,1,669
    stepInput 38,1,-670
    stepInput 1,4096
    stepInput 52,0,0,0,cover5Name
    stepInput 1,4096
    stepInput 38,1,-1336
    stepInput 74,1
    stepInput 59,1,666
    stepInput 1,4096
    stepInput 642,0,0,0,cover3Name
    stepInput 1,4096
    stepInput 274,513,-671
    stepInput 157,513,-663
    stepInput 173,1,668
    stepInput 101,1,-129
    stepInput 165,1,129
    stepInput 102,1,130
    stepInput 314,1,-117
    stepInput 278,1,656
    stepInput 85,1,-670
    stepInput 120,1,671
    stepInput 1,4096
    stepInput 52,0,0,0,cover7Name
    stepInput 1,4096
    stepInput 250,1,1336
    stepInput 1,4096
    stepInput 320,0,0,0,cover6Name
    stepInput 1,4096
    stepInput 130,1,1328
    stepInput 93,1,676
    stepInput 279,1,669
    stepInput 170,1,-667
    stepInput 281,513,66
    stepInput 539,513,601
    stepInput 112,1,-668
    stepInput 1,4096
    stepInput 52,0,0,0,cover11Name
    stepInput 1,4096
    stepInput 137,1
    stepInput 1,4096
    stepInput 52,0,0,0,cover10Name
    stepInput 1,4096
    stepInput 119,1
    stepInput 67,1,667
    stepInput 123,1,670
    stepInput 1,4096
    stepInput 52,0,0,0,cover8Name
    stepInput 1,4096
    stepInput 129,1,-1
    stepInput 1,4096
    stepInput 52,0,0,0,cover9Name
    stepInput 1,4096
    ; Keep playing the same session through all nine areas and the ending.
    stepInput 116,1,-19
    stepInput 124,1,-647
    stepInput 181,1,-670
    stepInput 23,1,675
    stepInput 1,0,-7,0,cName
    stepInput 72,16,0,0,spinCName
    stepInput 60,16,0,0,doneCName
    stepInput 99,33,1158
    stepInput 1,4096
    stepInput 1520,0
    stepInput 65535,0,0,0,leaveNorth
lossRoute label dword
    stepInput 58,0,0,0,titleName
    stepInput 1,ENTER_KEY
    walkHall
    stepInput 5,MAP_KEY,-668,0,planName
    stepInput 179,1
    stepInput 1,0,668,0,scareName
    stepInput 1200,0,0,0,chaseName
    stepInput 600,0,0,0,lostName
    stepInput 1,RESTART_KEY,0,0,resetName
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
    .elseif mode == 'f' || mode == 'g'
        mov eax,offset finishRoute
        mov sampleOnly,1
    .elseif mode == 'i'
        mov hookRelay[8],offset visitRelay
        mov hookPower[8],offset visitPower
        mov hookFiles[8],offset visitFiles
        mov eax,offset insideRoute
        mov sampleOnly,1
    .elseif mode == 'a'
        mov eax,offset ambushRoute
        mov sampleOnly,1
    .elseif mode == 'k'
        mov eax,offset sprintRoute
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
    .elseif mode == 'o'
        mov eax,offset darkRoute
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
        .if word ptr [eax] == 65535
            mov eax,[eax+8]
        .endif
        movzx ecx,word ptr [eax]
        add edx,ecx
        add eax,INPUT_BYTES
    .endw
    mov routeTicks,edx
    .if mode == 'g'
        add routeTicks,13
    .endif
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
        .if word ptr [ecx] == 65535
            mov ecx,[ecx+8]
            mov route,ecx
        .endif
        movzx eax,word ptr [ecx]
        .if mode == 'g' && ecx == offset finishRoute
            add eax,13
        .endif
        mov entryTicks,eax
        movzx eax,word ptr [ecx+2]
        mov actions,eax
        movsx eax,word ptr [ecx+4]
        ; The same final queue can be walked on either side. Mirror only
        ; mouse deltas; the player still needs to reach and face the gate.
        .if ecx >= offset sideWalk && ecx < offset sideWalkEnd
            .if mode == 'j' || mode == 'r' || (mode == 'm' && (winCount & 1))
                neg eax
            .endif
        .endif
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

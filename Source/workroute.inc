; Shared route after the third valve. Only input and capture names.
officeName db "office.bmp",0
deskName db "desk.bmp",0
officeMapName db "office-map.bmp",0
redName db "red.bmp",0
washName db "wash.bmp",0
trayName db "tray.bmp",0
printName db "negative.bmp",0
mailName db "mail.bmp",0
issueName db "issue.bmp",0
tokenName db "token.bmp",0
serviceName db "service.bmp",0
clawName db "claw.bmp",0
relayMapName db "relay-map.bmp",0
relayName db "relay.bmp",0
chartRoomName db "chart-room.bmp",0
chartName db "chart.bmp",0
switchName db "switchboard.bmp",0
trapName db "trap.bmp",0
bridgeName db "bridge.bmp",0
westBellName db "west-bell.bmp",0
windName db "wind.bmp",0
eastBellName db "east-bell.bmp",0
listenName db "listen.bmp",0
northBellName db "north-bell.bmp",0
listenerName db "listener.bmp",0
operatorName db "operator.bmp",0
lobbyReturnName db "bath-hatch.bmp",0
wardName db "ward.bmp",0
wardMapName db "ward-map.bmp",0
patientName db "patient.bmp",0
exposureName db "exposure.bmp",0
cameraStandName db "stand-a.bmp",0
patientAName db "patient-a.bmp",0
mirrorPassName db "reflection.bmp",0
mirrorName db "mirror.bmp",0
wardEastName db "east.bmp",0
patientCName db "patient-c.bmp",0
annexeName db "annexe.bmp",0
patientNearName db "ward-close.bmp",0
engineName db "engine.bmp",0
motorPlanName db "engine-map.bmp",0
circuitName db "circuit.bmp",0
fuseName db "fuse.bmp",0
takeFuseName db "carrier.bmp",0
powerName db "motor.bmp",0
winderName db "charge.bmp",0
cageName db "cage.bmp",0
corridorName db "corridor.bmp",0
boilerName db "boiler.bmp",0
westLockerName db "west-locker.bmp",0
whiteName db "white.bmp",0
pumpName db "pump.bmp",0
shaftName db "shaft.bmp",0
reservoirName db "reservoir.bmp",0
waterMapName db "water-map.bmp",0
tideBoardName db "tide-board.bmp",0
tideName db "tide.bmp",0
breakerName db "breaker.bmp",0
freshName db "fresh.bmp",0
gripName db "grip.bmp",0
inlet0Name db "inlet0.bmp",0
wash0Name db "wash0.bmp",0
ford0Name db "ford0.bmp",0
inlet1Name db "inlet1.bmp",0
wash1Name db "wash1.bmp",0
ford1Name db "ford1.bmp",0
inlet2Name db "inlet2.bmp",0
wash2Name db "wash2.bmp",0
ford2Name db "ford2.bmp",0
inlet3Name db "inlet3.bmp",0
wash3Name db "wash3.bmp",0
ford3Name db "ford3.bmp",0
rescueName db "rescue.bmp",0
rescueMapName db "rescue-map.bmp",0
slingNoticeName db "sling-notice.bmp",0
towName db "tow.bmp",0
curtainName db "curtain.bmp",0
ropeName db "rope.bmp",0
shelfName db "shelf.bmp",0
drumName db "drum.bmp",0
tiedName db "tied.bmp",0
laneEdgeName db "lane.bmp",0
castName db "cast.bmp",0
flightName db "flight.bmp",0
pullName db "pull.bmp",0
hauledName db "hauled.bmp",0
faceNearName db "swimmer.bmp",0
braceletName db "bracelet.bmp",0
emptyRingName db "empty-ring.bmp",0
recordsName db "records.bmp",0
recordsMapName db "records-map.bmp",0
noticeCaseName db "notice-case.bmp",0
ledgerName db "ledger.bmp",0
pressName db "press.bmp",0
placedName db "placed.bmp",0
redMatName db "red-mat.bmp",0
lureName db "lure.bmp",0
advanceName db "advance.bmp",0
imprintName db "imprint.bmp",0
footprintName db "footprint.bmp",0
fileHideName db "file-hide.bmp",0
trayEastName db "tray-east.bmp",0
evidenceName db "evidence.bmp",0
corridorWestName db "corridor-west.bmp",0
cashHallName db "cash-hall.bmp",0
tillMapName db "till-map.bmp",0
lastGuestName db "last-guest.bmp",0
punchName db "punch.bmp",0
dialFaceName db "dial-face.bmp",0
dialName db "dial.bmp",0
clockName db "clock.bmp",0
divideName db "divide.bmp",0
queueName db "queue.bmp",0
lastScareName db "final-grip.bmp",0
viewerName db "viewer.bmp",0
cutName db "cut.bmp",0
watchName db "watch.bmp",0
developedName db "developed.bmp",0
checkpointName db "checkpoint.bmp",0
coinName db "coin.bmp",0
align 4
serviceRoute label dword
    stepInput 1,16,0,0,officeName
    stepInput 1,2048
    stepInput 134,1,0,0,deskName
    stepInput 1,256,0,0,officeMapName
    stepInput 315,1,-668,0,redName
    stepInput 274,1,668
    stepInput 104,1,-669
    stepInput 137,1,668,0,washName
    stepInput 1,0,1
    stepInput 1,2048,0,0,trayName
    stepInput 1,16,0,0,printName
    stepInput 1,2048
    stepInput 145,1,1336
    stepInput 98,1,-667
    stepInput 263,1,667
    stepInput 455,1,-668
    stepInput 268,1,-668
    stepInput 153,1,668
    stepInput 137,1,668
    stepInput 197,1,-667
    stepInput 296,1,-669,0,mailName
    stepInput 279,1,0,0,issueName
    stepInput 142,1,-667
    stepInput 249,1,666,0,tokenName
    stepInput 1,0,1
    stepInput 1,16
    stepInput 23,1,1336,0,clawName
    stepInput 226,1
    stepInput 447,1,669
    stepInput 217,1,669
    stepInput 337,1,-669
    stepInput 60,1,669,0,serviceName
    stepInput 1,0
    stepInput 1,16,0,0,operatorName
    stepInput 1,256,0,0,relayMapName
    stepInput 111,1,0,0,relayName
    stepInput 441,1,-668,0,chartRoomName
    stepInput 62,1,667,0,chartName
    stepInput 1,0,1
    stepInput 1,16,0,0,switchName
    stepInput 54,1,1104
    stepInput 249,1,-440
    stepInput 219,1,-665
    stepInput 280,1,-645
    stepInput 256,1,647,0,trapName
hookRelay label dword
    stepInput 65535,0,0,0,resumeRelay
resumeRelay label dword
    stepInput 251,1,82,0,bridgeName
    stepInput 105,1,-532
    stepInput 148,1,449,0,westBellName
    stepInput 1,0
    stepInput 1,1024,0,0,windName
    stepInput 1,2048
    stepInput 68,1,-1337
    stepInput 275,1,-668
    stepInput 455,1,-1
    stepInput 253,1,264
    stepInput 234,1,406
    stepInput 103,1,-488
    stepInput 269,1,487
    stepInput 335,1,668
    stepInput 140,1,-667
    stepInput 259,1,-669
    stepInput 86,1,670
    stepInput 1,0,-2
    stepInput 1,1024,0,0,eastBellName
    stepInput 86,1,-1337
    stepInput 261,1,-668
    stepInput 158,1,668
    stepInput 446,513
    stepInput 121,513,-47
    stepInput 1,4096
    stepInput 80,0,0,0,listenName
    stepInput 1,4096
    stepInput 23,1,924
    stepInput 220,1,-221
    stepInput 32,1,-473
    stepInput 153,1,-183
    stepInput 196,1,-165
    stepInput 329,1,-497
    stepInput 99,1,664
    stepInput 1,0,-2
    stepInput 1,1024,0,0,northBellName
    stepInput 1,2048,1148,0,listenerName
    stepInput 57,1,189
    stepInput 441,1,626
    stepInput 219,1,-621
    stepInput 369,1,26
    stepInput 311,1,-699
    stepInput 387,1,-668,0,lobbyReturnName
    stepInput 1,0,-1
    stepInput 1,16,0,0,wardName
    stepInput 1,256,0,0,wardMapName
    stepInput 141,1,0,0,patientName
    stepInput 1,0
    stepInput 1,16,0,0,exposureName
    stepInput 157,1,-919
    stepInput 326,1,272
    stepInput 344,1,638,0,cameraStandName
    stepInput 90,1,11
    stepInput 1,0,1299,0,patientAName
    stepInput 1,0
    stepInput 1,16
    stepInput 589,1,-1301,0,mirrorPassName
    stepInput 30,1
    stepInput 1,0,0,0,mirrorName
    stepInput 1,0
    stepInput 1,16
    stepInput 131,1,-1337
    stepInput 328,1,-718
    stepInput 295,1,42
    stepInput 298,1,41
    stepInput 262,1,635,0,wardEastName
    stepInput 635,1
    stepInput 1,0,1336,0,patientCName
    stepInput 1,0
    stepInput 1,16
    stepInput 91,1,-663
    stepInput 325,1,668
    stepInput 197,1,-673,0,annexeName
    stepInput 247,1,673
    stepInput 135,1,-108
    stepInput 1,0,-1318,0,patientNearName
    stepInput 1,0,-1252
    stepInput 1,16,0,0,engineName
    stepInput 1,256,0,0,motorPlanName
    stepInput 141,1
    stepInput 1,0
    stepInput 1,16,0,0,circuitName
hookPower label dword
    stepInput 65535,0,0,0,resumePower
resumePower label dword
    stepInput 433,1,-691
    stepInput 309,1,683,0,fuseName
    stepInput 1,0,8
    stepInput 1,16,0,0,takeFuseName
    stepInput 1,2048
    stepInput 302,1,1332
    stepInput 848,1,-663
    stepInput 182,1,-655
    stepInput 1,0,-14
    stepInput 1,16,0,0,powerName
    stepInput 81,1,-670
    stepInput 262,1,671
    stepInput 1,0,227,0,winderName
    stepInput 1,1024
    stepInput 121,33,-897
    stepInput 39,33,563
    stepInput 1,4096
    stepInput 180,0,0,0,cageName
    stepInput 1,4096
    stepInput 47,1,-1246
    stepInput 1,0,684,0,corridorName
    stepInput 274,1
    stepInput 203,1,-30
    stepInput 1,2048,360,0,boilerName
    stepInput 228,1,355,0,westLockerName
    stepInput 59,1,-687
    stepInput 123,1,670
    stepInput 184,1,-127
    stepInput 1,0,127,0,whiteName
    stepInput 1,0
    stepInput 1,16
    stepInput 1,2048
    stepInput 95,1,1300
    stepInput 89,1,-552
    stepInput 707,1,-80
    stepInput 126,1,-455
    stepInput 1,0,-213
    stepInput 1,16,0,0,pumpName
    stepInput 140,1,-1080
    stepInput 397,1,-257
    stepInput 467,1,668
    stepInput 274,1,671
    stepInput 1,2048,-2,0,shaftName
    stepInput 1,0
    stepInput 1,16,0,0,reservoirName
    stepInput 1,256,0,0,waterMapName
    stepInput 114,1,0,0,tideBoardName
    stepInput 1,0
    stepInput 1,16,0,0,tideName
    stepInput 1,2048
    stepInput 427,1,-660
    stepInput 1,0,660,-115,inlet0Name
    stepInput 88,0,0,0,breakerName
    stepInput 62,0,0,0,freshName
    stepInput 62,33,-2,0,wash0Name
    stepInput 1,0,2,115
    stepInput 80,33,0,0,ford0Name
    stepInput 800,1,666
    stepInput 1,0,-666,-115,inlet1Name
    stepInput 1,0,0,-169,gripName
    stepInput 1,0,0,169
    stepInput 98,0
    stepInput 63,33,0,0,wash1Name
    stepInput 1,0,0,115
    stepInput 80,33,0,0,ford1Name
    stepInput 699,1,-666
    stepInput 1,0,666,-115,inlet2Name
    stepInput 200,0
    stepInput 63,33,2,0,wash2Name
    stepInput 1,0,-2,115
    stepInput 79,33,0,0,ford2Name
    stepInput 712,1,665
    stepInput 1,0,-665,-115,inlet3Name
    stepInput 188,0
    stepInput 62,33,1,0,wash3Name
    stepInput 1,0,-1,115
    stepInput 80,33,0,0,ford3Name
    stepInput 1,2048
    stepInput 789,1,-663
    stepInput 45,1,662
    stepInput 1,0,1
    stepInput 1,16,0,0,rescueName
    stepInput 1,256,0,0,rescueMapName
    stepInput 319,1,-487
    stepInput 1,0,487,0,slingNoticeName
    stepInput 1,0
    stepInput 1,16,0,0,towName
    stepInput 85,1,-671
    stepInput 184,1,671
    stepInput 1,0,-468,0,curtainName
    stepInput 109,1,468
    stepInput 177,1,-527
    stepInput 219,1,528
    stepInput 199,1,180
    stepInput 1,0,-181,-72,ropeName
    stepInput 1,0
    stepInput 1,16,0,0,shelfName
    stepInput 1,0,0,72
    stepInput 199,1,-1155
    stepInput 219,1,-182
    stepInput 177,1,-527
    stepInput 318,1,527
    stepInput 770,1,-668
    stepInput 673,1,-626
    stepInput 1,0,-43,-110,drumName
    stepInput 1,0
    stepInput 1,16,0,0,tiedName
    stepInput 1,0,0,110
    stepInput 117,1,-913
    stepInput 340,1,-403
    stepInput 348,1,645
    stepInput 60,1,673
    stepInput 1,0,-2,-137,laneEdgeName
    stepInput 1,0
    stepInput 1,16,0,0,castName
    stepInput 18,2,0,0,flightName
    stepInput 156,2,0,0,pullName
    stepInput 121,2,0,0,hauledName
    stepInput 1,0,0,137
    stepInput 295,1
    stepInput 1,0,0,-218,faceNearName
    stepInput 1,0
    stepInput 1,16
    stepInput 23,0,0,0,braceletName
    stepInput 35,0,0,0,emptyRingName
    stepInput 1,0,0,218
    stepInput 361,1,711
    stepInput 608,1,-708
    stepInput 104,1,-88
    stepInput 1,0,85
    stepInput 1,16,0,0,recordsName
    stepInput 1,256,0,0,recordsMapName
    stepInput 75,1
    stepInput 422,1,-663
    stepInput 142,1,663
    stepInput 1,0,0,0,noticeCaseName
    stepInput 1,0
    stepInput 1,16,0,0,ledgerName
    stepInput 129,1,1337
    stepInput 422,1,-668
    stepInput 283,1,-669
    stepInput 131,1,-487
    stepInput 1,0,487,-62,pressName
hookFiles label dword
    stepInput 65535,0,0,0,resumeFiles
resumeFiles label dword
    stepInput 1,0
    stepInput 1,16,0,0,placedName
    stepInput 1,0,0,62
    stepInput 119,1,678
    stepInput 1,0,-678,-61,redMatName
    stepInput 1,0
    stepInput 1,1024,0,0,lureName
    stepInput 247,0,0,0,advanceName
    stepInput 27,0,0,0,imprintName
    stepInput 11,0,0,0,footprintName
    stepInput 1,2048,0,61
    stepInput 192,33,695
    stepInput 77,33,-161
    stepInput 1,4096
    stepInput 147,0,0,0,fileHideName
    stepInput 1,4096
    stepInput 52,1,260
    stepInput 175,1,-754
    stepInput 154,1,-85
    stepInput 1,0,45,-158,trayEastName
    stepInput 1,0
    stepInput 1,16,0,0,evidenceName
    stepInput 1,0,0,158
    stepInput 155,1,-721
    stepInput 237,1,712
    stepInput 141,1,-638
    stepInput 1,1024,-34,0,corridorWestName
    stepInput 83,33,664
    stepInput 215,33,-649
    stepInput 243,33,-29
    stepInput 1,2048
    stepInput 1,0,695
    stepInput 1,16,0,0,cashHallName
    stepInput 1,256,0,0,tillMapName
    stepInput 137,1,0,0,lastGuestName
    stepInput 1,0
    stepInput 1,16,0,0,punchName
    stepInput 159,1,-678
    stepInput 205,1,678
    stepInput 173,1,494
    stepInput 69,1,-492
    stepInput 1,0,-2,0,dialFaceName
    stepInput 1,0,170,-15,dialName
    stepInput 1,16,0,0,clockName
    stepInput 1,0,-170,15
sideWalk label dword
    stepInput 403,1,-688
    stepInput 1,0,688,0,divideName
    stepInput 181,1
    stepInput 221,1,669
    stepInput 178,1,-669,0,queueName
    stepInput 182,1,630
    stepInput 1,0,-630,0,viewerName
    stepInput 1,16,0,0,cutName
    stepInput 1,17
    stepInput 1,16
    stepInput 1,17
    stepInput 1,16
    stepInput 1,24
    stepInput 1,16
    stepInput 1,18
    stepInput 1,16
    stepInput 1,18
    stepInput 1,16
    stepInput 1,18
    stepInput 1,16
    stepInput 1,24
    stepInput 1,16
    stepInput 1,17
    stepInput 1,16
    stepInput 1,17
    stepInput 1,16
    stepInput 1,17
    stepInput 1,16
    stepInput 1,24
    stepInput 1,16
    stepInput 1,18
    stepInput 1,16
    stepInput 1,18
    stepInput 1,16
    stepInput 1,16,0,0,watchName
    stepInput 1,0,0,0,developedName
    stepInput 433,1,-684
    stepInput 1,0,16,0,checkpointName
    stepInput 279,1,651
    stepInput 1,0,17,0,coinName
    stepInput 1,0
sideWalkEnd label dword
    stepInput 73,16,0,0,escapeName
    stepInput 1,128,0,0,resetName
    dd 0

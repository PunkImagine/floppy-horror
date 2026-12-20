; Contextual sounds. Each is built from struck modes, filtered turbulence
; and gliding partials, sharing the same stereo reverb as the room.
.data?
guardStride dd ?
rattleTick dd ?
stepTally dd ?
warningAge dd ?
doorEcho dd ?
.data
lostAttack dd 0
.code
ValveSounds proc
    .if crank && (actions & USE_KEY)
        .if crank == 1
            invoke Strike,214,99,6078,16,417,2,SINE,0
            invoke Strike,371,202,3139,-26,901,15,SINE,0
            invoke Strike,703,1002,12147,2,3120,142,SCRAPE,63
            invoke Strike,251,318,3481,-42,2260,132,PULSE,0
        .endif
        mov eax,crank
        and eax,15
        .if eax == 9
            invoke Strike,690,222,4290,-4,115,0,SINE,0
            invoke Strike,8,7,15210,13,163,1,HISS,475
        .endif
    .endif
    .if gateFlash == 50
        invoke Strike,142,36,10100,0,729,1,SINE,0
        invoke Strike,135,118,5100,-54,1641,4,SINE,0
        invoke Strike,0,0,32861,18,4034,29,HISS,309
        invoke Strike,0,0,19340,-27,2664,71,HISS,102
        .if valveCount == 3
            invoke Strike,987,987,4264,-22,2780,4,SINE,0
            invoke Strike,1481,1480,1935,27,3437,2,SINE,0
        .endif
    .endif
    ret
ValveSounds endp

Whistle proc
    invoke Strike,1660,2023,5041,-9,1311,20,SINE,0
    invoke Strike,1708,1980,3362,7,1215,38,SINE,0
    invoke Strike,3140,4141,1530,18,1003,23,SINE,0
    invoke Strike,2371,2622,13607,2,1227,25,SCRAPE,92
    invoke Strike,8,9,11940,-6,701,13,HISS,297
    ret
Whistle endp

GuardSounds proc
    .if hunterState
        cvtss2si eax,hunter
        cvtss2si edx,hunter[4]
        invoke Locate,eax,edx
        .if !hunterSeen
            shr earGain,1
        .endif
        imul eax,earGain,55
        invoke Drone,21,1664,eax,earPan,SCRAPE,65
        imul eax,earGain,11
        invoke Drone,22,824,eax,earPan,SINE,0
        .if hunterAge == 1
            invoke Strike,67,23,8200,-33,2698,9,SINE,0
            invoke Strike,124,39,4910,47,3183,29,PULSE,0
            invoke Strike,11,0,28414,-15,1577,21,HISS,229
            invoke Strike,2410,1436,1713,53,2327,142,SINE,0
        .endif
        .if stunned == 223
            spatialStrike 478,101,10339,2780,26,SCRAPE,121
            spatialStrike 415,108,3288,1960,18,PULSE
            spatialStrike 726,210,4654,1516,38,SINE
        .endif
        .if guardStride
            dec guardStride
        .elseif !stunned && hunterAge > 59
            spatialStrike 123,48,7467,555,4
            spatialStrike 53,32,5340,647,12
            spatialStrike 621,143,15660,427,3,HISS,268
            spatialStrike 978,422,14680,645,33,SCRAPE,201
            mov guardStride,23
            .if hunterState != 2 && !hunterAlert
                mov guardStride,41
            .endif
        .endif
    .else
        invoke Drone,21,1,0,0,SINE,0
        invoke Drone,22,1,0,0,SINE,0
    .endif
    ret
GuardSounds endp

FrightSounds proc
    .if frightVoice == 1
        ; Two beating, falling cries above a short intake of water.
        invoke Strike,2142,385,3321,12,828,9,SINE,0
        invoke Strike,2119,403,3914,-12,937,32,SINE,0
        invoke Strike,389,60,7800,0,1312,77,PULSE,0
        invoke Strike,751,137,28407,0,726,16,SCRAPE,259
        invoke Strike,5,0,25364,37,2406,234,HISS,91
    .elseif frightVoice == 2
        ; The cascade of nail taps crosses the stereo field.
        imul eax,frightSide,68
        invoke Strike,1131,967,4197,eax,301,7,SINE,0
        imul eax,frightSide,57
        invoke Strike,311,1380,22555,eax,481,0,SCRAPE,137
        invoke Strike,136,38,15191,0,731,54,SINE,0
        imul eax,frightSide,-53
        invoke Strike,753,309,16453,eax,1293,86,SCRAPE,389
        imul eax,frightSide,-71
        invoke Strike,1389,718,4576,eax,821,153,SINE,0
    .else
        invoke Strike,87,27,17805,7,2172,12,SINE,0
        invoke Strike,275,22,10170,-6,1116,56,PULSE,0
        invoke Strike,319,41,5882,20,1862,149,PULSE,0
        invoke Strike,926,127,33952,-4,1167,6,SCRAPE,156
        invoke Strike,0,0,21541,-36,2082,34,HISS,311
    .endif
    mov frightVoice,0
    ret
FrightSounds endp

StorySounds proc
    .if doorEcho
        dec doorEcho
    .endif
    .if doorSound && !doorEcho
        mov doorEcho,8
        .if coverDoor <= 3
            invoke Strike,105,73,9205,18,390,2,SINE,0
            invoke Strike,484,255,6204,-6,706,1,SCRAPE,216
            .if doorSound == 1
                invoke Strike,1106,508,2791,28,185,3,SINE,0
            .endif
        .elseif coverDoor <= 7
            invoke Strike,0,0,14840,-43,603,31,HISS,437
            invoke Strike,1821,1498,3875,18,333,35,SINE,0
            invoke Strike,226,503,10775,63,420,53,SCRAPE,223
        .else
            invoke Strike,187,172,8690,33,1609,7,SINE,0
            invoke Strike,307,244,3694,-43,1131,28,SINE,0
            invoke Strike,86,59,20151,5,402,17,SCRAPE,63
        .endif
    .endif
    mov doorSound,0
    .if menuSound
        mov menuSound,0
        invoke Strike,352,208,4402,-13,82,1,SINE,0
        invoke Strike,1150,551,4125,6,47,1,SCRAPE,265
    .endif
    .if gameState == IN_BATHS
        .if frightVoice
            call FrightSounds
        .endif
        .if startChime
            mov startChime,0
            invoke Strike,118,56,6350,2,1351,4,SINE,0
            invoke Strike,1664,1651,1536,45,1776,5,SINE,0
        .endif
        .if whistleSound
            call Whistle
            mov whistleSound,0
        .endif
        .if area == 5
            .if waveAge == 111 || waveAge == 149
                invoke Strike,537,478,4800,-7,483,15,SINE,0
                invoke Strike,1103,954,3126,11,522,6,SINE,0
            .elseif waveAge == 220
                invoke Strike,86,44,9960,0,2340,107,SINE,0
                invoke Strike,0,0,17570,16,1956,290,HISS,827
                invoke Strike,0,0,16541,-29,1635,204,HISS,163
            .elseif waveAge == 1
                invoke Strike,916,740,3860,13,580,11,SINE,0
            .endif
        .endif
        .if shutter
            mov shutter,0
            invoke Strike,214,80,25411,0,461,2,HISS,733
            invoke Strike,123,30,12541,0,823,4,SCRAPE,53
            invoke Strike,2271,2381,4122,-9,967,10,SINE,0
            invoke Strike,131,63,5802,17,534,48,SINE,0
        .endif
        .if hornTone
            .if hornTone == 4
                invoke Strike,127,81,7506,11,1012,28,PULSE,0
                invoke Strike,181,64,6821,-11,630,31,SCRAPE,103
            .else
                imul eax,hornTone,103
                add eax,157
                invoke Strike,eax,eax,13862,0,1968,42,SINE,0
                imul eax,hornTone,206
                add eax,314
                invoke Strike,eax,eax,6568,4,1254,149,SINE,0
                invoke Strike,131,84,9250,-17,652,17,SCRAPE,103
            .endif
            mov hornTone,0
        .endif
        call ValveSounds
        call GuardSounds
    .else
        invoke Drone,21,1,0,0,SINE,0
        invoke Drone,22,1,0,0,SINE,0
    .endif
    .if gameState == CAUGHT && !sceneTicks
        invoke Strike,74,7,21332,-13,3410,1,SINE,0
        invoke Strike,141,25,9770,11,3764,2,PULSE,0
        invoke Strike,477,51,35307,24,2350,8,SCRAPE,327
        invoke Strike,1355,221,5432,-36,1225,7,SINE,0
        invoke Strike,1422,312,4041,31,1512,12,SINE,0
        invoke Strike,5,0,33442,-20,1780,21,HISS,247
    .elseif gameState == ESCAPED
        .if exitChime
            mov exitChime,0
            .if nightShift
                invoke Strike,90,31,15800,5,3200,32,SCRAPE,417
                invoke Strike,418,174,9000,21,2201,103,PULSE,0
                invoke Strike,0,0,18664,58,1970,24,HISS,191
                ret
            .endif
            invoke Strike,0,0,27160,-16,924,5,HISS,279
            invoke Strike,238,107,4411,26,915,1,SINE,0
            invoke Strike,136,135,3395,-19,6031,319,SINE,0
            invoke Strike,204,205,2563,41,6655,651,SINE,0
            invoke Strike,269,270,2386,16,8383,973,SINE,0
        .elseif sceneTicks == 66 && nightShift
            call Whistle
        .elseif sceneTicks == 157
            invoke Strike,1758,1973,1401,-68,1922,110,SINE,0
            invoke Strike,1790,1939,1088,51,2120,120,SINE,0
        .endif
    .endif
    ret
StorySounds endp

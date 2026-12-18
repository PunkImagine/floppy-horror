; Extra escape orders in the continuous test. Each follows a restart
; with one live tick already elapsed. These are inputs, not positions.

routeABC label dword
    stepInput 29,0
    stepInput 204,RUN_KEY or 1
    stepInput 1,1
    stepInput 86,RUN_KEY or 1,-668
    stepInput 224,1
    stepInput 76,1,666
    stepInput 210,1,-666
    stepInput 318,1,668
    stepInput 75,1,666
    stepInput 93,1,-668
    ; Open valve A.
    stepInput 72,USE_KEY,2
    stepInput 60,USE_KEY
    stepInput 57,RUN_KEY or 1,1336
    stepInput 2,1
    stepInput 46,RUN_KEY or 1,672
    stepInput 1,1
    stepInput 187,RUN_KEY or 1,-671
    stepInput 19,1
    stepInput 210,1,-669
    stepInput 77,1,668
    stepInput 362,1,-668
    stepInput 372,1
    stepInput 66,1,-667
    stepInput 112,1,668
    stepInput 111,1,-669
    stepInput 93,1,667
    ; Open valve B.
    stepInput 72,USE_KEY,1
    stepInput 60,USE_KEY
    stepInput 62,RUN_KEY or 1,-1336
    stepInput 1,1
    stepInput 174,RUN_KEY or 1,669
    stepInput 54,RUN_KEY or 1,-669
    stepInput 221,1
    stepInput 484,1,668
    stepInput 180,1,-668
    stepInput 23,1,665
    ; Open valve C.
    stepInput 72,USE_KEY,3
    stepInput 60,USE_KEY
    stepInput 14,RUN_KEY or 1,-1337
    stepInput 114,RUN_KEY or 1,668
    stepInput 1,1
    stepInput 162,RUN_KEY or 1,-668
    stepInput 682,1
    stepInput 1,WHISTLE_KEY
    stepInput 194,1,-669
    ; Face the exit.
    stepInput 316,1,669
    stepInput 73,USE_KEY
    stepInput 3,RESTART_KEY
    dd 0

routeACB label dword
    stepInput 29,0
    stepInput 204,RUN_KEY or 1
    stepInput 1,1
    stepInput 86,RUN_KEY or 1,-668
    stepInput 224,1
    stepInput 76,1,666
    stepInput 210,1,-666
    stepInput 318,1,668
    stepInput 75,1,666
    stepInput 93,1,-668
    ; Open valve A.
    stepInput 72,USE_KEY,2
    stepInput 60,USE_KEY
    stepInput 59,RUN_KEY or 1,1336
    stepInput 1,1
    stepInput 85,RUN_KEY or 1,-667
    stepInput 1,WHISTLE_KEY
    stepInput 40,RUN_KEY or 1,-666
    stepInput 1,1
    stepInput 103,RUN_KEY or 1,665
    stepInput 1,1
    stepInput 3,RUN_KEY or 1,-668
    stepInput 479,1
    stepInput 113,RUN_KEY or 1,669
    stepInput 3,1
    stepInput 23,1,-666
    ; Open valve C.
    stepInput 72,USE_KEY,-3
    stepInput 60,USE_KEY
    stepInput 14,RUN_KEY or 1,-1337
    stepInput 1,1
    stepInput 112,RUN_KEY or 1,-669
    stepInput 1,1
    stepInput 92,RUN_KEY or 1,669
    stepInput 337,1
    stepInput 72,RUN_KEY or 1,-669
    stepInput 191,1
    stepInput 50,RUN_KEY or 1,669
    stepInput 199,1
    stepInput 1,WHISTLE_KEY
    stepInput 100,1,-667
    ; Open valve B.
    stepInput 72,USE_KEY,-1
    stepInput 60,USE_KEY
    stepInput 57,RUN_KEY or 1,1336
    stepInput 1,1
    stepInput 69,RUN_KEY or 1,-667
    stepInput 1,1
    stepInput 69,RUN_KEY or 1,669
    stepInput 2,1
    stepInput 41,RUN_KEY or 1,-673
    stepInput 54,RUN_KEY or 1,671
    stepInput 286,1
    stepInput 153,RUN_KEY or 1,-668
    ; Face the exit.
    stepInput 70,1
    stepInput 73,USE_KEY
    stepInput 3,RESTART_KEY
    dd 0

routeCAB label dword
    stepInput 29,0
    stepInput 204,RUN_KEY or 1
    stepInput 1,1
    stepInput 86,RUN_KEY or 1,668
    stepInput 37,1
    stepInput 941,1,-668
    stepInput 185,1,-669
    stepInput 23,1,664
    ; Open valve C.
    stepInput 72,USE_KEY,5
    stepInput 60,USE_KEY
    stepInput 14,RUN_KEY or 1,1336
    stepInput 135,RUN_KEY or 1,668
    stepInput 1,1
    stepInput 77,RUN_KEY or 1,-666
    stepInput 1,WHISTLE_KEY
    stepInput 64,RUN_KEY or 1,-1
    stepInput 131,1
    stepInput 34,1,-672
    stepInput 127,1,672
    stepInput 103,RUN_KEY or 1,669
    stepInput 2,1
    stepInput 26,RUN_KEY or 1,-672
    stepInput 23,1
    stepInput 38,RUN_KEY or 1,670
    stepInput 57,1
    stepInput 29,RUN_KEY or 1,509
    stepInput 45,1
    ; Open valve A.
    stepInput 72,USE_KEY,161
    stepInput 60,USE_KEY
    stepInput 63,RUN_KEY or 1,-1071
    stepInput 1,1
    stepInput 27,RUN_KEY or 1,-266
    stepInput 275,1
    stepInput 131,RUN_KEY or 1,-668
    stepInput 1,WHISTLE_KEY
    stepInput 8,RUN_KEY or 1,667
    stepInput 63,1
    stepInput 31,RUN_KEY or 1,-667
    stepInput 313,1
    stepInput 156,RUN_KEY or 1,-1
    stepInput 122,1
    stepInput 66,1,-671
    stepInput 112,1,671
    stepInput 111,1,-668
    stepInput 93,1,668
    ; Open valve B.
    stepInput 72,USE_KEY
    stepInput 60,USE_KEY
    stepInput 57,RUN_KEY or 1,-1336
    stepInput 2,1
    stepInput 1,WHISTLE_KEY
    stepInput 69,RUN_KEY or 1,-670
    stepInput 1,1
    stepInput 69,RUN_KEY or 1,671
    stepInput 1,1
    stepInput 41,RUN_KEY or 1,-668
    stepInput 54,RUN_KEY or 1,666
    stepInput 286,1
    stepInput 153,RUN_KEY or 1,-668
    ; Face the exit.
    stepInput 71,1
    stepInput 73,USE_KEY
    stepInput 3,RESTART_KEY
    dd 0

routeCBA label dword
    stepInput 29,0
    stepInput 204,RUN_KEY or 1
    stepInput 1,1
    stepInput 86,RUN_KEY or 1,-668
    stepInput 56,1
    stepInput 941,1,668
    stepInput 183,1,669
    stepInput 23,1,-661
    ; Open valve C.
    stepInput 72,USE_KEY,-8
    stepInput 60,USE_KEY
    stepInput 14,RUN_KEY or 1,-1337
    stepInput 112,RUN_KEY or 1,-667
    stepInput 1,1
    stepInput 164,RUN_KEY or 1,667
    stepInput 221,1
    stepInput 307,1,-668
    stepInput 279,1,669
    stepInput 1,WHISTLE_KEY
    stepInput 100,1,-668
    ; Open valve B.
    stepInput 72,USE_KEY,-1
    stepInput 60,USE_KEY
    stepInput 57,RUN_KEY or 1,1336
    stepInput 1,1
    stepInput 69,RUN_KEY or 1,-667
    stepInput 1,1
    stepInput 69,RUN_KEY or 1,669
    stepInput 2,1
    stepInput 41,RUN_KEY or 1,-673
    stepInput 54,RUN_KEY or 1,671
    stepInput 285,1
    stepInput 363,1
    stepInput 47,RUN_KEY or 1,671
    stepInput 2,1
    stepInput 103,RUN_KEY or 1,-671
    stepInput 45,1
    stepInput 1,WHISTLE_KEY
    stepInput 318,1,669
    stepInput 75,1,666
    stepInput 93,1,-667
    ; Open valve A.
    stepInput 72,USE_KEY,1
    stepInput 60,USE_KEY
    stepInput 59,RUN_KEY or 1,-1336
    stepInput 1,1
    stepInput 85,RUN_KEY or 1,-669
    stepInput 1,1
    stepInput 40,RUN_KEY or 1,-671
    stepInput 1,1
    stepInput 103,RUN_KEY or 1,671
    stepInput 1,1
    stepInput 3,RUN_KEY or 1,668
    stepInput 453,1
    stepInput 121,RUN_KEY or 1,-669
    stepInput 1,1
    stepInput 111,RUN_KEY or 1,670
    ; Face the exit.
    stepInput 138,1
    stepInput 73,USE_KEY,-1
    stepInput 3,RESTART_KEY
    dd 0

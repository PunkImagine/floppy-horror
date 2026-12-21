; Extra input intervals used only by the continuous interiors inspection.
; Walk back along the same vectors. Every key edge goes through UpdateWorld.
r3Name db "relay-3.bmp",0
r1Name db "relay-1.bmp",0
e1Name db "machine-1.bmp",0
e3Name db "machine-3.bmp",0
f1Name db "file-1.bmp",0
f3Name db "file-3.bmp",0

visitRelay label dword
    stepInput 175,1,-153
    stepInput 1,4096
    stepInput 68,0,0,0,r3Name
    stepInput 1,4096
    stepInput 112,1,831
    stepInput 347,1,-677
    stepInput 74,1,667
    stepInput 1,4096
    stepInput 68,0,0,0,r1Name
    stepInput 1,4096
    stepInput 74,2
    stepInput 347,2,-667
    stepInput 112,2,677
    stepInput 175,2,-831
    stepInput 1,2048,153
    stepInput 65535,0,0,0,resumeRelay

visitPower label dword
    stepInput 545,1,-651
    stepInput 1,4096
    stepInput 68,0,0,0,e1Name
    stepInput 1,4096
    stepInput 195,1,1302
    stepInput 401,1,-649
    stepInput 223,1,8
    stepInput 1,4096
    stepInput 68,0,0,0,e3Name
    stepInput 1,4096
    stepInput 223,2
    stepInput 401,2,-8
    stepInput 195,2,649
    stepInput 545,2,-1302
    stepInput 1,2048,651
    stepInput 65535,0,0,0,resumePower

visitFiles label dword
    stepInput 367,1,-626
    stepInput 1,4096
    stepInput 68,0,0,0,f1Name
    stepInput 1,4096
    stepInput 47,1,-39
    stepInput 165,1,666
    stepInput 151,1,666
    stepInput 262,1,-653
    stepInput 1,4096
    stepInput 68,0,0,0,f3Name
    stepInput 1,4096
    stepInput 262,2
    stepInput 151,2,653
    stepInput 165,2,-666
    stepInput 47,2,-666
    stepInput 367,2,39
    stepInput 1,2048,626
    stepInput 65535,0,0,0,resumeFiles

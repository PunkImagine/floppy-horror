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
    stepInput 73,16,0,0,escapeName
    stepInput 1,128,0,0,resetName
    dd 0

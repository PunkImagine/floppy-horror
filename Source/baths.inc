include fixtures.inc
include lobby.inc
.code
MakeBaths proc
    call Lobby
    slab -900,840,900,3040,688
    wall -900,3040,900,3080,688
    wall -940,840,-900,3040,688
    wall 900,840,940,3040,688
    wall -900,800,-320,840,688
    wall 320,800,900,840,688
    lamp 0,1170,300,800,365,128,56
    ret
MakeBaths endp

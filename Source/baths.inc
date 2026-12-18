; South vestibule, looking north.
.code
MakeBaths proc
    invoke Quad,-320,-100,0,640,0,0,0,1200,0,T_FLOOR
    invoke Quad,-320,1100,360,640,0,0,0,-1200,0,T_PLASTER
    invoke MakeBox,-350,-100,0,-320,1100,360,T_TILE,3
    invoke MakeBox,320,-100,0,350,1100,360,T_TILE,3
    invoke MakeBox,-320,-130,0,320,-100,360,T_TILE,3
    invoke MakeBox,-320,1100,0,320,1130,360,T_TILE,3
    invoke MakeBox,-320,560,0,-90,590,360,T_TILE,3
    invoke MakeBox,90,560,0,320,590,360,T_TILE,3
    invoke MakeBox,-90,560,222,90,590,360,T_TILE,2
    invoke MakeBox,-180,300,0,-120,360,320,T_RUST,3
    invoke MakeBox,-110,200,346,110,220,350,T_LAMP,0
    invoke AddLamp,0,210,338,620,130,220,220,20
    invoke AddLamp,80,900,240,480,255,90,40,20
    ret
MakeBaths endp

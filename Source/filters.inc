; Filtration plant, north of the two emergency routes.
.code
Vessel proc px:sdword,py:sdword
    invoke Mount,px,py,0
    brick -99,-99,0,99,99,389,-1,3
    ; Cover the curved sides, foot and protruding gauge with two cross bars.
    brick -127,-62,0,127,62,356,-1,SOLID
    brick -62,-127,0,62,127,356,-1,SOLID
    pipe 0,0,0,0,0,36,128,T_BLACK,12
    invoke Tube,0,0,36,0,0,64,126,113,12,T_RUST
    pipe 0,0,64,0,0,356,113,T_ENAMEL,16
    pipe 0,0,101,0,0,113,118,T_STRIPE,16
    pipe 0,0,285,0,0,300,118,T_RUST,16
    pipe 0,0,340,0,0,354,118,T_STEEL,16
    invoke Tube,0,0,356,0,0,405,113,34,16,T_PIPE
    pipe 0,0,405,0,0,508,34,T_RUST,10
    pipe -36,-117,12,-36,-117,305,6,T_RUST
    pipe -11,-117,12,-11,-117,305,6,T_STEEL
    brick 9,-122,136,47,-104,196,T_GOLD
    brick 17,-126,145,38,-122,169,T_BLACK
    brick 23,-127,174,35,-121,186,T_EMBER
    call Unmount
    ret
Vessel endp

Filters proc uses ebx
    slab -900,3080,900,4770,516,T_CONCRETE
    wall -940,3080,-900,4810,516
    wall 900,3080,940,4810,516
    wall -900,4770,900,4810,516
    brick -130,3080,0,130,3500,250,T_CONCRETE,3
    brick -136,3080,250,136,3507,269,T_STRIPE,2
    invoke Vessel,-490,3584
    invoke Vessel,490,3584
    invoke Vessel,-490,4266
    invoke Vessel,490,4266
    ; A dogleg, with sight lines under the ducts.
    brick -336,3891,0,336,3952,361,T_CONCRETE,3
    brick -342,3890,342,342,3954,362,T_STRIPE
    brick -326,3877,11,326,3891,56,T_GRATE
    brick -315,3952,66,315,3978,103,T_RUST
    pipe -378,3864,165,371,3864,165,17,T_RUST
    pipe -378,3864,234,371,3864,234,17,T_RUST
    pipe 371,3864,0,371,3864,237,17,T_RUST
    pipe -378,3864,0,-378,3864,237,17,T_RUST
    brick -397,3847,0,390,3882,239,-1,SOLID
    girder -900,3469,1800,462
    girder -900,4100,1800,462
    girder -900,4628,1800,462
    mov ebx,-284
    .repeat
        pipe ebx,3085,410,ebx,4768,410,29,T_RUST
        pipe ebx,3444,410,ebx,3485,410,33,T_STEEL
        pipe ebx,3921,410,ebx,3962,410,33,T_PIPE
        pipe ebx,4572,410,ebx,4613,410,33,T_PIPE
        add ebx,142
    .until sdword ptr ebx > 284
    pipe 867,3091,55,867,4768,55,21,T_RED
    pipe 867,3091,122,867,4768,122,21,T_PIPE
    pipe -867,3091,55,-867,4768,55,21,T_RED
    pipe -867,3091,122,-867,4768,122,21,T_PIPE
    brick -900,3080,0,-841,4770,146,-1,SOLID
    brick 841,3080,0,900,4770,146,-1,SOLID
    brick -832,3810,0,830,3842,2,T_GRATE
    brick -834,4532,0,831,4567,2,T_GRATE
    alarm 0,3780,287
    lightBar 0,4284,308
    lightBar -684,3977,332
    lamp 691,3931,212,498,272,114,42
    lamp 314,3331,221,432,166,121,65
    lamp -322,3314,211,455,161,96,60
    lamp -655,4491,180,510,166,92,55
    lamp 608,4455,242,481,166,97,53
    lamp 10,3700,180,397,105,66,32
    ret
Filters endp

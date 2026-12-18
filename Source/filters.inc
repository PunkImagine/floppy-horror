; Filtration plant, north of the two emergency routes.
vessel macro px,py
    brick px-99,py-99,0,px+99,py+99,389,-1,3
    ; Cover the curved sides, foot and protruding gauge with two cross bars.
    brick px-127,py-62,0,px+127,py+62,356,-1,SOLID
    brick px-62,py-127,0,px+62,py+127,356,-1,SOLID
    pipe px,py,0,px,py,36,128,T_BLACK,12
    invoke Tube,px,py,36,px,py,64,126,113,12,T_RUST
    pipe px,py,64,px,py,356,113,T_ENAMEL,16
    pipe px,py,101,px,py,113,118,T_STRIPE,16
    pipe px,py,285,px,py,300,118,T_RUST,16
    pipe px,py,340,px,py,354,118,T_STEEL,16
    invoke Tube,px,py,356,px,py,405,113,34,16,T_PIPE
    pipe px,py,405,px,py,508,34,T_RUST,10
    pipe px-36,py-117,12,px-36,py-117,305,6,T_RUST
    pipe px-11,py-117,12,px-11,py-117,305,6,T_STEEL
    brick px+9,py-122,136,px+47,py-104,196,T_GOLD
    brick px+17,py-126,145,px+38,py-122,169,T_BLACK
    brick px+23,py-127,174,px+35,py-121,186,T_EMBER
endm
.code
Filters proc
    slab -900,3080,900,4770,516,T_CONCRETE
    wall -940,3080,-900,4810,516
    wall 900,3080,940,4810,516
    wall -900,4770,900,4810,516
    brick -130,3080,0,130,3500,250,T_CONCRETE,3
    brick -136,3080,250,136,3507,269,T_STRIPE,2
    vessel -490,3584
    vessel 490,3584
    vessel -490,4266
    vessel 490,4266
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
    ductX = -284
    repeat 5
        pipe ductX,3085,410,ductX,4768,410,29,T_RUST
        pipe ductX,3444,410,ductX,3485,410,33,T_STEEL
        pipe ductX,3921,410,ductX,3962,410,33,T_PIPE
        pipe ductX,4572,410,ductX,4613,410,33,T_PIPE
        ductX = ductX+142
    endm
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

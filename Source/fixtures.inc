; Placement helpers. All positions are in centimetres, positive Z is up.
brick macro x0,y0,z0,x1,y1,z1,material,flags:=<0>
    invoke MakeBox,x0,y0,z0,x1,y1,z1,material,flags
endm
pipe macro x0,y0,z0,x1,y1,z1,radius,material,sides:=<8>
    invoke Tube,x0,y0,z0,x1,y1,z1,radius,radius,sides,material
endm
lamp macro px,py,pz,radius,red,green,blue,halo:=<0>
    invoke AddLamp,px,py,pz,radius,red,green,blue,halo
endm
plate macro px,py,pz,ux,uy,h,material,leftPos,topPos
    invoke Quad,px,py,pz,ux,uy,0,0,0,h,material
    mov dword ptr [eax+F_S],leftPos
    mov dword ptr [eax+F_T],256-topPos-h
endm
slab macro x0,y0,x1,y1,height,ground:=<T_FLOOR>,roof:=<T_CEIL>
    invoke Deck,x0,y0,x1,y1,height,ground,roof
endm
wall macro x0,y0,x1,y1,h:=<368>
    invoke TileWall,x0,y0,x1,y1,h
endm
lightBar macro px,py,pz
    invoke CeilingLight,px,py,pz
endm
alarm macro px,py,pz
    invoke AlarmBell,px,py,pz
endm
ring macro px,py,pz
    invoke Lifebuoy,px,py,pz
endm
bench macro px,py
    invoke Seat,px,py
endm
girder macro px,py,len,pz
    invoke SteelBeam,px,py,len,pz
endm
cable macro px,py,pz,len
    invoke Wire,px,py,pz,len
endm

.code
Deck proc x0:sdword,y0:sdword,x1:sdword,y1:sdword,h:sdword,ground:dword,roof:dword
    local xLen:dword,yLen:dword
    mov eax,x1
    sub eax,x0
    mov xLen,eax
    mov eax,y1
    sub eax,y0
    mov yLen,eax
    invoke Quad,x0,y0,0,xLen,0,0,0,yLen,0,ground
    neg yLen
    invoke Quad,x0,y1,h,xLen,0,0,0,yLen,0,roof
    ret
Deck endp

TileWall proc x0:sdword,y0:sdword,x1:sdword,y1:sdword,h:sdword
    brick x0,y0,0,x1,y1,224,T_TILE,SOLID or CASTS
    brick x0,y0,224,x1,y1,h,T_PLASTER,CASTS
    ret
TileWall endp

CeilingLight proc px:sdword,py:sdword,pz:sdword
    invoke Mount,px,py,pz
    brick -80,-12,0,80,12,6,T_BLACK
    brick -75,-9,-4,75,-4,0,T_LAMP
    brick -75,4,-4,75,9,0,T_LAMP
    lamp 0,0,-12,629,141,203,206,38
    call Unmount
    ret
CeilingLight endp

AlarmBell proc px:sdword,py:sdword,pz:sdword
    invoke Mount,px,py,pz
    pipe 0,0,8,0,0,11,11,T_BLACK
    brick -6,-5,-8,6,5,8,T_EMBER
    lamp 0,0,-10,357,416,46,16,30
    call Unmount
    ret
AlarmBell endp

; One closed profile in XZ. Every third section is chalk white.
.data
buoyArc db -9,30, 9,30, 23,23, 30,9, 30,-9, 23,-23
        db 9,-30, -9,-30, -23,-23, -30,-9, -30,9, -23,23, -9,30
.code
Lifebuoy proc uses ebx esi edi,px:sdword,py:sdword,pz:sdword
    local x0:sdword,z0:sdword
    invoke Mount,px,py,pz
    xor ebx,ebx
    xor esi,esi
    .repeat
        mov edi,T_RED
        .if !esi
            mov edi,T_WHITE
            mov esi,3
        .endif
        movsx eax,buoyArc[ebx]
        mov x0,eax
        movsx eax,buoyArc[ebx+1]
        mov z0,eax
        add ebx,2
        movsx eax,buoyArc[ebx]
        movsx edx,buoyArc[ebx+1]
        pipe x0,0,z0,eax,0,edx,6,edi
        dec esi
    .until ebx == 24
    call Unmount
    ret
Lifebuoy endp

Seat proc uses ebx,px:sdword,py:sdword
    invoke Mount,px,py,0
    brick 0,0,0,212,54,48,-1,SOLID
    brick 16,3,0,23,51,43,T_RUST,CASTS
    brick 188,3,0,195,51,43,T_RUST,CASTS
    xor ebx,ebx
    .repeat
        lea eax,[ebx+16]
        brick 0,ebx,43,212,eax,48,T_WOOD,CASTS
        add ebx,19
    .until ebx > 38
    call Unmount
    ret
Seat endp

SteelBeam proc px:sdword,py:sdword,span:sdword,pz:sdword
    invoke Mount,px,py,pz
    brick 0,-17,0,span,17,6,T_RUST,CASTS
    brick 0,-4,6,span,4,48,T_PIPE,CASTS
    brick 0,-17,48,span,17,54,T_RUST
    call Unmount
    ret
SteelBeam endp

Wire proc px:sdword,py:sdword,pz:sdword,span:sdword
    local bend:sdword
    invoke Mount,px,py,pz
    mov eax,span
    shr eax,1
    neg eax
    mov bend,eax
    neg span
    pipe 0,0,0,-6,2,bend,1,T_INK,5
    pipe -6,2,bend,-3,0,span,1,T_INK,5
    call Unmount
    ret
Wire endp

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
    invoke Quad,x0,y0,0,x1-(x0),0,0,0,y1-(y0),0,ground
    invoke Quad,x0,y1,height,x1-(x0),0,0,0,y0-(y1),0,roof
endm
wall macro x0,y0,x1,y1,h:=<368>
    brick x0,y0,0,x1,y1,224,T_TILE,SOLID or CASTS
    brick x0,y0,224,x1,y1,h,T_PLASTER,CASTS
endm
lightBar macro px,py,pz
    brick px-80,py-12,pz,px+80,py+12,pz+6,T_BLACK
    brick px-75,py-9,pz-4,px+75,py-4,pz,T_LAMP
    brick px-75,py+4,pz-4,px+75,py+9,pz,T_LAMP
    lamp px,py,pz-12,629,141,203,206,38
endm
alarm macro px,py,pz
    pipe px,py,pz+8,px,py,pz+11,11,T_BLACK
    brick px-6,py-5,pz-8,px+6,py+5,pz+8,T_EMBER
    lamp px,py,pz-10,357,416,46,16,30
endm
; A red and chalk-white rescue ring, hanging in an XZ plane.
ring macro px,py,pz
    pipe px-9,py,pz+30,px+9,py,pz+30,6,T_WHITE
    pipe px+9,py,pz+30,px+23,py,pz+23,6,T_RED
    pipe px+23,py,pz+23,px+30,py,pz+9,6,T_RED
    pipe px+30,py,pz+9,px+30,py,pz-9,6,T_WHITE
    pipe px+30,py,pz-9,px+23,py,pz-23,6,T_RED
    pipe px+23,py,pz-23,px+9,py,pz-30,6,T_RED
    pipe px+9,py,pz-30,px-9,py,pz-30,6,T_WHITE
    pipe px-9,py,pz-30,px-23,py,pz-23,6,T_RED
    pipe px-23,py,pz-23,px-30,py,pz-9,6,T_RED
    pipe px-30,py,pz-9,px-30,py,pz+9,6,T_WHITE
    pipe px-30,py,pz+9,px-23,py,pz+23,6,T_RED
    pipe px-23,py,pz+23,px-9,py,pz+30,6,T_RED
endm
bench macro px,py
    brick px,py,0,px+212,py+54,48,-1,SOLID
    brick px+16,py+3,0,px+23,py+51,43,T_RUST,CASTS
    brick px+188,py+3,0,px+195,py+51,43,T_RUST,CASTS
    brick px,py,43,px+212,py+16,48,T_WOOD,CASTS
    brick px,py+19,43,px+212,py+35,48,T_WOOD,CASTS
    brick px,py+38,43,px+212,py+54,48,T_WOOD,CASTS
endm
girder macro px,py,len,pz
    brick px,py-17,pz,px+len,py+17,pz+6,T_RUST,CASTS
    brick px,py-4,pz+6,px+len,py+4,pz+48,T_PIPE,CASTS
    brick px,py-17,pz+48,px+len,py+17,pz+54,T_RUST
endm
cable macro px,py,pz,len
    pipe px,py,pz,px-6,py+2,pz-len/2,1,T_INK,5
    pipe px-6,py+2,pz-len/2,px-3,py,pz-len,1,T_INK,5
endm

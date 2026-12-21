; Construction kit for the plant under the public hall. All slabs have
; a closed perimeter. Interior partitions share a ceramic dado and cap.
.data?
plantTop dd ?
plantSkin dd ?
.code

Partition proc lowX:sdword,lowY:sdword,highX:sdword,highY:sdword
    brick lowX,lowY,0,highX,highY,24,T_INK,CASTS
    brick lowX,lowY,24,highX,highY,154,plantSkin,SOLID or CASTS
    brick lowX,lowY,154,highX,highY,164,T_BORDER,CASTS
    brick lowX,lowY,164,highX,highY,229,plantSkin,CASTS
    brick lowX,lowY,229,highX,highY,plantTop,T_PLASTER,CASTS
    ret
Partition endp

Hull proc height:dword,skin:dword,mat:dword
    mov eax,height
    mov plantTop,eax
    mov eax,skin
    mov plantSkin,eax
    slab -2200,0,2200,4500,height,mat
    invoke Partition,-2250,-50,-2200,4550
    invoke Partition,2200,-50,2250,4550
    invoke Partition,-2200,-50,2200,0
    invoke Partition,-2200,4500,2200,4550
    ret
Hull endp

; Face south for side = 1, north for side = -1.
Notice proc px:sdword,py:sdword,pz:sdword,side:sdword,material:dword,rowID:dword
    imul edx,side,112
    mov eax,px
    sub eax,edx
    add edx,edx
    invoke Quad,eax,py,pz,edx,0,0,0,0,32,material
    mov edx,7
    sub edx,rowID
    shl edx,5
    mov [eax+F_T],edx
    ret
Notice endp

Hatch proc uses ebx esi,px:sdword,py:sdword,panel:dword,lineID:dword
    local left:sdword,right:sdword,rear:sdword,lip:sdword
    mov ebx,px
    mov esi,py
    lea eax,[ebx-177]
    mov left,eax
    lea eax,[ebx+177]
    mov right,eax
    lea eax,[esi+54]
    mov rear,eax
    brick left,esi,0,right,rear,296,T_PIPE,3
    add left,17
    sub right,17
    dec esi
    brick left,esi,0,right,py,276,T_ENAMEL
    sub esi,2
    add left,15
    sub right,15
    brick left,esi,1,right,py,263,T_INK
    add left,11
    sub right,11
    sub esi,2
    brick left,esi,11,right,py,241,T_VITREOUS
    sub esi,2
    invoke Notice,ebx,esi,172,1,panel,lineID
    lea eax,[ebx-109]
    lea edx,[ebx+109]
    brick eax,esi,56,edx,py,85,T_GRATE
    sub esi,6
    lea eax,[ebx+69]
    lea edx,[ebx+105]
    brick eax,esi,105,edx,py,131,T_GOLD
    lea eax,[ebx+90]
    lea edx,[esi-7]
    mov lip,edx
    pipe eax,esi,119,eax,lip,119,5,T_BLACK
    lea eax,[ebx+50]
    lea edx,[ebx+90]
    pipe eax,lip,119,edx,lip,119,4,T_STEEL
    lea eax,[ebx-89]
    lea edx,[ebx+89]
    brick eax,esi,268,edx,py,273,T_LAMP
    sub esi,108
    lamp ebx,esi,216,455,212,176,112,9
    ret
Hatch endp

; Threshold and view coordinates also drive the plan and the Q prompt.
PlaceLockers proc uses esi ebx edi,table:dword,count:dword
    local lowX:sdword,highX:sdword,back:sdword,frontY:sdword
    mov esi,table
    xor edi,edi
    .while edi < count
        mov ebx,[esi]
        mov eax,[esi+4]
        add eax,67
        mov back,eax
        mov frontY,eax
        lea edx,[ebx-98]
        mov lowX,edx
        lea edx,[ebx+98]
        mov highX,edx
        add back,77
        brick lowX,frontY,0,highX,back,256,T_LOCKER,3
        sub back,76
        sub frontY,6
        add lowX,8
        sub highX,8
        brick lowX,frontY,9,highX,back,248,T_VITREOUS
        dec frontY
        add lowX,30
        sub highX,30
        brick lowX,frontY,133,highX,back,191,T_GRATE
        add lowX,39
        sub highX,39
        dec frontY
        brick lowX,frontY,76,highX,back,126,T_BLACK
        sub frontY,6
        add lowX,11
        sub highX,11
        brick lowX,frontY,85,highX,back,119,T_GOLD
        sub frontY,5
        add lowX,5
        sub highX,5
        brick lowX,frontY,215,highX,back,231,T_AQUA
        mov eax,[esi+4]
        sub eax,86
        lamp ebx,eax,206,337,38,127,148
        add esi,8
        inc edi
    .endw
    ret
PlaceLockers endp

; Steel frame for a document. The centre of the printed area is at 172.
LightBox proc uses ebx esi,px:sdword,py:sdword,picture:dword,panel:dword,lineID:dword
    local xl:sdword,xr:sdword,back:sdword
    mov ebx,px
    mov esi,py
    lea eax,[ebx-138]
    mov xl,eax
    lea eax,[ebx+138]
    mov xr,eax
    lea eax,[esi+93]
    mov back,eax
    ; Keep the glazed surround in reach of the light at the patient chart.
    mov eax,T_PIPE
    .if picture == T_PRINT+2
        mov eax,T_MOSAIC
    .endif
    brick xl,esi,0,xr,back,315,eax,3
    add xl,26
    sub xr,26
    sub esi,4
    brick xl,esi,91,xr,py,252,T_INK
    sub esi,2
    add xl,16
    plate xl,esi,108,192,0,128,picture,0,0
    invoke Notice,ebx,esi,267,1,panel,lineID
    sub esi,10
    sub xl,18
    brick xl,esi,95,xr,py,101,T_GOLD
    brick xl,esi,245,xr,py,250,T_LAMP
    sub esi,96
    lamp ebx,esi,202,484,202,236,190,10
    ret
LightBox endp

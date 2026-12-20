; Geometry construction. AddFace takes origin, full U and V in xmm0..2
; and material in eax. It returns a face pointer, or zero for a degenerate face.
; A single construction origin for repeated fixtures. Translate integer
; endpoints before tessellating so the normals and seams are identical.
; Mounts do not nest. The origin is zero throughout play.
.data?
align 16
buildOrigin dd 4 dup(?)
.code
Mount proc px:sdword,py:sdword,pz:sdword
    movdqu xmm0,xmmword ptr px
    andps xmm0,maskXYZ
    movaps xmmword ptr buildOrigin,xmm0
    ret
Mount endp

Unmount proc
    xorps xmm0,xmm0
    movaps xmmword ptr buildOrigin,xmm0
    ret
Unmount endp

AddFace proc uses edi
    mov edi,numFaces
    cmp edi,MAXFACE
    jae Fatal
    shl edi,7
    add edi,offset faces
    andps xmm0,maskXYZ
    andps xmm1,maskXYZ
    andps xmm2,maskXYZ
    movaps [edi+F_O],xmm0
    movaps [edi+F_U],xmm1
    movaps [edi+F_V],xmm2
    mov [edi+F_M],eax
    mov edx,texFlags[eax*4]
    mov [edi+F_FLAGS],edx
    mov dword ptr [edi+F_S],0
    mov dword ptr [edi+F_T],0
    mov dword ptr [edi+F_COLOR],808080h
    mov dword ptr [edi+F_LUX],0
    movaps xmm3,xmm1
    addps xmm3,xmm2
    mulps xmm3,half4
    addps xmm3,xmm0
    movaps [edi+F_CENTER],xmm3
    movaps xmm4,xmm1
    dot3 xmm4,xmm1,xmm3
    sqrtss xmm4,xmm4
    movss real4 ptr [edi+F_W],xmm4
    movaps xmm5,xmm2
    dot3 xmm5,xmm2,xmm3
    sqrtss xmm5,xmm5
    movss real4 ptr [edi+F_H],xmm5
    addss xmm4,xmm5
    mulss xmm4,half
    movss real4 ptr [edi+F_RAD],xmm4
    cross3 xmm3,xmm1,xmm2,xmm4,xmm5
    movaps xmm4,xmm3
    dot3 xmm4,xmm3,xmm5
    comiss xmm4,zero
    jbe degenerate
    sqrtss xmm4,xmm4
    splat xmm4
    divps xmm3,xmm4
    movaps [edi+F_N],xmm3
    mov eax,edi
    inc numFaces
    ret
degenerate:
    xor eax,eax
    ret
AddFace endp

Quad proc px:sdword,py:sdword,pz:sdword,ux:sdword,uy:sdword,uz:sdword,vx:sdword,vy:sdword,vz:sdword,mat:dword
    movdqu xmm0,xmmword ptr px
    paddd xmm0,xmmword ptr buildOrigin
    movdqu xmm1,xmmword ptr ux
    movdqu xmm2,xmmword ptr vx
    cvtdq2ps xmm0,xmm0
    cvtdq2ps xmm1,xmm1
    cvtdq2ps xmm2,xmm2
    mov eax,mat
    call AddFace
    ret
Quad endp

MakeBox proc uses edi,x0:sdword,y0:sdword,z0:sdword,x1:sdword,y1:sdword,z1:sdword,mat:dword,properties:dword
    local xLen:dword,yLen:dword,zLen:dword,nx:dword,ny:dword
    .if properties
        mov edi,numBoxes
        cmp edi,MAXBOX
        jae Fatal
        imul edi,B_SIZE
        add edi,offset boxes
        movdqu xmm0,xmmword ptr x0
        movdqu xmm1,xmmword ptr x1
        paddd xmm0,xmmword ptr buildOrigin
        paddd xmm1,xmmword ptr buildOrigin
        cvtdq2ps xmm0,xmm0
        cvtdq2ps xmm1,xmm1
        andps xmm0,maskXYZ
        andps xmm1,maskXYZ
        movaps [edi+B_MIN],xmm0
        movaps [edi+B_MAX],xmm1
        mov eax,properties
        mov [edi+B_ATTR],eax
        inc numBoxes
    .endif
    .if mat != -1
        mov eax,x1
        sub eax,x0
        mov xLen,eax
        neg eax
        mov nx,eax
        mov eax,y1
        sub eax,y0
        mov yLen,eax
        neg eax
        mov ny,eax
        mov eax,z1
        sub eax,z0
        mov zLen,eax
        invoke Quad,x0,y0,z0,xLen,0,0,0,0,zLen,mat
        invoke Quad,x1,y1,z0,nx,0,0,0,0,zLen,mat
        invoke Quad,x1,y0,z0,0,yLen,0,0,0,zLen,mat
        invoke Quad,x0,y1,z0,0,ny,0,0,0,zLen,mat
        invoke Quad,x0,y0,z1,xLen,0,0,0,yLen,0,mat
        invoke Quad,x0,y1,z0,xLen,0,0,0,ny,0,mat
    .endif
    ret
MakeBox endp

AddLamp proc uses edi,px:sdword,py:sdword,pz:sdword,radius:sdword,red:sdword,green:sdword,blue:sdword,halo:sdword
    mov edi,numLights
    cmp edi,MAXLAMP
    jae Fatal
    imul edi,L_SIZE
    add edi,offset lamps
    movdqu xmm0,xmmword ptr px
    paddd xmm0,xmmword ptr buildOrigin
    cvtdq2ps xmm0,xmm0
    andps xmm0,maskXYZ
    movaps [edi+L_POS],xmm0
    movdqu xmm1,xmmword ptr red
    pshufd xmm1,xmm1,0c6h
    cvtdq2ps xmm1,xmm1
    movaps [edi+L_TINT],xmm1
    cvtsi2ss xmm1,radius
    movss real4 ptr [edi+L_RAD],xmm1
    mulss xmm1,xmm1
    movss xmm0,one
    divss xmm0,xmm1
    movss real4 ptr [edi+L_INV],xmm0
    mov eax,halo
    mov [edi+L_GLOW],eax
    inc numLights
    ret
AddLamp endp

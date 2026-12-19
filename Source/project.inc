; Clip parallelograms against the near plane, then emit a compact edge table.
; Projected lanes: screen X, U/Z, V/Z, 1/Z. Each edge covers [ceil(y0),ceil(y1)).
.data?
align 16
corners db 5*32 dup(?)
clipped db 6*32 dup(?)
.code
CeilInt macro outreg,v,temp
    cvttss2si outreg,v
    cvtsi2ss temp,outreg
    comiss temp,v
    adc outreg,0
endm

ProjectWorld proc uses ebx esi edi
    local leftCount:dword,polyStart:dword,pointEnd:dword
    mov numPolys,0
    mov edi,offset polygons
    mov esi,offset faces
    mov eax,numFaces
    mov leftCount,eax
    .while leftCount
        movaps xmm0,[esi+F_O]
        subps xmm0,eye
        test dword ptr [esi+F_FLAGS],TWOSIDE
        jnz bothSides
        movaps xmm1,xmm0
        dot3 xmm1,[esi+F_N],xmm2
        comiss xmm1,zero
        jae nextFace
    bothSides:
        .if reflected == 2
            movss xmm1,real4 ptr [esi+F_CENTER+4]
            comiss xmm1,glassPlane
            jae nextFace
        .elseif reflected
            test dword ptr [esi+F_FLAGS],WET
            jnz nextFace
        .endif
        ; Conservative sphere-frustum test.
        movaps xmm0,[esi+F_CENTER]
        subps xmm0,eye
        call ToView
        movaps xmm1,xmm0
        shufps xmm1,xmm1,0aah
        movss xmm2,real4 ptr [esi+F_RAD]
        movaps xmm3,xmm1
        addss xmm3,xmm2
        comiss xmm3,frontCut
        jb nextFace
        subss xmm1,xmm2
        comiss xmm1,farCut
        ja nextFace
        andps xmm0,abs4
        addss xmm3,xmm2
        comiss xmm0,xmm3
        ja nextFace
        shufps xmm0,xmm0,55h
        comiss xmm0,xmm3
        ja nextFace

        movaps xmm0,[esi+F_O]
        subps xmm0,eye
        call ToView
        movaps xmmword ptr corners,xmm0
        movaps xmm0,[esi+F_U]
        call ToView
        addps xmm0,xmmword ptr corners
        movaps xmmword ptr corners[32],xmm0
        movaps xmm0,[esi+F_V]
        call ToView
        movaps xmm1,xmm0
        addps xmm0,xmmword ptr corners[32]
        addps xmm1,xmmword ptr corners
        movaps xmmword ptr corners[64],xmm0
        movaps xmmword ptr corners[96],xmm1
        .if dword ptr [esi+F_FLAGS] & BENT
            movq xmm0,qword ptr [esi+F_DELTA]
            movss xmm1,real4 ptr [esi+F_DELTA+8]
            movlhps xmm0,xmm1
            call ToView
            addps xmm0,xmmword ptr corners[64]
            movaps xmmword ptr corners[64],xmm0
        .endif
        movaps xmm2,xmmword ptr corners
        movaps xmmword ptr corners[128],xmm2
        xorps xmm0,xmm0
        movq xmm1,qword ptr [esi+F_W]
        movaps xmmword ptr corners[16],xmm0
        movaps xmmword ptr corners[80],xmm1
        movaps xmmword ptr corners[144],xmm0
        movss xmm0,xmm1
        subps xmm1,xmm0
        movaps xmmword ptr corners[48],xmm0
        movaps xmmword ptr corners[112],xmm1

        mov ebx,offset corners
        mov edx,offset clipped
        .repeat
            movaps xmm0,[ebx]
            movaps xmm1,[ebx+16]
            movss xmm2,real4 ptr [ebx+8]
            movss xmm3,real4 ptr [ebx+40]
            comiss xmm2,frontCut
            jb outsideNear
            movaps [edx],xmm0
            movaps [edx+16],xmm1
            add edx,32
            comiss xmm3,frontCut
            jae skipCross
            jmp doCross
        outsideNear:
            comiss xmm3,frontCut
            jb skipCross
        doCross:
            subss xmm3,xmm2
            movss xmm4,frontCut
            subss xmm4,xmm2
            divss xmm4,xmm3
            splat xmm4
            movaps xmm5,[ebx+32]
            movaps xmm6,[ebx+48]
            subps xmm5,xmm0
            subps xmm6,xmm1
            mulps xmm5,xmm4
            mulps xmm6,xmm4
            addps xmm5,xmm0
            addps xmm6,xmm1
            movaps [edx],xmm5
            movaps [edx+16],xmm6
            add edx,32
        skipCross:
            add ebx,32
        .until ebx >= offset corners+128
        cmp edx,offset clipped+96
        jb nextFace
        mov pointEnd,edx
        mov ebx,offset clipped
        .repeat
            movss xmm2,one
            divss xmm2,real4 ptr [ebx+8]
            movss xmm3,lens
            mulss xmm3,xmm2
            movss xmm0,real4 ptr [ebx]
            movss xmm1,real4 ptr [ebx+4]
            mulss xmm0,xmm3
            mulss xmm1,xmm3
            addss xmm0,midX
            addss xmm1,midY
            movss xmm5,real4 ptr [ebx+16]
            movss real4 ptr [ebx+16],xmm1
            movss xmm4,real4 ptr [ebx+20] ; V
            mulss xmm5,xmm2
            mulss xmm4,xmm2
            unpcklps xmm0,xmm5
            unpcklps xmm4,xmm2
            movlhps xmm0,xmm4
            movaps [ebx],xmm0
            add ebx,32
        .until ebx >= edx
        movaps xmm0,xmmword ptr clipped
        movaps xmm1,xmmword ptr clipped[16]
        movaps [edx],xmm0
        movaps [edx+16],xmm1
        mov polyStart,edi
        mov [edi+P_FACE],esi
        mov dword ptr [edi+P_Y0],SHEIGHT
        mov dword ptr [edi+P_Y1],0
        mov dword ptr [edi+P_COUNT],0
        lea edx,[edi+P_EDGE]
        mov ebx,offset clipped
        .repeat
            movss xmm0,real4 ptr [ebx+16]
            movss xmm1,real4 ptr [ebx+48]
            movaps xmm2,[ebx]
            movaps xmm3,[ebx+32]
            xor ecx,ecx
            comiss xmm0,xmm1
            jbe inOrder
            movaps xmm4,xmm0
            movaps xmm0,xmm1
            movaps xmm1,xmm4
            movaps xmm4,xmm2
            movaps xmm2,xmm3
            movaps xmm3,xmm4
            mov ecx,1
        inOrder:
            mov [edx+E_SIDE],ecx
            CeilInt eax,xmm0,xmm5
            CeilInt ecx,xmm1,xmm5
            test eax,eax
            jns yPositive
            xor eax,eax
        yPositive:
            cmp ecx,imageH
            cmovg ecx,imageH
            cmp eax,ecx
            jge skipEdge
            mov [edx+E_Y0],eax
            mov [edx+E_Y1],ecx
            .if eax < [edi+P_Y0]
                mov [edi+P_Y0],eax
            .endif
            .if ecx > [edi+P_Y1]
                mov [edi+P_Y1],ecx
            .endif
            subss xmm1,xmm0
            splat xmm1
            subps xmm3,xmm2
            divps xmm3,xmm1
            cvtsi2ss xmm1,eax
            subss xmm1,xmm0
            splat xmm1
            mulps xmm1,xmm3
            addps xmm2,xmm1
            movaps [edx+E_P],xmm2
            movaps [edx+E_STEP],xmm3
            inc dword ptr [edi+P_COUNT]
            add edx,E_SIZE
        skipEdge:
            add ebx,32
        .until ebx >= pointEnd
        .if dword ptr [edi+P_COUNT] >= 2
            inc numPolys
            add edi,P_SIZE
        .endif
    nextFace:
        add esi,F_SIZE
        dec leftCount
    .endw
    ret
ProjectWorld endp

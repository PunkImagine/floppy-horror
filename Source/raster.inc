; Each worker owns a band. No two workers touch the same scanline.
.code
RasterBand proc uses ebx esi edi, firstRow:dword,pastRow:dword
    local yMin:dword,yMax:dword,stopPoly:dword,surface:dword
    mov eax,firstRow
    imul eax,imageW
    mov ecx,pastRow
    imul ecx,imageW
    sub ecx,eax
    lea edi,zBuffer[eax*4]
    xor eax,eax
    rep stosd
    mov eax,numPolys
    imul eax,P_SIZE
    add eax,offset polygons
    mov stopPoly,eax
    mov ebx,offset polygons
    .while ebx < stopPoly
        mov eax,[ebx+P_Y0]
        mov edx,[ebx+P_Y1]
        cmp eax,firstRow
        cmovb eax,firstRow
        cmp edx,pastRow
        cmova edx,pastRow
        cmp eax,edx
        jae skipPoly
        mov yMin,eax
        mov yMax,edx
        mov eax,[ebx+P_FACE]
        mov surface,eax
        mov esi,[ebx+P_COUNT]
        lea ecx,[ebx+P_EDGE]
        .repeat
            mov eax,[ecx+E_Y0]
            mov edx,[ecx+E_Y1]
            cmp eax,yMin
            cmovb eax,yMin
            cmp edx,yMax
            cmova edx,yMax
            sub edx,eax
            jle doneEdge
            mov edi,eax
            shl edi,4
            add edi,offset edgeA
            .if dword ptr [ecx+E_SIDE]
                add edi,SHEIGHT*16
            .endif
            sub eax,[ecx+E_Y0]
            cvtsi2ss xmm1,eax
            splat xmm1
            movaps xmm2,[ecx+E_STEP]
            mulps xmm1,xmm2
            addps xmm1,[ecx+E_P]
            .repeat
                movaps [edi],xmm1
                addps xmm1,xmm2
                add edi,16
                dec edx
            .until zero?
        doneEdge:
            add ecx,E_SIZE
            dec esi
        .until zero?
        mov esi,yMin
        .repeat
            mov eax,esi
            shl eax,4
            movaps xmm0,xmmword ptr edgeA[eax]
            movaps xmm1,xmmword ptr edgeB[eax]
            comiss xmm1,xmm0
            jae xOrder
            movaps xmm2,xmm1
            movaps xmm1,xmm0
            movaps xmm0,xmm2
        xOrder:
            CeilInt eax,xmm0,xmm2
            CeilInt ecx,xmm1,xmm2
            test eax,eax
            jns xPositive
            xor eax,eax
        xPositive:
            cmp ecx,imageW
            cmovg ecx,imageW
            sub ecx,eax
            jle nextLine
            subps xmm1,xmm0
            movaps xmm2,xmm1
            splat xmm2
            divps xmm1,xmm2
            cvtsi2ss xmm2,eax
            subss xmm2,xmm0
            splat xmm2
            mulps xmm2,xmm1
            addps xmm0,xmm2
            mov edi,esi
            imul edi,imageW
            add edi,eax
            mov edx,surface
            ; Rotate to [1/Z, X, U/Z, V/Z].
            shufps xmm0,xmm0,93h
            shufps xmm1,xmm1,93h
            align 16
        rasterLoop:
            comiss xmm0,zBuffer[edi*4]
            jbe hidden
            movss zBuffer[edi*4],xmm0
            mov faceIds[edi*4],edx
            movhlps xmm2,xmm0
            movss uBuffer[edi*4],xmm2
            shufps xmm2,xmm2,55h
            movss vBuffer[edi*4],xmm2
        hidden:
            addps xmm0,xmm1
            inc edi
            dec ecx
            jnz rasterLoop
        nextLine:
            inc esi
        .until esi >= yMax
    skipPoly:
        add ebx,P_SIZE
    .endw
    ret
RasterBand endp

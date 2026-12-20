include noise.inc
.data
; BGR in memory. A is reserved for the reflection strength of wet fragments.
albedo dd 0b3c9bch,879897h,0c7bf9eh,815038h,0f9fffdh,0b72417h,1b2428h,12343bh
       dd 427677h,0a2673bh,828e8ch,868681h,363a39h,0d6aa40h,96bac5h,357e82h
       dd 77180bh,0bcfcffh,0ff481ch,73928bh,0c7c7bch,607875h,0e3ab46h,0e7ce73h
       dd 0ddd6bah,0bc8d79h,090f11h,0eee4d0h,4b0907h,0cdbda6h,0e4e6d9h,5d6366h
.data?
toneDelta dd ?
patina dd ?
pock dd ?
leak dd ?
reflectivity dd ?
; Material pages are built at startup.
.code
Downsample proc uses ebx esi edi,source:dword,texWidth:dword
    mov esi,source
    mov ebx,texWidth
    imul eax,ebx,4
    imul eax,ebx
    lea edi,[esi+eax]
    mov edx,ebx
    shr edx,1
    .repeat
        mov ecx,ebx
        shr ecx,1
        .repeat
            movq xmm0,qword ptr [esi]
            movq xmm1,qword ptr [esi+ebx*4]
            pavgb xmm0,xmm1
            pshufd xmm1,xmm0,55h
            pavgb xmm0,xmm1
            movd dword ptr [edi],xmm0
            add esi,8
            add edi,4
            dec ecx
        .until zero?
        lea esi,[esi+ebx*4]
        dec edx
    .until zero?
    ret
Downsample endp


MakeMaterials proc uses esi edi ebx
    call NoiseFields
    mov texFlags[T_FLOOR*4],WET
    mov texFlags[T_POOL*4],WET
    mov texFlags[T_CHECK*4],WET
    mov texFlags[T_LAMP*4],GLOW
    mov texFlags[T_FLUOR*4],GLOW
    mov texFlags[T_EMBER*4],GLOW
    xor esi,esi
    .repeat
        imul edi,esi,PAGEBYTES
        add edi,offset pages
        xor ebx,ebx
        .repeat
            movzx eax,clouds[ebx]
            sub eax,126
            mov patina,eax
            movzx ecx,crust[ebx]
            sub ecx,126
            mov pock,ecx
            movzx edx,streaks[ebx]
            sub edx,126
            mov leak,edx
            movzx edx,whiteNoise[ebx]
            sub edx,128
            sar edx,3
            add eax,ecx
            sar eax,2
            add edx,eax
            mov eax,albedo[esi*4]
            mov reflectivity,0
            .if esi == T_TILE || esi == T_AQUA
                .if esi == T_TILE
                    .if ebx < 1000h || (ebx >= 7800h && ebx < 8800h)
                        mov eax,134e5bh
                    .elseif (ebx >= 8800h && ebx < 9000h)
                        mov eax,0dca54bh
                    .elseif ebx < 7800h
                        mov eax,3f8985h
                    .endif
                .endif
                mov ecx,ebx
                and ecx,0f0f0h
                movzx ecx,whiteNoise[ecx]
                sub ecx,128
                sar ecx,3
                add edx,ecx
                mov ecx,leak
                sar ecx,1
                add edx,ecx
                cmp ecx,-27
                jg ceramic
                sub edx,25
            ceramic:
                test ebx,0fh
                jz seam
                test ebx,0f00h
                jz seam
                mov ecx,ebx
                and ecx,0f0fh
                .if cl == 1 || ch == 14
                    add edx,26
                .elseif cl == 15 || ch == 1
                    sub edx,20
                .endif
                jmp tileWear
            seam:
                mov eax,445350h
                sar edx,1
                sub edx,9
            tileWear:
                mov ecx,patina
                add ecx,leak
                add ecx,pock
                .if sdword ptr ecx < -99
                    mov eax,554939h
                    sar edx,1
                .endif
            .elseif esi == T_FLOOR || esi == T_CHECK
                mov ecx,ebx
                and ecx,0f0f0h
                movzx ecx,whiteNoise[ecx]
                sub ecx,128
                sar ecx,3
                add edx,ecx
                .if esi == T_CHECK
                    mov ecx,ebx
                    xor ch,cl
                    .if ch & 20h
                        mov eax,303837h
                    .endif
                .endif
                movzx ecx,pits[ebx]
                sub ecx,86
                .if sdword ptr ecx > 0
                    add ecx,19
                    cmp ecx,93
                    jbe wet
                    mov ecx,93
                wet:
                    mov reflectivity,ecx
                    sub edx,30
                .else
                    mov reflectivity,12
                .endif
                test ebx,0fh
                jz floorGrout
                test ebx,0f00h
                jnz floorTile
            floorGrout:
                sub edx,47
                shr reflectivity,1
            floorTile:
            .elseif esi == T_POOL
                movzx ecx,water[ebx]
                sar edx,2
                mov eax,0c1f23h
                .if ecx > 163
                    add edx,6
                .endif
                shr ecx,1
                add ecx,33
                mov reflectivity,ecx
            .elseif esi == T_PLASTER || esi == T_CONCRETE || esi == T_CEIL
                mov ecx,leak
                sar ecx,1
                add edx,ecx
                add ecx,patina
                add ecx,pock
                .if sdword ptr ecx < -57
                    mov eax,686358h
                    add edx,17
                    .if sdword ptr ecx < -91
                        mov eax,413629h
                    .endif
                .elseif sdword ptr ecx < -51
                    sub edx,45
                .endif
                .if esi == T_CEIL
                    test ebx,1f00h
                    jnz concreteDone
                    sub edx,38
                .endif
            concreteDone:
            .elseif esi == T_RUST || esi == T_PIPE || esi == T_STEEL || esi == T_ENAMEL || esi == T_PAINT || esi == T_LOCKER || esi == T_RED || esi == T_GOLD
                mov ecx,leak
                sar ecx,2
                add edx,ecx
                add ecx,patina
                add ecx,pock
                .if esi == T_RUST
                    sub ecx,48
                .endif
                .if sdword ptr ecx < -66
                    mov eax,834323h
                    add edx,17
                    .if sdword ptr ecx < -104
                        mov eax,36251fh
                    .endif
                .elseif sdword ptr ecx < -59
                    sub edx,30
                .endif
                .if esi == T_LOCKER
                    mov ecx,ebx
                    and ecx,63
                    .if ecx >= 9 && ecx < 37 && ebx >= 8600h && ebx < 9c00h && !(ebx & 200h)
                        mov eax,111e22h
                        sar edx,2
                        .if ebx & 100h
                            mov eax,0a1a691h
                        .endif
                    .endif
                .endif
            .elseif esi == T_WOOD || esi == T_GAUZE
                movzx ecx,grain[ebx]
                sub ecx,125
                sar ecx,1
                add edx,ecx
            .elseif esi == T_GRATE
                mov ecx,ebx
                and ecx,7
                .if ecx < 4 && ebx & 0e00h
                    mov eax,0a1416h
                    sar edx,2
                .else
                    add edx,45
                .endif
            .elseif esi == T_STRIPE
                mov ecx,ebx
                add cl,ch
                .if cl & 16
                    mov eax,212525h
                .endif
            .elseif esi == T_BORDER
                .if !(ebx & 300h) || !(ebx & 3)
                    sub edx,58
                .endif
            .elseif esi == T_PANE
                add edx,leak
                test ebx,0fh
                jz glassGrid
                test ebx,0f00h
                jnz glassDone
            glassGrid:
                mov eax,385356h
                sar edx,2
            glassDone:
            .elseif esi == T_STAIN || esi == T_DARKRED || esi == T_INK || esi == T_BLACK
                sar edx,1
            .elseif esi == T_BONE || esi == T_FLESH
                mov ecx,pock
                sar ecx,1
                add edx,ecx
            .else
                sar edx,3
            .endif
            movd xmm0,eax
            pxor xmm1,xmm1
            punpcklbw xmm0,xmm1
            movd xmm2,edx
            pshuflw xmm2,xmm2,0
            paddw xmm0,xmm2
            packuswb xmm0,xmm1
            movd eax,xmm0
            and eax,0ffffffh
            mov edx,reflectivity
            shl edx,24
            or eax,edx
            stosd
            inc ebx
        .until ebx >= 65536
        inc esi
    .until esi >= 32
    ret
MakeMaterials endp

MakeTextures proc uses edi esi
    call MakeMaterials
    call MakeSigns
    call MakeTrail
    call MakePrints
    call LoadIrradiance
    call MakeBoards
    call MakeDial
    xor esi,esi
    .repeat
        imul edi,esi,PAGEBYTES
        add edi,offset pages
        invoke Downsample,edi,256
        add edi,65536*4
        invoke Downsample,edi,128
        add edi,16384*4
        invoke Downsample,edi,64
        inc esi
    .until esi >= T_OTHER
    ret
MakeTextures endp

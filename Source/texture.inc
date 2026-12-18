; Material pages are built at startup.
.code
MakeTextures proc uses esi edi ebx
    mov texFlags[T_FLOOR*4],WET
    mov texFlags[T_POOL*4],WET
    mov texFlags[T_LAMP*4],GLOW
    xor esi,esi
    .repeat
        imul edi,esi,PAGEBYTES
        add edi,offset pages
        xor ebx,ebx
        .repeat
            mov eax,0a9c5c6h
            .if esi == T_FLOOR
                mov eax,486467h
            .elseif esi == T_LAMP
                mov eax,0fdffe5h
                jmp texel
            .elseif esi == T_RUST
                mov eax,70412fh
            .endif
            test ebx,1fh
            jz grout
            test ebx,1f00h
            jnz texel
        grout:
            mov eax,1e292ah
        texel:
            stosd
            inc ebx
        .until ebx >= 65536
        inc esi
    .until esi >= 8
    ret
MakeTextures endp

; Patient 17. A broken head rest, empty sockets and a shadow inside the
; mask. Face the lens with the chin pulled sideways by the restraint.
PatientHead proc uses ebx
    local x0:sdword,x1:sdword,z1:sdword
    invoke Tube,0,1,-17,0,0,-6,6,12,12,T_BONE
    invoke Tube,0,0,-6,0,0,9,12,15,12,T_GAUZE
    invoke Tube,0,0,9,0,1,16,15,9,12,T_GAUZE
    invoke Tube,0,1,16,0,1,19,9,0,12,T_BONE
    invoke Tube,0,-1,8,0,2,12,16,14,12,T_INK
    invoke Tube,0,-8,-2,0,-16,-11,5,8,10,T_STAIN
    invoke Tube,0,-16,-11,0,-15,-24,8,4,10,T_FLESH
    invoke Tube,0,-14,-4,0,-20,-10,2,6,11,T_INK
    invoke Tube,0,-20,-10,0,-22,-23,6,3,11,T_INK
    invoke Tube,0,-22,-22,-1,-21,-46,1,0,5,T_DARKRED
    mov ebx,-1
    .repeat
        imul eax,ebx,6
        imul edx,ebx,7
        invoke Tube,eax,-9,3,edx,-15,2,7,6,10,T_INK
        imul eax,ebx,7
        invoke Tube,eax,-15,2,eax,-16,2,6,0,10,T_INK
        imul eax,ebx,7
        invoke Tube,eax,-16,2,eax,-18,2,1,0,6,T_LAMP
        imul eax,ebx,8
        imul edx,ebx,9
        invoke Tube,eax,-13,-1,edx,-13,-12,2,0,5,T_DARKRED
        imul eax,ebx,12
        imul edx,ebx,23
        pipe eax,2,3,edx,-1,2,4,T_PIPE,7
        imul eax,ebx,23
        imul edx,ebx,22
        pipe eax,-1,2,edx,1,26,2,T_STEEL,6
        imul eax,ebx,22
        imul edx,ebx,10
        pipe eax,1,26,edx,3,32,1,T_GOLD,5
        add ebx,2
    .until sdword ptr ebx > 1
    pipe -10,3,32,6,3,32,1,T_RUST,5
    ; Hair hangs from the temple in irregular wet strings.
    mov ebx,-5
    .repeat
        imul eax,ebx,8
        lea edx,[eax-12]
        mov z1,edx
        mov edx,eax
        and eax,15
        sub eax,22
        mov x1,eax
        sar edx,4
        sub edx,13
        mov x0,edx
        invoke Tube,x0,ebx,12,x1,-10,z1,3,0,5,T_INK
        inc ebx
    .until sdword ptr ebx >= 0
    ret
PatientHead endp

PatientArm proc uses ebx esi edi,side:sdword,shoulderZ:sdword
    local sx:sdword,elx:sdword,elz:sdword,hx:sdword,hy:sdword,hz:sdword
    local tx:sdword,tyy:sdword,tz:sdword,palm:sdword
    mov ebx,side
    imul eax,ebx,25
    add eax,poseRock
    mov sx,eax
    imul eax,ebx,48
    mov elx,eax
    imul eax,ebx,52
    mov hx,eax
    mov eax,poseStep
    imul eax,ebx
    sar eax,1
    add eax,poseRise
    imul edx,ebx,18
    lea eax,[edx+eax+153]
    mov elz,eax
    mov edx,armReach
    lea eax,[edx+eax-24]
    mov hz,eax
    mov eax,-55
    sub eax,edx
    mov hy,eax
    sub eax,13
    mov palm,eax
    invoke Tube,sx,-3,shoulderZ,elx,-19,elz,11,4,9,T_GAUZE
    invoke Tube,elx,-19,elz,hx,hy,hz,6,3,9,T_BONE
    invoke Tube,hx,hy,hz,hx,palm,hz,4,7,7,T_FLESH
    mov esi,-2
    .repeat
        imul eax,esi,6
        add eax,hx
        mov tx,eax
        mov eax,esi
        imul eax,eax
        add eax,eax
        add eax,palm
        sub eax,17
        mov tyy,eax
        imul edi,esi,2
        add edi,hz
        invoke Tube,hx,palm,hz,tx,tyy,edi,2,1,5,T_BONE
        sub edi,9
        mov eax,tyy
        sub eax,6
        mov tz,eax
        lea edx,[edi+9]
        invoke Tube,tx,tyy,edx,tx,tz,edi,1,0,4,T_STAIN
        inc esi
    .until sdword ptr esi > 2
    ret
PatientArm endp

PatientBody proc uses ebx edi
    local chest:sdword,neck:sdword,hem:sdword,shred:sdword,tailX:sdword
    mov eax,poseRise
    lea edx,[eax+167]
    mov chest,edx
    add edx,21
    mov neck,edx
    lea edx,[eax*2+37]
    mov hem,edx
    ; A weighted gown is suspended above the floor.
    invoke Tube,poseRock,9,hem,0,1,125,34,14,15,T_GAUZE
    invoke Tube,0,1,125,poseRock,-4,chest,14,27,13,T_GAUZE
    invoke Tube,poseRock,-4,chest,poseRock,-16,neck,27,7,12,T_BONE
    mov ebx,-4
    .repeat
        imul edi,ebx,7
        mov eax,edi
        and eax,15
        add eax,8
        mov shred,eax
        mov eax,poseStep
        sar eax,2
        add eax,edi
        mov tailX,eax
        invoke Tube,edi,0,68,tailX,-13,shred,6,0,5,T_GAUZE
        invoke Tube,0,-12,125,edi,-19,hem,1,0,4,T_STAIN
        inc ebx
    .until sdword ptr ebx >= 5
    mov ebx,128
    mov edi,11
    .repeat
        mov eax,ebx
        add eax,4
        mov edx,edi
        neg edx
        invoke Tube,edx,-19,ebx,edi,-23,eax,2,1,5,T_INK
        add ebx,9
        add edi,3
    .until ebx > 163
    pipe 0,-24,135,-1,-30,168,2,T_BONE,6
    invoke PatientArm,-1,chest
    invoke PatientArm,1,chest
    ret
PatientBody endp

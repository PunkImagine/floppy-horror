; Walkability is derived from the collision geometry. Flooding from a goal
; supplies a path even around the pool, behind the lockers or between tanks.
GRID_ROWS equ 270
CELLS equ GRID_ROWS*256
.data
align 16
gridBase real4 -2490.0,-390.0,0.0,0.0
gridSize real4 4 dup(20.0)
gridRadius real4 4 dup(24.0)
sightHeight real4 135.0
align 16
hunterMargin real4 4 dup(19.0)
reachMargin real4 4 dup(11.0)
adjacent dd 1,256,-1,-256,257,255,-257,-255
.data?
grid db CELLS dup(?)
costs dd CELLS dup(?)
cellQueue dd CELLS dup(?)
floodTarget dd ?
reachable dd ?
mapFree dd ?
.code

; Cell id in eax -> centre in xmm0. The perimeter is always blocked.
CellPosition proc
    mov edx,eax
    and eax,255
    shr edx,8
    cvtsi2ss xmm0,eax
    cvtsi2ss xmm1,edx
    unpcklps xmm0,xmm1
    movq xmm0,xmm0
    mulps xmm0,gridSize
    addps xmm0,gridBase
    ret
CellPosition endp

; A square around each centre keeps the full link between neighbouring
; cells clear, including the corners of thin partitions and locker doors.
CellBlocked proc uses esi
    movaps xmm1,xmm0
    subps xmm1,gridRadius
    addps xmm0,gridRadius
    mov esi,offset boxes
    mov ecx,numBoxes
    .while ecx
        .if dword ptr [esi+B_ATTR] & SOLID
            movaps xmm2,[esi+B_MIN]
            movaps xmm3,xmm1
            cmpltps xmm2,xmm0
            cmpltps xmm3,[esi+B_MAX]
            andps xmm2,xmm3
            movmskps eax,xmm2
            and eax,3
            .if eax == 3
                stc
                ret
            .endif
        .endif
        add esi,B_SIZE
        dec ecx
    .endw
    clc
    ret
CellBlocked endp

BakeGrid proc uses ebx esi edi
    mov mapFree,0
    mov edi,offset grid
    mov eax,1010101h
    mov ecx,CELLS/4
    rep stosd
    mov ebx,256
    .repeat
        mov eax,ebx
        cmp al,1
        jb edgeCell
        cmp al,249
        ja edgeCell
        call CellPosition
        call CellBlocked
        jc edgeCell
        mov grid[ebx],0
        inc mapFree
    edgeCell:
        inc ebx
    .until ebx >= CELLS-256
    ret
BakeGrid endp

; Nearest free grid cell to xmm0, including corners between the lattice points.
ToCell proc uses ebx esi
    subps xmm0,gridBase
    divps xmm0,gridSize
    cvtss2si ebx,xmm0
    shufps xmm0,xmm0,55h
    cvtss2si eax,xmm0
    shl eax,8
    add eax,ebx
    cmp eax,CELLS-256
    jae cellMissing
    cmp eax,256
    jb cellMissing
    cmp grid[eax],0
    je cellOK
    mov ebx,eax
    xor esi,esi
    .repeat
        mov eax,adjacent[esi*4]
        add eax,ebx
        cmp grid[eax],0
        je cellOK
        inc esi
    .until esi >= 8
cellMissing:
    xor eax,eax
cellOK:
    ret
ToCell endp

Flood proc uses ebx esi edi,goalCell:dword
    mov eax,goalCell
    cmp eax,floodTarget
    je cached
    mov floodTarget,eax
    mov edi,offset costs
    mov ecx,CELLS
    xor eax,eax
    rep stosd
    mov eax,goalCell
    mov cellQueue,eax
    mov costs[eax*4],1
    xor esi,esi
    mov edi,1
    .repeat
        mov ebx,cellQueue[esi*4]
        mov edx,costs[ebx*4]
        inc edx
        xor ecx,ecx
        .repeat
            mov eax,adjacent[ecx*4]
            add eax,ebx
            .if !grid[eax] && !costs[eax*4]
                mov costs[eax*4],edx
                mov cellQueue[edi*4],eax
                inc edi
            .endif
            inc ecx
        .until ecx >= 4
        inc esi
    .until esi >= edi
    mov reachable,edi
cached:
    ret
Flood endp

; xmm0 and xmm1 are the ends of a horizontal segment. Set clearance for
; walking (1) or grabbing (2). Eyes see over low objects.
Occluded proc uses esi,clearance:dword
    mov esi,offset boxes
    mov ecx,numBoxes
    subps xmm1,xmm0
    addps xmm1,rayEpsilon
    rcpps xmm1,xmm1
    xorps xmm6,xmm6
    .if clearance == 1
        movaps xmm6,xmmword ptr hunterMargin
    .elseif clearance == 2
        movaps xmm6,xmmword ptr reachMargin
    .endif
    .while ecx
        test dword ptr [esi+B_ATTR],SOLID
        jz continueBox
        .if clearance != 1
            movss xmm4,real4 ptr [esi+B_MAX+8]
            comiss xmm4,sightHeight
            jb continueBox
        .endif
        movaps xmm2,[esi+B_MIN]
        movaps xmm3,[esi+B_MAX]
        subps xmm2,xmm6
        addps xmm3,xmm6
        subps xmm2,xmm0
        subps xmm3,xmm0
        mulps xmm2,xmm1
        mulps xmm3,xmm1
        movaps xmm4,xmm2
        minps xmm2,xmm3
        maxps xmm3,xmm4
        movaps xmm5,xmm2
        shufps xmm5,xmm5,55h
        maxss xmm5,xmm2
        comiss xmm5,one
        ja continueBox
        movaps xmm4,xmm3
        shufps xmm4,xmm4,55h
        minss xmm4,xmm3
        comiss xmm4,zero
        jb continueBox
        comiss xmm4,xmm5
        jae hitBox
    continueBox:
        add esi,B_SIZE
        dec ecx
    .endw
    clc
    ret
hitBox:
    stc
    ret
Occluded endp

; Find the furthest reachable of the next cells on the descending gradient.
NextNode proc uses ebx esi edi
    movaps xmm0,hunterGoal
    call ToCell
    test eax,eax
    jz badRoute
    invoke Flood,eax
    movaps xmm0,hunter
    call ToCell
    mov esi,eax
    cmp costs[esi*4],0
    je badRoute
    mov edi,eax
    mov ebx,13
    .repeat
        mov edx,costs[esi*4]
        .break .if edx <= 1
        xor ecx,ecx
        .repeat
            mov eax,adjacent[ecx*4]
            add eax,esi
            .if costs[eax*4] && costs[eax*4] < edx
                .break
            .endif
            inc ecx
        .until ecx >= 4
        cmp ecx,4
        jae badRoute
        mov esi,eax
        call CellPosition
        movaps xmm1,xmm0
        movaps xmm0,hunter
        invoke Occluded,1
        jc endPath
        mov edi,esi
        dec ebx
    .until zero?
endPath:
    mov eax,edi
    mov hunterNext,eax
    call CellPosition
    clc
    ret
badRoute:
    inc huntFailures
    stc
    ret
NextNode endp

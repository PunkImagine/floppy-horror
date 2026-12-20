; Prepare all pressure zones once so a door never waits for a new light bake.
; A cache contains only the occupied prefixes of the construction buffers.
CACHE_SIZE equ 128*1024*1024
.data?
snapshots dd LEVELS dup(?)
savedStatic dd ?
align 16
sceneStore db CACHE_SIZE dup(?)
.code

cacheWord macro field
    mov eax,field
    stosd
endm
loadWord macro field
    lodsd
    mov field,eax
endm
savePart macro sourceRegion,count,stride
    mov esi,offset sourceRegion
    imul ecx,count,stride/4
    lea eax,[edi+ecx*4]
    cmp eax,offset sceneStore+CACHE_SIZE
    ja Fatal
    rep movsd
endm
restorePart macro region,count,stride
    mov edi,offset region
    imul ecx,count,stride/4
    rep movsd
endm

LoadLevel proc uses esi edi,idx:dword
    mov eax,idx
    mov area,eax
    mov esi,snapshots[eax*4]
    loadWord numStatic
    mov numFaces,eax
    loadWord numBoxes
    loadWord numLights
    loadWord endLux
    loadWord mapFree
    mov savedStatic,esi
    restorePart faces,numStatic,F_SIZE
    restorePart boxes,numBoxes,B_SIZE
    restorePart lamps,numLights,L_SIZE
    restorePart lightAtlas,endLux,4
    shl endLux,2
    mov edi,offset grid
    mov ecx,CELLS/4
    rep movsd
    mov floodTarget,-1
    ret
LoadLevel endp

BuildLevels proc uses esi edi ebx
    mov edi,offset sceneStore
    xor ebx,ebx
    .repeat
        mov numFaces,0
        mov numBoxes,0
        mov numLights,0
        .if !ebx
            call MakeBaths
        .elseif ebx == 1
            call MakeArchive
        .elseif ebx == 2
            call MakeReceiver
        .elseif ebx == 3
            call MakeTherapy
        .elseif ebx == 4
            call MakeEngine
            call BakeClosed
        .elseif ebx == 5
            call MakeTanks
        .elseif ebx == 6
            call MakeRescue
        .elseif ebx == 7
            call MakeRecords
        .elseif ebx == 8
            call MakeTicketHall
        .endif
ifdef ROUTE_LAB
        mov eax,numFaces
        mov numStatic,eax
else
        call BakeWorld
endif
        call BakeGrid
        mov snapshots[ebx*4],edi
        cacheWord numStatic
        cacheWord numBoxes
        cacheWord numLights
        shr endLux,2
        cacheWord endLux
        cacheWord mapFree
        savePart faces,numStatic,F_SIZE
        savePart boxes,numBoxes,B_SIZE
        savePart lamps,numLights,L_SIZE
        savePart lightAtlas,endLux,4
        .if ebx == 4
            mov gateOpen,edi
        .endif
        mov esi,offset grid
        mov ecx,CELLS/4
        lea eax,[edi+ecx*4]
        cmp eax,offset sceneStore+CACHE_SIZE-20
        ja Fatal
        rep movsd
        inc ebx
    .until ebx >= LEVELS
    invoke LoadLevel,0
    ret
BuildLevels endp

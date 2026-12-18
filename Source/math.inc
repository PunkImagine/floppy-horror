; All scene coordinates are centimetres. X east, Y north, Z up.
.data
align 16
zero real4 0.0
one real4 1.0
half real4 0.5
two real4 2.0
minusOne real4 -1.0
degrees real4 0.01745329252
radian real4 6.283185307
ticksPerSec real4 60.0
align 16
ones4 real4 4 dup(1.0)
half4 real4 4 dup(0.5)
neg4 dd 4 dup(80000000h)
abs4 dd 4 dup(7fffffffh)
maskXYZ dd -1,-1,-1,0
word128 dw 8 dup(128)
word255 dw 8 dup(255)

; Broadcast, dot product and cross product macros. Scratch registers are explicit.
splat macro v
    shufps v,v,0
endm

dot3 macro v,b,tmp
    mulps v,b
    movaps tmp,v
    shufps tmp,tmp,0aah
    addss v,tmp
    movaps tmp,v
    shufps tmp,tmp,55h
    addss v,tmp
endm

cross3 macro dst,a,b,r1,r2
    movaps dst,a
    shufps dst,dst,0c9h
    movaps r1,b
    shufps r1,r1,0d2h
    mulps dst,r1
    movaps r1,a
    shufps r1,r1,0d2h
    movaps r2,b
    shufps r2,r2,0c9h
    mulps r1,r2
    subps dst,r1
endm

; Convert a signed immediate to a scalar float. Clobbers EAX.
loadi macro dest,num
    mov eax,num
    cvtsi2ss dest,eax
endm

.code
; Return a deterministic stream without sharing state with audio or simulation.
Rand32 proc
    mov edx,eax
    shl edx,13
    xor eax,edx
    mov edx,eax
    shr edx,17
    xor eax,edx
    mov edx,eax
    shl edx,5
    xor eax,edx
    ret
Rand32 endp

ElapsedUS proc timeBase:dword
    local now:qword,value:dword
    invoke QueryPerformanceCounter,addr now
    mov eax,timeBase
    fild now
    fild qword ptr [eax]
    fsubp st(1),st
    mov value,1000000
    fimul value
    fild frequency
    fdivp st(1),st
    fistp value
    mov eax,value
    ret
ElapsedUS endp

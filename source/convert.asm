section .data
num dd 255.0

section .text
bits 64
default rel

global imgCvtGrayInttoFloat

imgCvtGrayInttoFloat:
    mov     eax, ecx ; eax = height
    mov     edx, edx ; zero-extend width
    imul    rax, rdx ; rax = total pixels
    test    rax, rax
    jz      .done
    movss   xmm1, [num]

.convert:
    movzx   r10d, byte [r8]
    cvtsi2ss xmm0, r10d
    divss   xmm0, xmm1
    movss   [r9], xmm0
    inc     r8
    add     r9, 4
    dec     rax
    jnz     .convert

.done:
    ret

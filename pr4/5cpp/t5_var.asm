%include "abi.inc"

section .text

global C_SYMBOL(hash_v)
C_SYMBOL(hash_v):
    mov r10, ARG1
    mov r11, ARG2
    mov eax, 5381
.hash_loop:
    test r11, r11
    jz .hash_done
    movzx ecx, byte [r10]
    mov edx, eax
    shl eax, 5
    add eax, edx
    add eax, ecx
    inc r10
    dec r11
    jmp .hash_loop
.hash_done:
    ret

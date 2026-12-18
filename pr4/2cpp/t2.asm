%include "abi.inc"

section .text

global C_SYMBOL(sum3)
C_SYMBOL(sum3):
    mov rax, ARG1
    add rax, ARG2
    add rax, ARG3
    ret

global C_SYMBOL(mul10)
C_SYMBOL(mul10):
    lea rax, [ARG1 + ARG1 * 4]
    add rax, rax
    ret

global C_SYMBOL(low32)
C_SYMBOL(low32):
    mov eax, ARG1d
    ret

global C_SYMBOL(sext32)
C_SYMBOL(sext32):
    movsxd rax, ARG1d
    ret

global C_SYMBOL(poly)
C_SYMBOL(poly):
    mov rax, ARG1
    imul rax, rax
    imul rax, 3
    mov r10, ARG1
    imul r10, -5
    add rax, r10
    add rax, 7
    ret

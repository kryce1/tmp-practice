%include "abi.inc"

section .text

global C_SYMBOL(my_abs)
C_SYMBOL(my_abs):
    mov rax, ARG1
    test rax, rax
    jns .abs_done
    neg rax
.abs_done:
    ret

global C_SYMBOL(max3)
C_SYMBOL(max3):
    mov rax, ARG1
    cmp rax, ARG2
    cmovl rax, ARG2
    cmp rax, ARG3
    cmovl rax, ARG3
    ret

global C_SYMBOL(gcd)
C_SYMBOL(gcd):
    mov r10, ARG1
    mov r11, ARG2
.gcd_loop:
    test r11, r11
    jz .gcd_done
    mov rax, r10
    xor edx, edx
    div r11
    mov r10, r11
    mov r11, rdx
    jmp .gcd_loop
.gcd_done:
    mov rax, r10
    ret

global C_SYMBOL(checked_add)
C_SYMBOL(checked_add):
    mov r10, ARG3
    mov rax, ARG1
    add rax, ARG2
    jo .add_overflow
    mov [r10], rax
    mov eax, 1
    ret
.add_overflow:
    xor eax, eax
    ret

global C_SYMBOL(t3_var)
C_SYMBOL(t3_var):
    mov r11, ARG1
    mov rax, 1
    mov r10, 1
    cmp r11, 1
    jbe .factorial_done
.factorial_loop:
    mul r10
    jc .factorial_overflow
    inc r10
    cmp r10, r11
    jbe .factorial_loop
.factorial_done:
    ret
.factorial_overflow:
    xor eax, eax
    ret

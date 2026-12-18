%include "abi.inc"

section .rodata
hex_digits db "0123456789abcdef"

section .text

global C_SYMBOL(arr_sum)
C_SYMBOL(arr_sum):
    xor eax, eax
    xor r9d, r9d
.sum_loop:
    cmp r9, ARG2
    jae .sum_done
    movsxd r8, dword [ARG1 + r9 * 4]
    add rax, r8
    inc r9
    jmp .sum_loop
.sum_done:
    ret

global C_SYMBOL(my_strlen)
C_SYMBOL(my_strlen):
    xor eax, eax
    test ARG1, ARG1
    jz .strlen_done
    mov r10, ARG1
.strlen_loop:
    cmp byte [r10], 0
    je .strlen_done_pointer
    inc r10
    jmp .strlen_loop
.strlen_done_pointer:
    mov rax, r10
    sub rax, ARG1
.strlen_done:
    ret

global C_SYMBOL(xor_buf)
C_SYMBOL(xor_buf):
    mov r10, ARG1
    mov r11, ARG2
    mov al, ARG3b
    xor r9d, r9d
.xor_loop:
    cmp r9, r11
    jae .xor_done
    xor byte [r10 + r9], al
    inc r9
    jmp .xor_loop
.xor_done:
    ret

global C_SYMBOL(to_hex)
C_SYMBOL(to_hex):
    mov r10, ARG1
    mov r11, ARG2
    mov r8, ARG3
    lea r9, [rel hex_digits]
    xor ecx, ecx
.hex_loop:
    cmp rcx, r11
    jae .hex_done
    movzx eax, byte [r10 + rcx]
    mov edx, eax
    shr eax, 4
    mov al, [r9 + rax]
    mov [r8 + rcx * 2], al
    and edx, 0x0f
    mov dl, [r9 + rdx]
    mov [r8 + rcx * 2 + 1], dl
    inc rcx
    jmp .hex_loop
.hex_done:
    mov byte [r8 + r11 * 2], 0
    ret

global C_SYMBOL(count_byte)
C_SYMBOL(count_byte):
    mov r10, ARG1
    mov r11, ARG2
    movzx r9d, ARG3b
    xor eax, eax
    xor ecx, ecx
.count_loop:
    cmp rcx, r11
    jae .count_done
    movzx edx, byte [r10 + rcx]
    cmp edx, r9d
    jne .count_next
    inc rax
.count_next:
    inc rcx
    jmp .count_loop
.count_done:
    ret

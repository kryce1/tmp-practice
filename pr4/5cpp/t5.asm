%include "abi.inc"

section .text

extern C_SYMBOL(on_tamper)
extern C_SYMBOL(hash_v)

global C_SYMBOL(fact_rec)
C_SYMBOL(fact_rec):
    push rbp
    mov rbp, rsp
    push rbx
    sub rsp, 8 + SHADOW
    mov rbx, ARG1
    mov eax, 1
    cmp rbx, 1
    jbe .fact_done
    lea ARG1, [rbx - 1]
    call C_SYMBOL(fact_rec)
    imul rax, rbx
.fact_done:
    mov rbx, [rbp - 8]
    mov rsp, rbp
    pop rbp
    ret

global C_SYMBOL(apply_sum)
C_SYMBOL(apply_sum):
    push rbx
    push r12
    push r13
    push r14
    push r15
    sub rsp, SHADOW
    mov rbx, ARG1
    mov r12, ARG2
    mov r13, ARG3
    xor r14d, r14d
    xor r15d, r15d
.apply_loop:
    cmp r14, r12
    jae .apply_done
    mov ARG1d, dword [rbx + r14 * 4]
    call r13
    add r15, rax
    inc r14
    jmp .apply_loop
.apply_done:
    mov rax, r15
    add rsp, SHADOW
    pop r15
    pop r14
    pop r13
    pop r12
    pop rbx
    ret

global C_SYMBOL(check_integrity)
C_SYMBOL(check_integrity):
    push rbx
    push r12
    push r13
    sub rsp, SHADOW
    mov rbx, ARG1
    mov r12, ARG2
    mov r13d, ARG3d
    mov ARG1, rbx
    mov ARG2, r12
    call C_SYMBOL(hash_v)
    cmp eax, r13d
    jne .integrity_bad
    mov eax, 1
    add rsp, SHADOW
    pop r13
    pop r12
    pop rbx
    ret
.integrity_bad:
    mov r10d, eax
    mov ARG1d, r10d
    mov ARG2d, r13d
    call C_SYMBOL(on_tamper)
    xor eax, eax
    add rsp, SHADOW
    pop r13
    pop r12
    pop rbx
    ret

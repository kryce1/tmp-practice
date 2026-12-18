default rel

global find_sig
global count_sig
global scan_file
global scan_file_count
global scan_dir

extern report_result

SYS_READ equ 0
SYS_OPEN equ 2
SYS_CLOSE equ 3
SYS_GETDENTS64 equ 217

O_RDONLY equ 0
O_DIRECTORY equ 0x10000

D_RECLEN equ 16
D_TYPE equ 18
D_NAME equ 19
DT_REG equ 8
DT_DIR equ 4

BUF_SIZE equ 4 * 1024 * 1024
DIR_BUF_SIZE equ 32768
PATH_BUF_SIZE equ 4096

section .bss
alignb 16
file_buf resb BUF_SIZE
dir_buf resb DIR_BUF_SIZE
path_buf resb PATH_BUF_SIZE
prefix_len resq 1

section .text

find_sig:
    test rcx, rcx
    jz .find_not_found
    cmp rsi, rcx
    jb .find_not_found
    mov r8, rsi
    sub r8, rcx
    xor r9, r9
.find_outer:
    cmp r9, r8
    ja .find_not_found
    lea r11, [rdi + r9]
    xor r10, r10
.find_inner:
    mov al, [r11 + r10]
    cmp al, [rdx + r10]
    jne .find_next
    inc r10
    cmp r10, rcx
    jb .find_inner
    mov rax, r9
    ret
.find_next:
    inc r9
    jmp .find_outer
.find_not_found:
    mov rax, -1
    ret

count_sig:
    push r12
    xor r8, r8
    test rcx, rcx
    jz .count_done
    cmp rsi, rcx
    jb .count_done
    mov r9, rsi
    sub r9, rcx
    xor r10, r10
.count_outer:
    cmp r10, r9
    ja .count_done
    lea r12, [rdi + r10]
    xor r11, r11
.count_inner:
    mov al, [r12 + r11]
    cmp al, [rdx + r11]
    jne .count_next
    inc r11
    cmp r11, rcx
    jb .count_inner
    inc r8
.count_next:
    inc r10
    jmp .count_outer
.count_done:
    mov rax, r8
    pop r12
    ret

scan_file:
    push rbx
    push r12
    push r13
    push r14
    sub rsp, 8
    mov r12, rsi
    mov r13, rdx
    mov eax, SYS_OPEN
    mov esi, O_RDONLY
    xor edx, edx
    syscall
    test rax, rax
    js .file_error
    mov rbx, rax
    xor r14, r14
.file_read:
    mov rdx, BUF_SIZE
    sub rdx, r14
    jz .file_read_done
    xor eax, eax
    mov rdi, rbx
    lea rsi, [file_buf + r14]
    syscall
    test rax, rax
    js .file_error_close
    jz .file_read_done
    add r14, rax
    jmp .file_read
.file_read_done:
    mov eax, SYS_CLOSE
    mov rdi, rbx
    syscall
    lea rdi, [file_buf]
    mov rsi, r14
    mov rdx, r12
    mov rcx, r13
    call find_sig
    jmp .file_exit
.file_error_close:
    mov eax, SYS_CLOSE
    mov rdi, rbx
    syscall
.file_error:
    mov rax, -2
.file_exit:
    add rsp, 8
    pop r14
    pop r13
    pop r12
    pop rbx
    ret

scan_file_count:
    push rbx
    push r12
    push r13
    push r14
    sub rsp, 8
    mov r12, rsi
    mov r13, rdx
    mov eax, SYS_OPEN
    mov esi, O_RDONLY
    xor edx, edx
    syscall
    test rax, rax
    js .count_file_error
    mov rbx, rax
    xor r14, r14
.count_file_read:
    mov rdx, BUF_SIZE
    sub rdx, r14
    jz .count_file_read_done
    xor eax, eax
    mov rdi, rbx
    lea rsi, [file_buf + r14]
    syscall
    test rax, rax
    js .count_file_error_close
    jz .count_file_read_done
    add r14, rax
    jmp .count_file_read
.count_file_read_done:
    mov eax, SYS_CLOSE
    mov rdi, rbx
    syscall
    lea rdi, [file_buf]
    mov rsi, r14
    mov rdx, r12
    mov rcx, r13
    call count_sig
    jmp .count_file_exit
.count_file_error_close:
    mov eax, SYS_CLOSE
    mov rdi, rbx
    syscall
.count_file_error:
    mov rax, -2
.count_file_exit:
    add rsp, 8
    pop r14
    pop r13
    pop r12
    pop rbx
    ret

scan_dir:
    push rbx
    push rbp
    push r12
    push r13
    push r14
    push r15
    sub rsp, 8
    mov r12, rsi
    mov r13, rdx
    xor r15, r15
    lea r8, [path_buf]
    xor rcx, rcx
.dir_copy_path:
    mov al, [rdi + rcx]
    mov [r8 + rcx], al
    test al, al
    jz .dir_path_done
    inc rcx
    cmp rcx, PATH_BUF_SIZE - 256
    jb .dir_copy_path
    jmp .dir_fail
.dir_path_done:
    test rcx, rcx
    jz .dir_add_slash
    cmp byte [r8 + rcx - 1], '/'
    je .dir_slash_done
.dir_add_slash:
    mov byte [r8 + rcx], '/'
    inc rcx
.dir_slash_done:
    mov [prefix_len], rcx
    mov eax, SYS_OPEN
    mov esi, O_RDONLY | O_DIRECTORY
    xor edx, edx
    syscall
    test rax, rax
    js .dir_fail
    mov rbx, rax
.dir_read:
    mov eax, SYS_GETDENTS64
    mov rdi, rbx
    lea rsi, [dir_buf]
    mov edx, DIR_BUF_SIZE
    syscall
    test rax, rax
    js .dir_fail_close
    jz .dir_done
    mov rbp, rax
    xor r14, r14
.dir_next:
    cmp r14, rbp
    jae .dir_read
    lea r8, [dir_buf + r14]
    movzx eax, word [r8 + D_RECLEN]
    test eax, eax
    jz .dir_fail_close
    cmp byte [r8 + D_TYPE], DT_REG
    jne .dir_advance
    lea rsi, [r8 + D_NAME]
    lea rdi, [path_buf]
    add rdi, [prefix_len]
.dir_copy_name:
    mov al, [rsi]
    mov [rdi], al
    inc rsi
    inc rdi
    test al, al
    jnz .dir_copy_name
    lea rdi, [path_buf]
    mov rsi, r12
    mov rdx, r13
    call scan_file
    mov [rsp], rax
    test rax, rax
    js .dir_report
    inc r15
.dir_report:
    lea rdi, [path_buf]
    mov rsi, [rsp]
    call report_result wrt ..plt
.dir_advance:
    lea r8, [dir_buf + r14]
    movzx eax, word [r8 + D_RECLEN]
    add r14, rax
    jmp .dir_next
.dir_done:
    mov eax, SYS_CLOSE
    mov rdi, rbx
    syscall
    mov rax, r15
    jmp .dir_exit
.dir_fail_close:
    mov eax, SYS_CLOSE
    mov rdi, rbx
    syscall
.dir_fail:
    mov rax, -1
.dir_exit:
    add rsp, 8
    pop r15
    pop r14
    pop r13
    pop r12
    pop rbp
    pop rbx
    ret

section .note.GNU-stack noalloc noexec nowrite progbits

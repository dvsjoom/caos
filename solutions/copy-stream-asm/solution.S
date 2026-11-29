.intel_syntax noprefix
.global _start
.section .bss
buffer:
    .skip 4096
.section .text
_start:
read_loop:
    xor rax, rax
    xor rdi, rdi
    lea rsi, [rip + buffer]
    mov rdx, 4096
    syscall
    test rax, rax
    jle finish
    mov r8, rax
    xor r9, r9
write_loop:
    cmp r9, r8
    jge read_loop
    mov rax, 1
    mov rdi, 1
    lea rsi, [rip + buffer]
    add rsi, r9
    mov rdx, r8
    sub rdx, r9
    syscall
    test rax, rax
    jle finish
    add r9, rax
    jmp write_loop
finish:
    mov rax, 60
    xor rdi, rdi
    syscall

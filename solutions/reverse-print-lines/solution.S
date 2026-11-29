
.intel_syntax noprefix
.global _start

.section .bss
buffer:
    .skip 33554432

.section .data
newline:
    .byte 10

.section .text
_start:
    xor r12, r12

read_loop:
    xor rax, rax
    xor rdi, rdi
    lea rsi, [rip + buffer]
    add rsi, r12
    mov rdx, 33554432
    sub rdx, r12
    jz reverse_start
    syscall
    test rax, rax
    jle reverse_start
    add r12, rax
    jmp read_loop

reverse_start:
    test r12, r12
    jz finish

    mov r13, r12
    xor r10, r10
    lea r15, [rip + buffer]

    cmp byte ptr [r15 + r12 - 1], 10
    jne line_loop

    mov r10, 1

    cmp r12, 1
    jle line_loop

    cmp byte ptr [r15 + r12 - 2], 10
    je line_loop

    dec r13

line_loop:
    test r13, r13
    jz finish

    mov r14, r13
    dec r14

find_start:
    test r14, r14
    jz write_line

    lea r15, [rip + buffer]
    cmp byte ptr [r15 + r14 - 1], 10
    je write_line

    dec r14
    jmp find_start

write_line:
    mov r9, r13
    lea r15, [rip + buffer]

    cmp byte ptr [r15 + r13 - 1], 10
    jne content_start

    dec r9

content_start:
    mov rbx, r14

write_loop:
    cmp rbx, r9
    jge write_newline

    mov rax, 1
    mov rdi, 1
    lea rsi, [rip + buffer]
    add rsi, rbx
    mov rdx, r9
    sub rdx, rbx
    syscall

    test rax, rax
    jle finish

    add rbx, rax
    jmp write_loop

write_newline:
    test r14, r14
    jnz output_newline

    test r10, r10
    jz next_line

output_newline:
    mov rax, 1
    mov rdi, 1
    lea rsi, [rip + newline]
    mov rdx, 1
    syscall

next_line:
    mov r13, r14
    jmp line_loop

finish:
    mov rax, 60
    xor rdi, rdi
    syscall

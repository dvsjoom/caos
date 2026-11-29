    .section .rodata
fmt_in:
    .string "%d"
fmt_out:
    .string "%lld "

    .text
    .global very_important_function
very_important_function:
    push %rbx
    push %r12
    sub  $24, %rsp
    mov  %rdi, %r12
    xor  %ebx, %ebx
1:
    cmp  %r12, %rbx
    jae  2f
    lea  fmt_in(%rip), %rdi
    mov  %rsp, %rsi
    xor  %eax, %eax
    call scanf
    movslq (%rsp), %rax
    mov  A(%rip), %rdx
    movslq (%rdx,%rbx,4), %rdx
    imul %rdx, %rax
    lea  fmt_out(%rip), %rdi
    mov  %rax, %rsi
    xor  %eax, %eax
    call printf
    inc  %rbx
    jmp  1b
2:
    add  $24, %rsp
    pop  %r12
    pop  %rbx
    ret

    .section .note.GNU-stack,"",@progbits

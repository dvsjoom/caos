    .text
    .global sum
sum:
    xor  %eax, %eax
1:
    cmp  %rdi, %rax
    jae  2f
    mov  (%rsi,%rax,4), %r8d
    add  (%rdx,%rax,4), %r8d
    mov  %r8d, (%rcx,%rax,4)
    inc  %rax
    jmp  1b
2:
    ret

    .section .note.GNU-stack,"",@progbits

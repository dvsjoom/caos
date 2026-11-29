    .text
    .global sum

sum:
    cbz  x1, 2f
1:
    ldr  w3, [x2], #4
    add  w0, w0, w3
    subs x1, x1, #1
    b.ne 1b
2:
    ret

long syscall(long number, ...);

__attribute__((noreturn)) void _start(void) {
    char text[] = "Hello, World!\n";
    long pos = 0;
    while (pos < sizeof(text) - 1) {
        long written = syscall(1, 1, text + pos, sizeof(text) - 1 - pos);
        if (written <= 0)
            syscall(60, 1);
        pos += written;
    }
    syscall(60, 0);
}

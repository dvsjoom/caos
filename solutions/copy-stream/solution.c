long syscall(long number, ...);

__attribute__((noreturn)) void _start(void) {
  char buffer[4096];
  long n;
  while ((n = syscall(0, 0, buffer, sizeof(buffer))) > 0) {
    long pos = 0;
    while (pos < n) {
      long written = syscall(1, 1, buffer + pos, n - pos);
      if (written <= 0)
        syscall(60, 1);
      pos += written;
    }
  }
  syscall(60, 0);
}

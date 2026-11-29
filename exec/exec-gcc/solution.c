#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/wait.h>
int main(void)
{
    char expr[1 << 16];
    size_t n = fread(expr, 1, sizeof expr - 1, stdin), m = 0;
    for (size_t i = 0; i < n; i++)
        if (expr[i] != '\r') expr[m++] = expr[i];
    expr[m] = 0;

    FILE *f = fopen("prog.c", "w");
    fprintf(f, "#include <stdio.h>\nint main(void) { printf(\"%%d\\n\", (int)(%s\n)); }\n", expr);
    fclose(f);

    if (fork() == 0) {
        int dn = open("/dev/null", O_WRONLY);
        dup2(dn, 1); dup2(dn, 2);
        execlp("gcc", "gcc", "-w", "-o", "bin", "prog.c", (char *)NULL);
        _exit(127);
    }
    int st;
    wait(&st);
    if (st != 0) return 1;

    if (fork() == 0) {
        execl("./bin", "./bin", (char *)NULL);
        _exit(127);
    }
    wait(&st);
    return 0;
}

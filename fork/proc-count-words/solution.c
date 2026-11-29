#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main(int argc, char *argv[]) {
  int n = atoi(argv[1]);
  for (int i = 1; i <= n; i++) {
    if (i < n) {
      printf("%d ", i);
    } else {
      printf("%d\n", i);
    }
    fflush(stdout);
    if (i < n) {
      pid_t pid = fork();
      if (pid != 0) {
        wait(NULL);
        return 0;
      }
    }
  }
  return 0;
}
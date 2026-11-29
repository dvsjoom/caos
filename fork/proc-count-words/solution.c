#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>

int main() {
  char word[4097];
  int count = 0;

  while (scanf("%4096s", word) == 1) {
    count++;

    pid_t pid = fork();

    if (pid == 0) {
      continue;
    }

    if (pid > 0) {
      int status;
      wait(&status);

      if (WIFEXITED(status)) {
        count += WEXITSTATUS(status);
      }

      return count > 255 ? 255 : count;
    }

    return 1;
  }

  return count;
}
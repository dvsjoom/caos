
#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
#include <stdlib.h>

int count_words(void) {
  char word[4097];

  if (scanf("%4096s", word) != 1)
    return 0;

  pid_t pid = fork();

  if (pid < 0)
    return -1;

  if (pid == 0) {
    int result = count_words();
    _exit(result);
  }

  int status;
  waitpid(pid, &status, 0);

  if (!WIFEXITED(status))
    return -1;

  return 1 + WEXITSTATUS(status);
}

int main(void) {
  int count = count_words();

  if (count < 0)
    return 1;

  printf("%d\n", count);
  return 0;
}

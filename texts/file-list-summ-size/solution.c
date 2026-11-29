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
    _exit(result < 0 ? 255 : result);
  }

  int status;

  if (waitpid(pid, &status, 0) < 0 || !WIFEXITED(status))
    return -1;

  int child_count = WEXITSTATUS(status);

  if (child_count == 255)
    return -1;

  return child_count + 1;
}

int main(void) {
  int count = count_words();

  if (count < 0)
    return 1;

  printf("%d\r\n", count);
  return 0;
}
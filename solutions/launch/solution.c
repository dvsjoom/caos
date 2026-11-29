#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/wait.h>

int main(int argc, char *argv[]) {
  int fd[2];
  pipe(fd);
  if (fork() == 0) {
    int in = open(argv[2], O_RDONLY);
    dup2(in, 0);
    dup2(fd[1], 1);
    close(in);
    close(fd[0]);
    close(fd[1]);
    execlp(argv[1], argv[1], NULL);
    _exit(127);
  }
  close(fd[1]);
  char buf[4096];
  long total = 0;
  long n;
  while ((n = read(fd[0], buf, sizeof(buf))) > 0) {
    total += n;
  }
  close(fd[0]);
  wait(NULL);
  printf("%ld\n", total);
  return 0;
}

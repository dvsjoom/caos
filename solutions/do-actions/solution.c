#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>

int value;

void handler(int s) {
  signal(s, handler);
  if (s == SIGUSR1) {
    value++;
  } else if (s == SIGUSR2) {
    value = -value;
  } else {
    exit(0);
  }
  printf("%d\n", value);
  fflush(stdout);
}

int main(int argc, char *argv[]) {
  sscanf(argv[1], "%d", &value);
  signal(SIGUSR1, handler);
  signal(SIGUSR2, handler);
  signal(SIGTERM, handler);
  signal(SIGINT, handler);
  printf("%d\n", getpid());
  fflush(stdout);
  while (1) {
    pause();
  }
  return 0;
}
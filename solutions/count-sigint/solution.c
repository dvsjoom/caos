#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>

int count;

void handler(int s) {
  signal(s, handler);
  if (s == SIGINT) {
    count++;
  } else {
    printf("%d\n", count);
    fflush(stdout);
    exit(0);
  }
}

int main() {
  signal(SIGINT, handler);
  signal(SIGTERM, handler);
  printf("%d\n", getpid());
  fflush(stdout);
  while (1) {
    pause();
  }
  return 0;
}
#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdint.h>
#include <fcntl.h>
#include <unistd.h>

int main(int argc, char *argv[]) {
  int fd = open(argv[1], O_RDONLY);
  if (fd < 0) {
    return 1;
  }
  int32_t item[2];
  off_t pos = 0;
  while (pread(fd, item, 8, pos) == 8) {
    printf("%d ", item[0]);
    if (item[1] == 0) {
      break;
    }
    pos = (uint32_t)item[1];
  }
  close(fd);
  return 0;
}
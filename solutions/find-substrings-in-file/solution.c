#include <stdio.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/mman.h>
#include <sys/stat.h>

int main(int argc, char *argv[]) {
  if (argc < 3) {
    return 1;
  }
  int fd = open(argv[1], O_RDONLY);
  if (fd < 0) {
    return 1;
  }
  struct stat st;
  fstat(fd, &st);
  size_t size = st.st_size;
  size_t len = strlen(argv[2]);
  if (size == 0 || len == 0 || len > size) {
    close(fd);
    return 0;
  }
  char *data = mmap(NULL, size, PROT_READ, MAP_PRIVATE, fd, 0);
  if (data == MAP_FAILED) {
    close(fd);
    return 1;
  }
  for (size_t i = 0; i + len <= size; i++) {
    if (memcmp(data + i, argv[2], len) == 0) {
      printf("%zu ", i);
    }
  }
  munmap(data, size);
  close(fd);
  return 0;
}

#include <fcntl.h>
#include <unistd.h>

int main(int argc, char *argv[]) {
  int in = open(argv[1], O_RDONLY);
  if (in < 0) {
    return 1;
  }
  int digits = open(argv[2], O_WRONLY | O_CREAT | O_TRUNC, 0644);
  if (digits < 0) {
    return 2;
  }
  int other = open(argv[3], O_WRONLY | O_CREAT | O_TRUNC, 0644);
  if (other < 0) {
    return 2;
  }
  char buf[4096], d[4096], o[4096];
  ssize_t n;
  while ((n = read(in, buf, sizeof(buf))) > 0) {
    int nd = 0, no = 0;
    for (int i = 0; i < n; i++) {
      if (buf[i] >= '0' && buf[i] <= '9') {
        d[nd++] = buf[i];
      } else {
        o[no++] = buf[i];
      }
    }
    if (write(digits, d, nd) != nd || write(other, o, no) != no) {
      return 3;
    }
  }
  if (n < 0) {
    return 3;
  }
  close(in);
  close(digits);
  close(other);
  return 0;
}

#define _POSIX_C_SOURCE 200809L
#include <stdlib.h>
#include <stdint.h>
#include <fcntl.h>
#include <unistd.h>

#define CHUNK 65536
#define BUF 4096

int src_fd;
long rpos[2];
long rend[2];
int32_t rbuf[2][BUF];
int rcount[2];
int rindex[2];

int dst_fd;
long wpos;
int32_t wbuf[BUF];
int wcount;

int32_t chunk[CHUNK];

int cmp(const void *a, const void *b) {
  int32_t x = *(const int32_t *)a;
  int32_t y = *(const int32_t *)b;
  if (x < y) {
    return -1;
  }
  if (x > y) {
    return 1;
  }
  return 0;
}

int get(int r, int32_t *x) {
  if (rindex[r] == rcount[r]) {
    if (rpos[r] >= rend[r]) {
      return 0;
    }
    long k = rend[r] - rpos[r];
    if (k > BUF) {
      k = BUF;
    }
    pread(src_fd, rbuf[r], k * 4, rpos[r] * 4);
    rcount[r] = k;
    rindex[r] = 0;
    rpos[r] += k;
  }
  *x = rbuf[r][rindex[r]++];
  return 1;
}

void put(int32_t x) {
  wbuf[wcount++] = x;
  if (wcount == BUF) {
    pwrite(dst_fd, wbuf, BUF * 4, wpos * 4);
    wpos += BUF;
    wcount = 0;
  }
}

void merge(long start, long mid, long end) {
  rpos[0] = start;
  rend[0] = mid;
  rpos[1] = mid;
  rend[1] = end;
  rcount[0] = rindex[0] = 0;
  rcount[1] = rindex[1] = 0;
  wpos = start;
  wcount = 0;
  int32_t x, y;
  int hx = get(0, &x);
  int hy = get(1, &y);
  while (hx || hy) {
    if (hx && (!hy || x <= y)) {
      put(x);
      hx = get(0, &x);
    } else {
      put(y);
      hy = get(1, &y);
    }
  }
  pwrite(dst_fd, wbuf, wcount * 4, wpos * 4);
}

int main(int argc, char *argv[]) {
  int orig = open(argv[1], O_RDWR);
  long n = lseek(orig, 0, SEEK_END) / 4;
  for (long i = 0; i < n; i += CHUNK) {
    long k = n - i < CHUNK ? n - i : CHUNK;
    pread(orig, chunk, k * 4, i * 4);
    qsort(chunk, k, 4, cmp);
    pwrite(orig, chunk, k * 4, i * 4);
  }
  int tmp = open("tmp.dat", O_RDWR | O_CREAT | O_TRUNC, 0644);
  src_fd = orig;
  dst_fd = tmp;
  for (long w = CHUNK; w < n; w *= 2) {
    for (long i = 0; i < n; i += 2 * w) {
      long mid = i + w < n ? i + w : n;
      long end = i + 2 * w < n ? i + 2 * w : n;
      merge(i, mid, end);
    }
    int t = src_fd;
    src_fd = dst_fd;
    dst_fd = t;
  }
  if (src_fd != orig) {
    for (long i = 0; i < n; i += CHUNK) {
      long k = n - i < CHUNK ? n - i : CHUNK;
      pread(src_fd, chunk, k * 4, i * 4);
      pwrite(orig, chunk, k * 4, i * 4);
    }
  }
  close(tmp);
  unlink("tmp.dat");
  close(orig);
  return 0;
}
#include <stddef.h>
#include <sys/mman.h>
#include <sys/stat.h>

#define HEADER (2 * sizeof(size_t))

static char *base = NULL;
static size_t total = 0;

static size_t *next_block(size_t *b) {
  char *next = (char *)b + HEADER + b[0];
  if (next >= base + total) {
    return NULL;
  }
  return (size_t *)next;
}

void myalloc_initialize(int fd) {
  struct stat st;
  fstat(fd, &st);
  total = st.st_size;
  base = mmap(NULL, total, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
  if (base == MAP_FAILED) {
    base = NULL;
    total = 0;
    return;
  }
  size_t *first = (size_t *)base;
  first[0] = total - HEADER;
  first[1] = 0;
}

void myalloc_finalize() {
  if (base) {
    munmap(base, total);
  }
  base = NULL;
  total = 0;
}

void *my_malloc(size_t size) {
  if (!base || size == 0) {
    return NULL;
  }
  size = (size + 7) / 8 * 8;
  size_t *best = NULL;
  for (size_t *b = (size_t *)base; b; b = next_block(b)) {
    if (!b[1] && b[0] >= size && (!best || b[0] < best[0])) {
      best = b;
    }
  }
  if (!best) {
    return NULL;
  }
  if (best[0] >= size + HEADER + 8) {
    size_t *rest = (size_t *)((char *)best + HEADER + size);
    rest[0] = best[0] - size - HEADER;
    rest[1] = 0;
    best[0] = size;
  }
  best[1] = 1;
  return (char *)best + HEADER;
}

void my_free(void *ptr) {
  if (!base || !ptr) {
    return;
  }
  size_t *b = (size_t *)((char *)ptr - HEADER);
  b[1] = 0;
  size_t *cur = (size_t *)base;
  while (cur) {
    size_t *next = next_block(cur);
    if (next && !cur[1] && !next[1]) {
      cur[0] += HEADER + next[0];
    } else {
      cur = next;
    }
  }
}
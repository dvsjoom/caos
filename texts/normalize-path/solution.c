void normalize_path(char *path) {
  char *src = path;
  char *dst = path;

  while (*src) {
    if (*src == '/') {
      *dst++ = *src++;

      while (*src == '/')
        src++;
    } else if (*src == '.' && src[1] == '/') {
      src += 2;
    } else if (*src == '.' && src[1] == '.' && (src[2] == '/' || src[2] == '\0')) {
      if (dst > path && dst[-1] == '/')
        dst--;

      while (dst > path && dst[-1] != '/')
        dst--;

      if (src[2] == '/')
        src += 3;
      else
        src += 2;
    } else {
      *dst++ = *src++;
    }
  }

  if (dst > path + 1 && dst[-1] == '/')
    dst--;

  *dst = '\0';
}
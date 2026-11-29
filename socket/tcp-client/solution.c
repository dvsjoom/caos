#include <stdlib.h>
#include <stdio.h>
#include <stdint.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

int main(int argc, char *argv[]) {
  int s = socket(AF_INET, SOCK_STREAM, 0);
  struct sockaddr_in addr;
  addr.sin_family = AF_INET;
  addr.sin_port = htons(atoi(argv[2]));
  inet_pton(AF_INET, argv[1], &addr.sin_addr);
  if (connect(s, (struct sockaddr *)&addr, sizeof(addr)) < 0)
    return 1;

  int32_t num;
  while (scanf("%d", &num) == 1) {
    if (send(s, &num, 4, 0) != 4)
      return 0;
    int32_t res;
    if (recv(s, &res, 4, MSG_WAITALL) != 4)
      return 0;
    printf("%d ", res);
    fflush(stdout);
  }
  close(s);
  return 0;
}
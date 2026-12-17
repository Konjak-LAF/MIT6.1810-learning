#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

void prime(int last_p[2]) {
  int pr, x, n;
  int p[2];
  close(last_p[1]);
  n = read(last_p[0], &pr, 4);
  if (n == 0) {
    close(last_p[0]);    // NOTE !!!
    return;
  }
  if (n < 0) {
    exit(1);
  }
  printf("prime %d\n", pr);

  if (pipe(p) < 0) {
    exit(1);
  }
  if (fork() == 0) {
    close(last_p[0]); // NOTE the position: before call recursive!!!
    prime(p);
    exit(0);
  }
  close(p[0]);
  while ((n = read(last_p[0], &x, 4)) > 0) {
    if (x % pr != 0) {
      write(p[1], &x, 4);
    }
  }
  close(last_p[0]);
  close(p[1]);
  wait(0);
  exit(0);
}
int main(int argc, char *argv[]) {
  int p[2];

  if (pipe(p) < 0) {
    exit(1);
  }
  if (fork() == 0) {
    prime(p);
    exit(0);
  }
  close(p[0]);
  for (int i = 2; i <= 280; i++) {
    write(p[1], &i, 4);
  }
  close(p[1]);
  wait(0);
  exit(0);
}

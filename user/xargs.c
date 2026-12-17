#include "kernel/types.h"
#include "kernel/stat.h"
#include "kernel/param.h"
#include "user/user.h"


int main(int argc, char *argv[]) {
  if (argc < 2) {
    fprintf(2, "Usage: xargs <cmd> ...\n");
    exit(1);
  }
  int n;
  char *a[MAXARG];
  char ch;
  char buf[512];
  for (int i = 1 ; i < argc; i++) {
    a[i - 1] = argv[i];
  }
  int p = argc - 1;
  int len = 0;
  while ((n = read(0, &ch, 1)) > 0) {
    if (n == 1) {
      if (ch == ' ' || ch == '\n' || ch == '\r') {
        if (len) {
          a[p] = malloc(len);
          memcpy(a[p], buf, len);
          p++;
        }
        len = 0;
      } else {
        buf[len++] = ch;
      }
    } else {
      fprintf(2, "read err");
      exit(1);
    }
    if (ch == '\n') {
      a[p] = 0;
      if (fork() == 0) {
        exec(a[0], a);
        fprintf(2, "exec fail");
        exit(1);
      }
      wait(0);
      p = argc - 1;
    }
  }
  exit(0);
}

#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"


int main(int argc, char *argv[]) {
  int n;
  char ch;
  int p1[2];
  int p2[2];
  if (pipe(p1) < 0) { // parent --> child
    exit(1);
  }
  if (pipe(p2) < 0) { // child --> parent
    exit(1);
  }
  if (fork() == 0) { // child
    close(p1[1]);
    close(p2[0]);
    n = read(p1[0], &ch, 1);
    if (n != 1) {
      fprintf(2, "fail to read in child");
      exit(1);
    }
    printf("child %d %d\n", n, ch);
    printf("%d: received ping\n", getpid());
    n = write(p2[1], &ch, 1);
    if (n != 1) {
      fprintf(2, "fail to write in child");
      exit(1);
    }
    close(p1[0]);
    close(p2[1]);
  } else {          // parent
    close(p1[0]);
    close(p2[1]);
    n = write(p1[1], "@", 1);
    if (n != 1) {
      fprintf(2, "fail to write in parent");
      exit(1);
    }
    n = read(p2[0], &ch, 1);   
    
    if (n != 1) {
      fprintf(2, "fail to read in parent");
      exit(1);
    }
    printf("parent %d %d\n", n, ch);
    printf("%d: received pong\n", getpid());
    close(p1[1]);
    close(p2[0]);
    wait(0);
  }
  exit(0);
}

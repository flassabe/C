#include <sys/file.h>
#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>
#include <stdlib.h>

#define P1_WORD "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa\n"
#define P2_WORD "bbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbb\n"

void process1() {
  int fd = open("test.out", O_WRONLY | O_CREAT | O_APPEND, 00660);
  if (fd == -1) {
    printf("[P1] Could not open file\n");
    exit(-1);
  }
  for (int i=0; i<10; ++i) {
    flock(fd, LOCK_EX);
    usleep(150000);
    for (int i=0; i<5; ++i)
      write(fd, P1_WORD, strlen(P1_WORD));
    flock(fd, LOCK_UN);
    usleep(100);
  }
  close(fd);
}

void process2() {
  int fd = open("test.out", O_WRONLY | O_CREAT | O_APPEND, 00660);
  if (fd == -1) {
    printf("[P2] Could not open file\n");
    exit(-1);
  }
  for (int i=0; i<10; ++i) {
    flock(fd, LOCK_EX);
    usleep(100000);
    for (int i=0; i<5; ++i)
      write(fd, P2_WORD, strlen(P2_WORD));
    flock(fd, LOCK_UN);
    usleep(100);
  }
  close(fd);
  exit(0);
}

// Variante du sujet : les processus sont lancés depuis le main au lieu
// de l'être depuis le shell.

int main() {
  if (fork())
    process1();
  else
    process2();
  sync();
  return 0;
}

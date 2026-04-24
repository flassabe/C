#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <fcntl.h>

#define STR_LEN 512

int main() {
  int my_fifo_fd = open("my_fifo", O_WRONLY);
  while (1) {
    char buffer[STR_LEN];
    fgets(buffer, STR_LEN, stdin);
    if (strlen(buffer) > 1) {
      buffer[strlen(buffer)] = '\0';
      write(my_fifo_fd, buffer, strlen(buffer)+1);
    } else {
      write(my_fifo_fd, buffer, 0);
      break;
    }
  }
  close(my_fifo_fd);
  return 0;
}

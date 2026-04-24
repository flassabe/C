#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include <fcntl.h>

#define STR_LEN 512

int main() {
  char fifo_name[] = "my_fifo";
  mkfifo(fifo_name, 0666);
  int my_fifo_fd = open(fifo_name, O_RDONLY);
  while (1) {
    char buffer[STR_LEN];
    if (read(my_fifo_fd, buffer, STR_LEN) > 0) {
      printf("Received: %s\n", buffer);
    } else {
      break;
    }
  }
  close(my_fifo_fd);
  return 0;
}

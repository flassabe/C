#include <stdio.h>
#include <sys/stat.h>
#include <unistd.h>
#include <string.h>
#include <stdbool.h>
#include <errno.h>

int main(int argc, char *argv[]) {
  if (argc != 2 && argc != 3) {
    printf("Usage: %s [-p] TARGET_DIR\n", argv[0]);
    return -1;
  }

  char *target_dir = NULL;
  bool is_recursive = false;
  if (argc == 3) {
    if (strcmp(argv[1], "-p") == 0) {
      is_recursive = true;
      target_dir = argv[2];
    } else if (strcmp(argv[2], "-p") == 0) {
      target_dir = argv[1];
      is_recursive = true;
    } else {
      printf("Usage: %s [-p] TARGET_DIR\n", argv[0]);
      return -1;
    }
  }
  if (argc == 2) {
    target_dir = argv[1];
  }

  if (strlen(target_dir) == 0) {
    printf("Empty target directory name, abort\n");
    return -1;
  }

  if (target_dir[0] == '/') {
    chdir("/");
    ++target_dir; // ignore first '/'
  }

  int path_len = 0;
  for (int i=0; i<strlen(target_dir)-1; ++i) {
    if (target_dir[i] == '/' && target_dir[i+1] != '\0')
      ++path_len;
  }

  char *next_dir = strtok(target_dir, "/");
  if (path_len > 0) {
    for (int i=0; i<path_len; ++i) {
      if (!next_dir)
        break;
      printf("next_dir: %s\n", next_dir);
      int dir_exists = chdir(next_dir);
      if (dir_exists != 0 && !is_recursive) {
        printf("Path %s to target doesn't exist, abort\n", next_dir);
      } else if (dir_exists != 0 && is_recursive && errno == ENOENT) {
        if (mkdir(next_dir, S_IRWXU) == 0)
          chdir(next_dir);
        else if (errno = EACCES) {
          printf("Permission denied while creating %s\n", next_dir);
          return -1;
        }
      }
      next_dir = strtok(NULL, "/");
    }
  }

  if (next_dir) {
    if (mkdir(next_dir, S_IRWXU) != 0) {
      printf("Permission denied while creating %s\n", next_dir);
      return -1;
    }
  }

  return 0;
}

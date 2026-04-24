#include <sys/stat.h>
#include <stdio.h>
#include <dirent.h>
#include <sys/types.h>
#include <string.h>
#include <unistd.h>

void remove_dir(char *dir_name) {
  DIR *dir = opendir(dir_name);
  if (!dir)
    return;
  struct dirent *entry = readdir(dir);
  while (entry) {
    if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0) {
      entry = readdir(dir);
      continue;
    }
    if (entry->d_type == DT_DIR) {
      char path[4096];
      strcpy(path, dir_name);
      strcat(path, "/");
      strcat(path, entry->d_name);
      remove_dir(path);
    } else {
      char path[4096];
      strcpy(path, dir_name);
      strcat(path, "/");
      strcat(path, entry->d_name);
      remove(path);
    }
    entry = readdir(dir);
  }
  rmdir(dir_name);
}

int main(int argc, char *argv[]) {
  if (argc == 2) {
    if (rmdir(argv[1]) == -1) {
      printf("Error when removing directory %s\n", argv[1]);
      return -1;
    }
    return 0;
  }

  if (argc == 3) {
    if (strcmp(argv[1], "-r") == 0)
      remove_dir(argv[2]);
    else if (strcmp(argv[2], "-r") == 0)
      remove_dir(argv[1]);
  }
  return 0;
}

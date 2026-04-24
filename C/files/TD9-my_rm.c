#include <stdio.h>
#include <sys/stat.h>

void remove_file(char *filename) {
  struct stat fileinfo;
  int res = lstat(filename, &fileinfo);
  if (res == -1) {
    printf("Cannot remove file %s, not accessible\n", filename);
    return;
  }
  if (S_ISREG(fileinfo.st_mode) || S_ISFIFO(fileinfo.st_mode) || S_ISLNK(fileinfo.st_mode))
    if (remove(filename) == -1)
      printf("Could not remove file %s\n", filename);
}

int main(int argc, char *argv[]) {
  for (int i=1; i<argc; ++i)
    remove_file(argv[i]);
  return 0;
}

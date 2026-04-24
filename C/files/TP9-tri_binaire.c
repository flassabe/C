#include <stdio.h>
#include <sys/stat.h>

void slow_sort(char *filename) {
  FILE *f = fopen(filename, "rb+");
  if (!f)
    return;
  struct stat filestat;
  if (lstat(filename, &filestat) == -1)
    return;
  if (filestat.st_size % sizeof(unsigned long long) != 0)
    return;
  int nb_elements = filestat.st_size / sizeof(unsigned long long);
  int current_offset = 0; // Offset where the lowest value will be copied to
  int min_offset;
  unsigned long long current_min, current_val, value_to_overwrite;
  for (int i=0; i<nb_elements-1; ++i) {
    current_offset = sizeof(unsigned long long) * i;
    fseek(f, current_offset, SEEK_SET);
    fread((char *) &current_min, sizeof(unsigned long long), 1, f);
    min_offset = current_offset;
    value_to_overwrite = current_min;
    for (int j=i+1; j<nb_elements; ++j) {
      fread((char *) &current_val, sizeof(unsigned long long), 1, f);
      if (current_val < current_min) {
        current_min = current_val;
        min_offset = sizeof(unsigned long long) * j;
      }
    }
    if (min_offset == current_offset)
      continue;
    fseek(f, current_offset, SEEK_SET);
    fwrite((char *) &current_min, sizeof(unsigned long long), 1, f);
    fseek(f, min_offset, SEEK_SET);
    fwrite((char *) &value_to_overwrite, sizeof(unsigned long long), 1, f);
  }
  fclose(f);
}

int main(int argc, char *argv[]) {
  if (argc == 2)
    slow_sort(argv[1]);
  return 0;
}

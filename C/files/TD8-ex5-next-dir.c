#include <dirent.h>
#include <stdio.h>
#include <string.h>

struct dirent *next_dir(DIR *dir) {
  if (!dir)
    return NULL;
	struct dirent *entry = readdir(dir);
	if (!entry)
    return NULL;
  while (entry) {
    if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0
      || entry->d_type != DT_DIR)
      entry = readdir(dir);
    else
      break;
  }
	return entry;
}

int main(int argc, char *argv[]) {
	if (argc != 2)
		return -1;
	
	DIR *dir = opendir(argv[1]);
	if (!dir)
		return -1;
	struct dirent *entry;
	while ((entry = next_dir(dir)) != NULL) {
		printf("%s\n", entry->d_name);
	}
	
	closedir(dir);
	return 0;
}

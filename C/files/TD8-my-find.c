#include <stdio.h>
#include <sys/types.h>
#include <dirent.h>
#include <string.h>
#include <sys/stat.h>

#define MAX_HANDLED_PATH_LENGTH 4096

void my_find(char *needle, char *haystack);

int main(int argc, char *argv[]) {
	if (argc == 3) {
		my_find(argv[2], argv[1]);
	} else {
		printf("Usage: %s path filename\n", argv[0]);
	}
	return 0;
}

void my_find(char *needle, char *haystack) {
	DIR *directory = opendir(haystack);
	if (directory) {
		struct dirent *current_entry;
		struct stat current_stat;
		while ((current_entry = readdir(directory)) != NULL) {
			if (strcmp(current_entry->d_name, ".") == 0 || strcmp(current_entry->d_name, "..") == 0)
				continue;
			if (strcmp(current_entry->d_name, needle) == 0) {
				printf("%s/%s\n", haystack, needle);
			}
			char new_path[MAX_HANDLED_PATH_LENGTH];
			if (snprintf(new_path, MAX_HANDLED_PATH_LENGTH, "%s/%s", haystack, current_entry->d_name) < MAX_HANDLED_PATH_LENGTH) {
				if (lstat(new_path, &current_stat) != -1) {
					if (S_ISDIR(current_stat.st_mode)) {
						my_find(needle, new_path);
					}
				}
			}
		}
		closedir(directory);
	}
}

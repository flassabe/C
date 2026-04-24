#include <stdio.h>
#include <sys/types.h>
#include <dirent.h>
#include <string.h>

void my_ls(char *path) {
	DIR *directory = opendir(path);
	if (!directory) {
		printf("%s is not a valid path\n", path);
		return;
	} else {
		struct dirent *current_entry;
		while ((current_entry = readdir(directory)) != NULL)
			if (strcmp(current_entry->d_name, ".") && strcmp(current_entry->d_name, ".."))
				printf("%s\n", current_entry->d_name);
		closedir(directory);
	}
}

int main(int argc, char *argv[]) {
	if (argc == 2) {
		my_ls(argv[1]);
	} else {
		my_ls(".");
	}
	return 0;
}

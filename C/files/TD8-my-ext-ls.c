#include <stdio.h>
#include <sys/types.h>
#include <dirent.h>
#include <string.h>
#include <sys/stat.h>

void my_ls(char *path);
void stat_file(char *path);

int main(int argc, char *argv[]) {
	if (argc == 2) {
		my_ls(argv[1]);
	} else {
		my_ls(".");
	}
	return 0;
}

void my_ls(char *path) {
	DIR *directory = opendir(path);
	if (!directory) {
		printf("%s is not a valid path\n", path);
		return;
	} else {
		struct dirent *current_entry;
		while ((current_entry = readdir(directory)) != NULL)
			if (strcmp(current_entry->d_name, ".") && strcmp(current_entry->d_name, ".."))
				stat_file(current_entry->d_name);
		closedir(directory);
	}
}

void stat_file(char *path) {
	struct stat file_stat;
	if (stat(path, &file_stat) == -1) {
		printf("Can not collect stat for %s\n", path);
	} else {
		if (S_ISLNK(file_stat.st_mode))
			printf("link  %s\n", path);
		else if (S_ISREG(file_stat.st_mode))
			printf("reg   %s\n", path);
		else if (S_ISDIR(file_stat.st_mode))
			printf("dir   %s\n", path);
		else if (S_ISCHR(file_stat.st_mode))
			printf("char  %s\n", path);
		else if (S_ISBLK(file_stat.st_mode))
			printf("block %s\n", path);
		else if (S_ISFIFO(file_stat.st_mode))
			printf("fifo  %s\n", path);
		else if (S_ISSOCK(file_stat.st_mode))
			printf("sock  %s\n", path);
	}
}

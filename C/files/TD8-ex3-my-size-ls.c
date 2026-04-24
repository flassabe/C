#include <stdio.h>
#include <sys/types.h>
#include <dirent.h>
#include <string.h>
#include <sys/stat.h>
#include <math.h>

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
		char prefixes[] = {' ', 'k', 'M', 'G', 'T', 'P', 'E', 0};
		double size_si=file_stat.st_size, size_bin=file_stat.st_size;
		int i, j;
		for (i=0; i<6; ++i)
			if (size_si / pow(10.0, (double) (i*3)) < 1.0) {
				size_si = size_si / pow(10.0, (double) ((i-1)*3));
				break;
			}
		for (j=0; j<6; ++j)
			if (size_bin / pow(1024.0, (double) j) < 1.0) {
				size_bin = size_bin / pow(1024.0, (double) (j-1));
				break;
			}
		printf("%s %d", path, file_stat.st_size);
		if (file_stat.st_size >= 1000)
			printf(" %0.2lf%co", size_si, prefixes[i-1]);
		if (file_stat.st_size >= 1024)
			printf(" %0.2lf%cio", size_bin, prefixes[i-1]);
		printf("\n");
	}
}

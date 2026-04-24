#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int count_separators(char *str, char sep);
char **split(char *str, char sep);

int main(int argc, char *argv[]) {
	if (argc != 2) {
		printf("Usage: %s CSV_string\n", argv[0]);
		return 1;
	}
	int nb_fields = count_separators(argv[1], ';')+1;
	char **fields = split(argv[1], ';');
	for (int i=0; i<nb_fields; ++i) {
		printf("%s ", fields[i]);
		free(fields[i]);
	}
	printf("\n");

	free(fields);
	return 0;
}

int count_separators(char *str, char sep) {
	int separators_count = 0;
	for (int i=0; i<strlen(str); ++i)
		if (str[i] == sep)
			++separators_count;
	return separators_count;
}

char **split(char *str, char sep) {
	int sep_cnt = count_separators(str, ';');
	char **fields = malloc(sizeof(char*) * (sep_cnt+1));
	char sep_str[2];
	sep_str[0] = sep; sep_str[1] = '\0';
	char *current_field = strtok(str, sep_str);
	int i = 0;
	while (current_field) {
		fields[i] = malloc(sizeof(char) * strlen(current_field));
		strcpy(fields[i], current_field);
		++i;
		current_field = strtok(NULL, sep_str);
	}
	return fields;
}

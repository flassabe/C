#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int is_less(char *a, char *b) {
	if (strlen(a) < strlen(b))
		return 1;
	if (strlen(a) == strlen(b) && strcmp(a, b) < 0)
		return 1;
	return 0;
}

int main(int argc, char *argv[]) {
	if (argc == 1) // None to sort
		return 0;

	if (argc == 2) { // Only one element: no sorting
		printf("%s\n", argv[1]);
		return 0;
	}

  char **ordered_args = malloc(sizeof(char *) * (argc - 1));
	ordered_args[0] = argv[1];
	int current_sorted_count = 1;

	for (int i=2; i<argc; ++i) {
		int j = 0;
		while(j<current_sorted_count && !is_less(argv[i], ordered_args[j])) ++j;
		if (j == current_sorted_count)
			ordered_args[j] = argv[i];
		else {
			for (int k=current_sorted_count; k>j; --k)
				ordered_args[k] = ordered_args[k-1];
			ordered_args[j] = argv[i];
		}
		++current_sorted_count;
	}

	for (int i=0; i<current_sorted_count; ++i)
		printf("%s ", ordered_args[i]);
	printf("\n");

	free(ordered_args);

	return 0;
}


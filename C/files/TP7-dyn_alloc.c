#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
	if (argc != 2) {
		printf("Usage: %s N\n", argv[0]);
		return 1;
	}
	char *end_ptr;
	int n = strtoul(argv[1], &end_ptr, 10);
	if (n <= 0 || *end_ptr != '\0') {
		printf("%s is not a strictly positive integer value\n", argv[1]);
		return 1;
	}

	int *array = malloc(sizeof(int) * n);
	for (int i=1; i<=n; ++i)
		array[i-1] = i;

	// Display array to check
	for (int i=0; i<n; ++i)
		printf("%d ", array[i]);
	printf("\n");
	free(array);
	return 0;
}

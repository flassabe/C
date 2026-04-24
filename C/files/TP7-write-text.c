#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char *argv[]) {
	int width = 4;
	if (argc == 2)
		width = atoi(argv[1]);
	int string_size = 2 * width + 1;
	FILE *f = fopen("losange.txt", "w");
	if (!f)
		return 1;

	char *buffer = malloc(sizeof(char) * (string_size));
	memset(buffer, (int) ' ', string_size-2);
	buffer[string_size-1] = '\0';
	buffer[string_size-2] = '\n';
	for (int i=0; i<width; ++i) {
		buffer[string_size/2-1-i] = '*';
		buffer[string_size/2-1+i] = '*';
		fprintf(f, "%s", buffer);
	}
	for (int i=width-2; i>=0; --i) {
		buffer[string_size/2-2-i] = ' ';
		buffer[string_size/2+i] = ' ';
		fprintf(f, "%s", buffer);
	}

	free(buffer);
	fclose(f);
	return 0;
}

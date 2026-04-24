#include <stdio.h>

#define BUFFER_SIZE 150

int main(int argc, char *argv[]) {
	if (argc == 1) {
		printf("Usage: %s file\n", argv[0]);
		return 1;
	}
	
  FILE *f = fopen(argv[1], "r"); // Open in text mode, for reading
  if (!f) return 1;
  char buffer[BUFFER_SIZE];
  while (fgets(buffer, BUFFER_SIZE, f)) {
  	printf("%s", buffer);
  }
  fclose(f); // Do not forget that to free file handle resources
  return 0;
}


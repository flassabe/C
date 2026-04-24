#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
	char buffer[200];
  FILE *stream = stdin;

  if (argc == 2) {
    stream = fopen(argv[1], "r");
    if (!stream)
      exit(-1);
  }

	while (fgets(buffer, 200, stream)) {
		printf("%s", buffer);
	}

  if (stream != stdin) {
    fclose(stream);
  }

	return 0;
}

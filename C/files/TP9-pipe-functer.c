#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

typedef void (*ptr_function)(char);

void make_caps(char c) {
  putc(toupper(c), stdout);
}

void make_min(char c) {
  putc(tolower(c), stdout);
}

void make_hex(char c) {
  if (isprint(c)) {
    printf("%02x ", (unsigned char) c);
  } else {
    putc(c, stdout);
  }
}

void remove_lines(char c) {
  if (c != '\n')
    putc(c, stdout);
}

int main(int argc, char *argv[]) {
  ptr_function my_func = remove_lines; // Use any callback you need
	char buffer[200];
  FILE *stream = stdin;

  if (argc == 2) {
    stream = fopen(argv[1], "r");
    if (!stream)
      exit(-1);
  }

  char c;
  while ((c = fgetc(stdin)) != EOF)
    my_func(c);
//	while (fgets(buffer, 200, stream)) {
//		for (size_t i=0; i<strlen(buffer); ++i) {
//      my_func(buffer[i]);
//    }
//	}

  if (stream != stdin) {
    fclose(stream);
  }

	return 0;
}

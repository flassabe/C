#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
  int char_count = 0;
  for (int i=1; i<argc; ++i) {
    char_count += strlen(argv[i]);
  }
  char *arguments = malloc(sizeof(char) * char_count + 1);
  if (!arguments)
    return 1;

  arguments[0] = '\0';
  for (int i=1; i<argc; ++i) {
    strcat(arguments, argv[i]);
  }
  printf("Concat'd arguments: %s\n", arguments);

  free(arguments); // Do not forget this!
  return 0;
}

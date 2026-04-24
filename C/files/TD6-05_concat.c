#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 100

int min(size_t size1, int size2) {
  if (size1 < size2)
    return size1;
  return size2;
}

int main(int argc, char *argv[]) {
  char arguments[BUFFER_SIZE];
  int char_copied = 0;
  for (int i=1; i<argc; ++i) {
    int copiable_chars = min(strlen(argv[i]), BUFFER_SIZE-1-char_copied); // Max char count that can be copied
    if (copiable_chars == 0) // Can't copy further
      break;
    strncpy(&arguments[char_copied], argv[i], copiable_chars);
    char_copied += copiable_chars;
  }
  arguments[BUFFER_SIZE-1] = '\0';
  printf("100 chars from args: %s\n", arguments);
  return 0;
}

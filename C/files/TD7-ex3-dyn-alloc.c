#include <stdlib.h>
#include <stdio.h>

int main(int argc, char *argv[]) {
  if (argc != 2) {
    printf("Usage: %s <N>\n", argv[0]);
    return -1;
  }

  char *last_char_converted;
  int n = strtoul(argv[1], &last_char_converted, 10);
  if (*last_char_converted != '\0' || n <= 0) {
    printf("Argument provided is not a positive integer value\n");
    return -1;
  }

  int *values = malloc(sizeof (int) * n);
  if (!values) {
    printf("Could not allocate memory\n");
    return -1;
  }

  for (int i=0; i<n; ++i) {
    values[i] = i+1;
  }

  for (int i=0; i<n; ++i) {
    printf("%d ", values[i]);
  }
  printf("\n");

  free(values); // Never forget to free malloc'ed memory!

  return 0;
}

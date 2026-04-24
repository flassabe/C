#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DEFAULT_ELEMENTS_COUNT 10

int main(int argc, char *argv[]) {
  unsigned int elements_to_generate = DEFAULT_ELEMENTS_COUNT;
  srand(time(NULL));
  if (argc == 1 || argc > 3) {
    printf("Usage: %s output_file <number of elements>\n", argv[0]);
    return -1;
  }
  if (argc == 3) {
    char *end = NULL;
    unsigned int param = strtoul(argv[2], &end, 10);
    if (*end == '\0') // Conversion went up to the end of string
      elements_to_generate = param;
  }

  FILE *f = fopen(argv[1], "wb");
  if (!f) {
    printf("Could not open file %s\n", argv[1]);
    return -1;
  }

  for (unsigned int i=0; i<elements_to_generate; ++i) {
    int val = rand();
    fwrite(&val, sizeof(int), 1, f);
  }

  fclose(f);

  return 0;
}

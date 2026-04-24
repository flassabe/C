#include <stdio.h>
#include <getopt.h>

int main(int argc, char *argv[]) {
  int opt = 0;
  while ((opt = getopt(argc, argv, "oa:b::")) != -1) {
    switch (opt) {
      case 'o':
        printf("Option 'o', no argument expected\n");
      break;
      case 'a':
        printf("Option 'a', mandatory argument=%s\n", optarg);
      break;
      case 'b':
        if (optarg) { // There is an argument (written as -bazerty, without space)
          printf("Option 'b' with optional arg=%s\n", optarg);
          break;
        }
        if (optind == argc || (optind < argc && argv[optind][0] == '-')) { // No argument: -b is last on command line, or next entry starts with '-'
          printf("Option 'b' with no argument\n");
          break;
        }
        if (optind < argc && argv[optind][0] != '-') { // There is a next entry, and it is not an option: this is -b's argument
          printf("Option 'b' with optional argument=%s\n", argv[optind]);
          ++optind;
          break;
        }
      break;
      default:
        printf("Wrong option or missing argument for option\n");
    }
  }
  if (optind < argc) {
    printf("Remaining program arguments:");
    for (int i=optind; i<argc; ++i) {
      printf(" %s", argv[i]);
    }
    printf("\n");
  }
  return 0;
}

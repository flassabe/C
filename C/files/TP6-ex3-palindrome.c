#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>

char *next_char(char *ptr);
char *previous_char(char *ptr, char *str_begin);

int main(int argc, char *argv[]) {
	if (argc != 2) {
		printf("Usage: %s \"your sentence here\"\n", argv[0]);
		return 1;
	}
	char *ptr_fwd = argv[1];
	char *ptr_back = &argv[1][strlen(argv[1])-1];
	bool is_anagram = true;

	if (!isalnum(*ptr_fwd)) ptr_fwd = next_char(ptr_fwd);
	if (!isalnum(*ptr_back)) ptr_back = previous_char(ptr_back, argv[1]);

	do {
		if (toupper(*ptr_fwd) != toupper(*ptr_back)) {
			is_anagram = false;
			break;
		}
		ptr_fwd = next_char(ptr_fwd);
		ptr_back = previous_char(ptr_back, argv[1]);
	} while (ptr_fwd < ptr_back);
	printf("\"%s\" is %san anagram.\n", argv[1], (is_anagram ? "" : "not "));
	return 0;
}

char *next_char(char *ptr) {
	do {++ptr;} while(!isalnum(*ptr) && *ptr != '\0');
	return ptr;
}

char *previous_char(char *ptr, char *str_begin) {
	do {--ptr;} while(!isalnum(*ptr) && ptr != str_begin);
	return ptr;
}


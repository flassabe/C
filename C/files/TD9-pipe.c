#include <stdio.h>
#include <string.h>
#include <ctype.h>

int main() {
	char buffer[200];

	while (fgets(buffer, 200, stdin)) {
		for (int i=0; i<strlen(buffer); ++i)
			buffer[i] = toupper(buffer[i]);
		printf("%s", buffer);
	}
	return 0;
}

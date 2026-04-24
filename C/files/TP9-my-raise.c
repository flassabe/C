#include <stdio.h>
#include <signal.h>
#include <string.h>

#define BUFFER_SIZE 150

volatile sig_atomic_t sigint_triggered = 0;

void sigint_handler(int signal) {
	sigint_triggered = 1;
}

int main(int argc, char *argv[]) {
	struct sigaction my_sigaction = {
		.sa_handler = sigint_handler,
		.sa_mask = SIGINT,
		.sa_flags = SA_RESETHAND,
    .sa_restorer = NULL
	};
	sigaction(SIGINT, &my_sigaction, NULL);
	FILE *f = fopen("dump.txt", "w");
	if (f) {
		char buffer[BUFFER_SIZE];
		while (!sigint_triggered) {
			scanf("%s", buffer);
			if (strcmp("END", buffer) == 0) {
				raise(SIGINT);
				buffer[0] = '\0';
			}
			fprintf(f, "%s", buffer);
		}
	}
	fclose(f);
	return 0;
}

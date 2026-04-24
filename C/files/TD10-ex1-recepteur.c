#include <sys/msg.h>
#include <sys/ipc.h>
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define STR_LEN 512

typedef struct {
	long mtype;
	char content[STR_LEN];
} message_t;

int main(int argc, char *argv[]) {
	key_t my_key = ftok("./ex1-emetteur", 25);
	int msg_id = msgget(my_key, 0666);

	if (msg_id < 0) {
		printf("Cannot open queue\n");
		exit(0);
	}
	
	message_t message;
	while (1) {
		msgrcv(msg_id, &message, sizeof(message.content), 52, 0);
		char *ptr = &message.content[0];
		while (*ptr != '\0') {
			*ptr = toupper(*ptr);
			++ptr;
		}
		message.mtype = 25;
		msgsnd(msg_id, &message, sizeof(message.content), 0);
	}
	return 0;
}

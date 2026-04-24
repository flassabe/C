#include <sys/msg.h>
#include <sys/ipc.h>
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

#define STR_LEN 512

typedef struct {
	long mtype;
	char content[STR_LEN];
} message_t;

void emetteur(char *queue_name) {
	key_t my_key = ftok(queue_name, 25);
	int msg_id = msgget(my_key, 0666 | IPC_CREAT);
	
	message_t message = { .mtype=52, };
	printf("Entrez un message: ");
	fflush(stdin);
	while (fgets(message.content, STR_LEN, stdin)) {
		msgsnd(msg_id, &message, sizeof(message.content), 0);
		if (strncmp(message.content, "EXIT", 4) == 0)
			break;
		msgrcv(msg_id, &message, sizeof(message.content), 25, 0);
		printf("%s", message.content);
		message.mtype = 52;
		printf("Entrez un message: ");
		fflush(stdin);
	}
	msgctl(msg_id, IPC_RMID, NULL);
}

void recepteur(char *queue_name) {
	key_t my_key = ftok(queue_name, 25);
	int msg_id = msgget(my_key, 0666);

	message_t message;
	while (1) {
		msgrcv(msg_id, &message, sizeof(message.content), 52, 0);
		if (strncmp(message.content, "EXIT", 4) == 0)
			exit(0);
		char *ptr = &message.content[0];
		while (*ptr != '\0') {
			*ptr = toupper(*ptr);
			++ptr;
		}
		message.mtype = 25;
		msgsnd(msg_id, &message, sizeof(message.content), 0);
	}
}

int main(int argc, char *argv[]) {
	if (fork()) {
		emetteur(argv[0]);
	} else {
		recepteur(argv[0]);
	}
	wait(NULL);
	return 0;
}

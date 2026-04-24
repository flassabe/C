#include <sys/msg.h>
#include <sys/ipc.h>
#include <stdio.h>
#include <string.h>

#define STR_LEN 512

typedef struct {
	long mtype;
	char content[STR_LEN];
} message_t;

int main(int argc, char *argv[]) {
	key_t my_key = ftok(argv[0], 25);
	int msg_id = msgget(my_key, 0666 | IPC_CREAT);
	
	printf("%s\n", argv[0]);
	message_t message = { .mtype=52, };
	printf("Entrez un message: ");
	fflush(stdin);
	while (fgets(message.content, STR_LEN, stdin)) {
		if (strncmp(message.content, "EXIT", 4) == 0)
			break;
		msgsnd(msg_id, &message, sizeof(message.content), 0);
		msgrcv(msg_id, &message, sizeof(message.content), 25, 0);
		printf("%s", message.content);
		message.mtype = 52;
		printf("Entrez un message: ");
		fflush(stdin);
	}
	msgctl(msg_id, IPC_RMID, NULL);
	return 0;
}

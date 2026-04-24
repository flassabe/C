#include <sys/msg.h>
#include <sys/ipc.h>
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

#define STR_LEN 512

typedef int (*operator)(int, int);

typedef struct {
  operator op;
  int arg1;
  int arg2;
} operation_t;

typedef struct {
	long mtype;
	operation_t operation;
} message_t;

int somme(int a, int b) {
  return a+b;
}

int soustraction(int a, int b) {
  return a-b;
}

int produit(int a, int b) {
  return a*b;
}

int division(int a, int b) {
  return a/b;
}

int modulo(int a, int b) {
  return a%b;
}

typedef struct {
  long mtype;
  int value;
} response_t;

void send_and_receive(operator op, int a, int b, int msg_id, char *op_str) {
  message_t message = {
    .mtype = 52,
    .operation = {
      .op = op,
      .arg1 = a,
      .arg2 = b,
    },
  };
  msgsnd(msg_id, &message, sizeof(operation_t), 0);
  response_t response;
  msgrcv(msg_id, &response, sizeof(int), 25, 0);
  printf("%s: %d\n", op_str, response.value);
}

void emetteur(char *queue_name) {
	key_t my_key = ftok(queue_name, 25);
	int msg_id = msgget(my_key, 0666 | IPC_CREAT);

  send_and_receive(somme, 7, 35, msg_id, "somme");
  send_and_receive(soustraction, 67, 25, msg_id, "soustraction");
  send_and_receive(produit, 6, 7, msg_id, "produit");
  send_and_receive(division, 85, 2, msg_id, "division");
  send_and_receive(modulo, 85, 43, msg_id, "modulo (=reste)");
	
  message_t m = {
    .mtype = 52,
    .operation = {
      .op=NULL,
    },
  };
  msgsnd(msg_id, &m, sizeof(operation_t), 0);

	msgctl(msg_id, IPC_RMID, NULL);
}

void recepteur(char *queue_name) {
	key_t my_key = ftok(queue_name, 25);
	int msg_id = msgget(my_key, 0666);

	message_t message;
  response_t response = { .mtype=25 };
	while (1) {
		msgrcv(msg_id, &message, sizeof(operation_t), 52, 0);
		if (message.operation.op == NULL)
			exit(0);
		response.value = message.operation.op(message.operation.arg1, message.operation.arg2);
		msgsnd(msg_id, &response, sizeof(int), 0);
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

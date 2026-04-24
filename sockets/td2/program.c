#include "getaddress.h"
#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <sys/socket.h>
// TODO: add relevant includes

#define BUFFER_SIZE 500

volatile sig_atomic_t sigint_triggered = 0;

void sigint_handler(int sig) {
	// TODO: handle SIGINT signal
}

int main(int argc, char *argv[]) {
  struct sigaction my_sigaction;
  struct addrinfo *r = get_addr_info(argc, argv);
  int sockfd;
  char buffer[BUFFER_SIZE];
  // You may add other variables

  /*
   * Use the first element of the list to connect to a UDP listening socket (nc for instance)
   **/
  struct addrinfo *ptr = r;
  if (ptr) {
    /* Your code here */
    // TODO: Open socket
    // Loop while user doesn't hit Ctrl-C
    while (!sigint_triggered) {
	    // TODO: Wait for user input into buffer
	    // TODO: Send buffer to server
    }
  }
  
  freeaddrinfo(r);
  close(sockfd);

  return 0;
}

#include "getaddress.h"
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
  struct addrinfo *r = get_addr_info(argc, argv);

  /*
   * Go through all (if any) elements of r, and display address and port if it is IPv4 or IPv6
   **/
  struct addrinfo *ptr = r;
  while (ptr) {
    /* Your code here */
    ptr = ptr->ai_next;
  }
  
  freeaddrinfo(r);

  return 0;
}

#include "getaddress.h"
#include <stdio.h>
#include <string.h>

struct addrinfo *get_addr_info(int argc, char *argv[]) {
  struct addrinfo addr_info;
  memset(&addr_info, 0, sizeof(struct addrinfo));

  while ((opt = getopt(argc, argv, "lp:h:u46")) != -1) {
    switch (opt) {
      /*
       * Handle all options here: fill in correctly the addr_info structure
       * Do not forget to break after each case processing
       * Please refer to README.md instructions for each option definition
       * */
      /* Your code here */
    }
  }

  struct addrinfo *res = NULL;
  getaddrinfo(my_host, s_port, &addr_info, &res);

  return res;
}

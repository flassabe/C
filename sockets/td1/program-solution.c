#include "getaddress.h"
#include <getopt.h>
#include <string.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
  struct addrinfo *r = NULL;
  int opt;
  int is_server = 0;
  int is_udp = 0;
  ip_version v = IP_BOTH;
  char host[150] = "";
  unsigned short port = 0;

  while ((opt = getopt(argc, argv, "lp:h:u46")) != -1) {
    switch (opt) {
      case 'l':
        if (strcmp(host, "") == 0)
          is_server = 1;
      break;
      case 'u':
        is_udp = 1;
      break;
      case '4':
        if (v == IP_BOTH) v = IPv4;
      break;
      case '6':
        if (v == IP_BOTH) v = IPv6;
      break;
      case 'p':
        port = strtoul(optarg, NULL, 10);
      break;
      case 'h':
        strcpy(host, optarg);
        is_server = 0;
      break;
    }
  }

  r = get_addr_info(is_server, port, host, v, is_udp);
  if (r) {
    if (r->ai_addr->sa_family == AF_INET) {
        char ip4[INET_ADDRSTRLEN];
        struct sockaddr_in *sin_val = (struct sockaddr_in *) r->ai_addr;
        inet_ntop(AF_INET, &(sin_val->sin_addr), ip4, INET_ADDRSTRLEN);
        printf("Socket on address:port %s:%d\n", ip4, ntohs(sin_val->sin_port));
      } else if (r->ai_addr->sa_family == AF_INET6) {
        char ip6[INET6_ADDRSTRLEN];
        struct sockaddr_in6 *sin6_val = (struct sockaddr_in6 *) r->ai_addr;
        inet_ntop(AF_INET6, &(sin6_val->sin6_addr), ip6, INET6_ADDRSTRLEN);
        printf("Socket on [%s]:%d\n", ip6, ntohs(sin6_val->sin6_port));
      } else {
        printf("Not an IPv4 nor an IPv6\n");
      }
  }

  return 0;
}

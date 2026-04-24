#include "getaddress.h"
#include <stdio.h>
#include <string.h>

struct addrinfo *get_addr_info(int is_server, unsigned short port, char *host, ip_version ip_ver, int is_udp) {
  struct addrinfo addr_info;
  memset(&addr_info, 0, sizeof(struct addrinfo));

  if (is_server)
    addr_info.ai_flags = AI_PASSIVE;

  char s_port[6];
  sprintf(s_port, "%d", port);

  char *my_host;
  if (host == NULL || strcmp(host, "") == 0)
    my_host = NULL;
  else
    my_host = host;

  switch(ip_ver) {
    case IPv4:
      addr_info.ai_family = AF_INET;
    break;
    case IPv6:
      addr_info.ai_family = AF_INET6;
    break;
    default:
      addr_info.ai_family = AF_UNSPEC;
  }

  if (is_udp == 1)
    addr_info.ai_socktype = SOCK_DGRAM;
  else
    addr_info.ai_socktype = SOCK_STREAM;

  struct addrinfo *res = NULL;

  getaddrinfo(my_host, s_port, &addr_info, &res);

  if (res && res->ai_next) {
    struct addrinfo *p = res->ai_next;
    res->ai_next = NULL;
    freeaddrinfo(p);
  }

  return res;
}

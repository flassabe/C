#ifndef _GETADDR_H_
#define _GETADDR_H_

#include <sys/types.h>
#include <sys/socket.h>
#include <netdb.h>
#include <arpa/inet.h>

typedef enum {IPv4, IPv6, IP_BOTH} ip_version;

struct addrinfo *get_addr_info(int is_server, unsigned short port, char *host, ip_version ip_ver, int is_udp);

#endif

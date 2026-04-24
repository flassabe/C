#ifndef _GETADDR_H_
#define _GETADDR_H_

#include <sys/types.h>
#include <sys/socket.h>
#include <netdb.h>
#include <arpa/inet.h>
#include <getopt.h>
#include <string.h>
#include <unistd.h>

struct addrinfo *get_addr_info(int argc, char *argv[]);

#endif

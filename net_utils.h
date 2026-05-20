#ifndef NET_UTILS_H
#define NET_UTILS_H

#define MIN(a,b) (((a) < (b)) ? (a) : (b))

#include <stddef.h>  // For size_t

int recv_all(int sockfd, void *buffer, size_t length);
int send_all(int sockfd, const void *buffer, size_t length);

#endif
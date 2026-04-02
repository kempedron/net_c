#ifndef SOCKET_H
#define SOCKET_H

#include "../config.h"

typedef struct{
    int fd;
} net_socket_t;

int net_listen(int port, net_socket_t *server);
int net_accept(net_socket_t *server, net_socket_t *client);
int net_send_data(net_socket_t *sock, const char *data, int len);
void net_close(net_socket_t *sock);

#endif

#include "socket.h"
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>

int net_listen(int port, net_socket_t *server) {
    server->fd = socket(AF_INET, SOCK_STREAM, 0);

    struct sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(port);

    int opt = 1;
    setsockopt(server->fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    if (bind(server->fd, (struct sockaddr *)&addr, sizeof(addr)) < 0)
        return -1;

    return listen(server->fd, BACKLOG);
}

int net_accept(net_socket_t *server, net_socket_t *client) {
    client->fd = accept(server->fd, NULL, NULL);
    return client->fd;
}

int net_send_data(net_socket_t *sock, const char *data, int len) {
    return send(sock->fd, data, len, 0);
}

void net_close(net_socket_t *sock) {
    close(sock->fd);
}

#ifndef ROUTE_H
#define ROUTE_H

#include "../core/socket.h"
#include "../core/http.h"

typedef void (HandleFunc)(net_socket_t *sock,HTTPRequest *req);

typedef struct {
    char *path;
    HandleFunc *handle;
} Route;

void handle_func(const char *path, HandleFunc func);
void handle_request(HTTPRequest *req, net_socket_t *client);

#endif

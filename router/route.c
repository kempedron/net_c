#include "route.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "../core/response.h"

static Route *routes = NULL;
static int routes_count = 0;

void handle_func(const char *path, HandleFunc func) {
    Route *temp = realloc(routes, sizeof(Route) * (routes_count + 1));
    if (temp == NULL) {
        perror("realloc failed");
        return;
    }
    routes = temp;
    routes[routes_count].path = strdup(path);
    routes[routes_count].handle = func;
    routes_count++;
}

void handle_request(HTTPRequest *req, net_socket_t *client) {
    int found = 0;
    for (int i = 0; i < routes_count; i++) {
        if (strcmp(req->path, routes[i].path) == 0) {
            routes[i].handle(client,req);
            found = 1;
            return;
        }
    }
    if (!found) {
        send_404(client);
    }

    free_http_request(req);
}

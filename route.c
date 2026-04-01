#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "netlib.h"

typedef struct{
    char *path;
    char *filename;
} Route;


Route *routes = NULL;
int routers_count = 0;

void handle_func(const char* path,const char* filename){
    Route *templ = realloc(routes,sizeof(Route) * (routers_count + 1));
    if (templ == NULL){
        perror("realloc failed");
        return;
    }
    routes = templ;
    routes[routers_count].path = strdup(path);
    routes[routers_count].filename = strdup(filename);

    routers_count++;
}


void handle_request(HTTPRequest *req,net_socket_t *client) {
    for (int i = 0;i < routers_count; i++) {
        if (strcmp(req->path,routes[i].path) == 0) {
            net_send_html(client,routes[i].filename);
            return;
        }
    }
    send_404(client);
}

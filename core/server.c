#include "server.h"
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

void start_server(int port) {
    net_socket_t server, client;

    if (net_listen(port, &server) < 0) {
        perror("error starting server");
        exit(1);
    }

    printf("---server started on port: %d---\n", port);

    while (1) {
        if (net_accept(&server, &client) >= 0) {
            char buffer[BUFFER_SIZE] = {0};

            int valread = read(client.fd, buffer, BUFFER_SIZE);
            if (valread > 0) {
                HTTPRequest req;
                if (parse_http_request(buffer, &req) == HTTP_OK) {
                    printf("[%s] %s\n", req.method, req.path);
                    handle_request(&req, &client);
                }
            }
            net_close(&client);
        }
    }
}

#include "core/http.h"
#include "core/response.h"
#include "core/server.h"
#include <stdlib.h>
#include <stdio.h>

void main_page_handler(net_socket_t *sock,HTTPRequest *req) {

    net_send_file(sock, "templates/index.html");
}

void about_page_handler(net_socket_t *sock,HTTPRequest *req) {

    net_file file = get_data_from_file("templates/about.html");
    if (file.data == NULL){
        send_404(sock);
        return;
    }

    HTTPCookie cookie = {
        .name = "about",
        .value = "1",
        .max_life_time = 3600,
        .http_only = 1,
        .path = "/"
    };

    net_send_response(
        sock,
        file.data,
        file.lenght,
        MIME_HTML,
        &cookie,
        1
    );

    free(file.data);

}

void send_ico_handler(net_socket_t *sock,HTTPRequest *req) {
    net_send_file(sock, "C_ICON.ico");
}

int main() {
    handle_func("/", main_page_handler);
    handle_func("/about", about_page_handler);
    handle_func("/favicon.ico", send_ico_handler);

    start_server(8080);
    return 0;
}

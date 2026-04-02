#ifndef RESPONSE_H
#define RESPONSE_H

#include "../config.h"
#include "../core/socket.h"
#include "../core/http.h"
typedef struct {
    char *data;
    long lenght;
} net_file;

#define MIME_HTML "text/html"
#define MIME_TEXT "text/plain"
#define MIME_CSS  "text/css"
#define MIME_JS   "application/javascript"
#define MIME_PNG  "image/png"
#define MIME_JPG  "image/jpeg"
#define MIME_ICO  "image/x-icon"
#define MIME_JSON "application/json"

const char *get_mime_type(const char *filename);
net_file get_data_from_file(const char *filename);
void net_send_file(net_socket_t *sock, const char *filename);
void send_404(net_socket_t *client);
void net_send_response(net_socket_t *sock, const char *content, int content_len, const char *mime_type, HTTPCookie *cookies, int cookie_count);
#endif

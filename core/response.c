#include "response.h"
#include "http.h"
#include <sys/stat.h>
#include <sys/socket.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <unistd.h>

const char *get_mime_type(const char *filename) {
    const char *ext = strrchr(filename, '.');
    if (!ext) return MIME_TEXT;
    if (strcmp(ext, ".html") == 0) return MIME_HTML;
    if (strcmp(ext, ".css") == 0) return MIME_CSS;
    if (strcmp(ext, ".js") == 0) return MIME_JS;
    if (strcmp(ext, ".png") == 0) return MIME_PNG;
    if (strcmp(ext, ".jpg") == 0) return MIME_JPG;
    if (strcmp(ext, ".ico") == 0) return MIME_ICO;
    return MIME_TEXT;
}

net_file get_data_from_file(const char *filename) {
    net_file file = {0};
    struct stat st;

    if (stat(filename, &st) != 0){
        return file;
    }
    file.lenght = (long)st.st_size;

    char *buffer = malloc(file.lenght + 1);
    FILE *f = fopen(filename, "rb");
    if (f == NULL) {
        perror("Error opening file");
        return file;
    }
    fread(buffer, 1, file.lenght, f);
    buffer[file.lenght] = '\0';
    fclose(f);
    file.data = buffer;
    return file;
}

void net_send_file(net_socket_t *sock, const char *filename) {
    net_file file = get_data_from_file(filename);
    const char *mime_type = get_mime_type(filename);

    char header[256];
    int header_len = sprintf(header,
        "HTTP/1.1 200 OK\r\n"
        "Content-Type: %s\r\n"
        "Content-Length: %lu\r\n"
        "Connection: close\r\n"
        "\r\n",
        mime_type, file.lenght);

    send(sock->fd, header, header_len, 0);
    net_send_data(sock, file.data, file.lenght);
    free(file.data);
}

void send_404(net_socket_t *client) {
    const char *not_found = "HTTP/1.1 404 Not Found\r\nContent-Length: 9\r\n\r\nNot Found";
    send(client->fd, not_found, strlen(not_found), 0);
}

void net_send_response(net_socket_t *sock, const char *content, int content_len, const char *mime_type, HTTPCookie *cookies, int cookie_count){
    char header[1024] = {0};

    int offset = sprintf(header,
        "HTTP/1.1 200 OK\r\n"
        "Content-Type: %s\r\n"
        "Content-Length: %d\r\n"
        "Connection: close\r\n",
        mime_type, content_len
    );

    for (int i = 0;i < cookie_count; i++){
        char cookie_str[256];
        build_cookie_string(cookie_str, cookies[i]);
        strcat(header, cookie_str);
    }

    strcat(header,"\r\n");

    send(sock->fd,header,strlen(header),0);
    send(sock->fd,content,strlen(content),0);
}

#include "netlib.h"
#include "net_errors.h"
#include <asm-generic/socket.h>
#include <stdio.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <sys/stat.h>
#include <stdlib.h>
#include <string.h>

int net_listen(int port,net_socket_t *server) {
    server->fd  = socket(AF_INET, SOCK_STREAM, 0);

    struct sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(port);

    int opt = 1;
    setsockopt(server->fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    if (bind(server->fd, (struct sockaddr *)&addr,sizeof(addr)) < 0 ) return -1;

    return listen(server->fd, 10);
}

int net_accept(net_socket_t *server, net_socket_t *client){
    client->fd = accept(server->fd,NULL,NULL);
    return client->fd;
}

int net_send_data(net_socket_t *sock, const char *data, int len){
    return send(sock->fd,data,len,0);
}
void net_close(net_socket_t *sock){
    close(sock->fd);
}

html_file get_data_from_html(const char *filename){
    html_file hf;
    unsigned long file_size;
    struct stat st;
    if(stat(filename,&st) == 0) {
         file_size = (long)st.st_size;
    }

    char *buffer = malloc(file_size+1);

    FILE *f = fopen(filename,"rb");
    if (f == NULL) {
        perror("Ошибка открытия файла");
        return hf;
    }
    fread(buffer,1,file_size,f);
    buffer[file_size] = '\0';
    fclose(f);
    hf.data = buffer;
    hf.lenght = file_size;
    return hf;
}

void net_send_html(net_socket_t *sock,const char *filename){
    html_file html = get_data_from_html(filename);

    char header[256];
    int header_len = sprintf(header,
        "HTTP/1.1 200 OK\r\n"
        "Content-Type: text/html\r\n"
        "Content-Length: %lu\r\n"
        "Connection: close\r\n"
        "\r\n",
        html.lenght);

    send(sock->fd,header,header_len,0);
    net_send_data(sock, html.data,html.lenght);
    free(html.data);
}

int parse_http_request(const char *buffer, HTTPRequest *req){
    int items = sscanf(buffer, "%s %s %s", req->method,req->path,req->version);

    if (items < 2){
        return HTTP_ERR_INVALID_REQUEST;
    }

    char *cl = (char *)strstr(buffer,"Content-Length: ");
    if (cl) {
        sscanf(cl,"Content-Length: %d",&req->content_length);
    } else {
        req->content_length = 0;
    }
    return HTTP_OK;
}

void send_404(net_socket_t *client) {
    char *not_found = "HTTP/1.1 404 Not Found\r\nContent-Length: 9\r\n\r\nNot Found";
    send(client->fd,not_found,strlen(not_found),0);
}

void start_server(int port) {
    net_socket_t server,client;

    if (net_listen(port, &server) < 0){
        perror("error start server");
        exit(1);
    }

    printf("---server started on port: %d---\n",port);

    while(1){
        if(net_accept(&server,&client) >= 0){
            char buffer[2048] = {0};

            int valread = read(client.fd,buffer,2048);
            if (valread > 0){
                HTTPRequest req;
                if (parse_http_request(buffer, &req) == 0) {
                    printf("[%s] %s\n",req.method, req.path);
                    handle_request(&req, &client);
                }
            }
            net_close(&client);
        }
    }

}

#ifndef NETLIB_H
#define NETLIB_H



typedef struct{
    int fd;
} net_socket_t;

typedef struct {
    char* data;
    long lenght;
} html_file;

#define MAX_PATH 256
#define MAX_METHOD 8

typedef struct {
  char method[MAX_METHOD];
  char path[MAX_PATH];
  char version[16];
  int content_length;
} HTTPRequest;

int net_listen(int port,net_socket_t *server);
int net_accept(net_socket_t *server, net_socket_t *client);
int net_send_data(net_socket_t *sock,const char* data, int len);
html_file get_data_from_html(const char *filename);
void net_send_html(net_socket_t *sock,const char *filename);
void get_path();
int parse_http_request(const char* buffer,HTTPRequest *req);
void handle_func(const char* path, const char* filename);
void handle_request(HTTPRequest *req, net_socket_t *client);
void send_404(net_socket_t *client);
void net_close(net_socket_t* sock);
void start_server(int port);



#endif

#ifndef HTTP_H
#define HTTP_H

#include "../config.h"
#include "../core/socket.h"
#include <stddef.h>

typedef enum {
    HTTP_OK = 0,
    HTTP_ERR_CONNECTION_FAILED,
    HTTP_ERR_TIMEOUT,
    HTTP_ERR_TLS,
    HTTP_ERR_CONNECTION_CLOSED,
    HTTP_ERR_INVALID_URL,
    HTTP_ERR_INVALID_HEADER,
    HTTP_ERR_INVALID_REQUEST,
    HTTP_ERR_SERIALIZATION
} http_errors_t;

typedef struct {
    http_errors_t error;
    int http_status;
} http_responce_t;

typedef struct {
    char method[MAX_METHOD];
    char path[MAX_PATH];
    char version[16];
    int content_length;
    char* raw_cookie;
} HTTPRequest;

typedef struct{
    char *name;
    char *value;
    char *path;
    int max_life_time;
    int http_only;
} HTTPCookie;

int parse_http_request(const char *buffer, HTTPRequest *req);

char* get_header_value(const char *buffer,const char *header_name);

char* get_cookies(const char *buffer);

char* get_cookie(const HTTPRequest *req,const char *cookie_name);

void build_cookie_string(char *dest,HTTPCookie cookie);

void free_http_request(HTTPRequest *req);
#endif

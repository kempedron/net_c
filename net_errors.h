#ifndef NET_ERRORS_H
#define NET_ERRORS_H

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
} http_errors_t ;

typedef struct{
    http_errors_t error;
    int http_status;
} http_responce_t;

#endif

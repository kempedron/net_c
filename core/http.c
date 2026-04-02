#include "http.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int parse_http_request(const char *buffer, HTTPRequest *req) {
    int items = sscanf(buffer, "%s %s %s", req->method, req->path, req->version);

    if (items < 2)
        return HTTP_ERR_INVALID_REQUEST;

    char *cl = (char *)strstr(buffer, "Content-Length: ");
    if (cl){
        sscanf(cl, "Content-Length: %d", &req->content_length);
    }else{
        req->content_length = 0;
    }
    char *cookie_header = get_header_value(buffer, "Cookie");
    req->raw_cookie = cookie_header;
    return HTTP_OK;
}

char* get_header_value(const char *buffer,const char *header_name){
    char *header_start = strstr(buffer,header_name);
    if (!header_start) return NULL;

    char *value_start = header_start + strlen(header_name);

    while (*value_start == ':' || *value_start == ' '){
        value_start++;
    }
    char *line_end = strpbrk(value_start,"\r\n");
    if (!line_end) return NULL;
    int len = line_end-value_start;
    char *value = malloc(len+1);
    strncpy(value,value_start,len);
    value[len] = '\0';

    return value;
}

char* get_cookie(const HTTPRequest *req,const char *cookie_name){
    if (!req || !req->raw_cookie){
        printf("cookies not found\n");
        return NULL;
    }

    char *cookie_string_copy = strdup(req->raw_cookie);
    char *result = NULL;
    char *saveptr;

    char *token = strtok_r(cookie_string_copy, ";",&saveptr);
    while (token != NULL){
        while (*token == ' ') token++;

        char *delim = strchr(token,'=');
        if (delim){
            int key_len = delim - token;

            if (strncmp(token,cookie_name,key_len) == 0 && strlen(cookie_name) == key_len){
                result = strdup(delim+1);
                break;
            }
        }
        token = strtok_r(NULL, ";",&saveptr);
    }
    free(cookie_string_copy);

    return result;
}

void build_cookie_string(char *dest,HTTPCookie cookie){
    int offset = sprintf(dest,"Set-Cookie: %s=%s",cookie.name,cookie.value);

    if (cookie.path){
        offset += sprintf(dest+offset,"; Path=%s",cookie.path);
    }

    if (cookie.max_life_time > 0){
        offset += sprintf(dest+offset,"; Max-Age=%d",cookie.max_life_time);
    }

    if (cookie.http_only){
        strcat(dest,";HttpOnly");
    }
    strcat(dest,"\r\n");
}

void free_http_request(HTTPRequest *req){
    if (req->raw_cookie){
        free(req->raw_cookie);
    }
}

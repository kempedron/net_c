#ifndef SERVER_H
#define SERVER_H

#include "../config.h"
#include "../core/socket.h"
#include "../core/http.h"
#include "../core/response.h"
#include "../router/route.h"

void start_server(int port);

#endif

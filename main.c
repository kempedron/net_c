#include "netlib.h"

int main() {

    handle_func("/", "index.html");
    handle_func("/about", "about.html");


    start_server(8080);
    return 0;
}

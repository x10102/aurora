#include <iostream>
#include <httplib.h>

#define DEFAULT_BIND "0.0.0.0"
#define DEFAULT_PORT 7777
#define CONTENT_TYPE "application/vnd.aurora"

void handleIndexRoute(const httplib::Request &req, httplib::Response &resp) {
    resp.set_content("Hello bro I am the server", CONTENT_TYPE);
}

void serve() {
    httplib::Server svr;
    svr.Get("/", handleIndexRoute);
    svr.listen(DEFAULT_BIND, DEFAULT_PORT);
}

int main(int argc, char** argv) {
    std::cout << "Serving on " << DEFAULT_BIND << ':' << DEFAULT_PORT << "...";
    std::cout.flush();
    serve();
    return 0;
}
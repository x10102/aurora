#include <iostream>
#include <httplib.h>
#include "../common/constants.hpp"

void handleIndexRoute(const httplib::Request &req, httplib::Response &resp) {
    std::cout << "Sent response to " << req.remote_addr << std::endl;
    resp.set_content("Hello bro I am the server", CONTENT_TYPE);
}

void serve() {
    httplib::Server svr;
    svr.Get("/", handleIndexRoute);
    svr.listen(DEFAULT_BIND, DEFAULT_PORT);
}

int main(int argc, char** argv) {
    std::cout << "Serving on " << DEFAULT_BIND << ':' << DEFAULT_PORT << "..." << std::endl;
    std::cout.flush();
    serve();
    return 0;
}
#include <iostream>
#include <httplib.h>
#include <string>
#include <nlohmann/json.hpp>
#include "../common/constants.hpp"

using namespace nlohmann;

void handleIndexRoute(const httplib::Request &req, httplib::Response &resp) {
    std::cout << "Sent response to " << req.remote_addr << std::endl;
    const json data = json::parse(R"({"nodes":[{"children":[{"children":[{"data":"Bold: ","type":0},{"data":"hi","params":{"bold":"yes"},"type":0}],"data":null,"type":1},{"children":[{"data":"Italic: ","type":0},{"data":"hi","params":{"italic":"yes"},"type":0}],"data":null,"type":1},{"children":[{"data":"Colored: ","type":0},{"data":"hi","params":{"red":"yes"},"type":0}],"data":null,"type":1}],"data":null,"type":2}],"version":""})");
    const auto binary = json::to_msgpack(data);
    resp.set_content(std::string(binary.begin(), binary.end()), CONTENT_TYPE);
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
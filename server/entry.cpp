#include <iostream>
#include <httplib.h>
#include <string>
#include <nlohmann/json.hpp>
#include "../common/constants.hpp"

using namespace nlohmann;

void handleIndexRoute(const httplib::Request &req, httplib::Response &resp, std::string text) {
    std::cout << "Sent response to " << req.remote_addr << std::endl;
    const json data = json::parse(text);
    const auto binary = json::to_msgpack(data);
    resp.set_content(std::string(binary.begin(), binary.end()), CONTENT_TYPE);
}

void serve(std::string response) {
    httplib::Server svr;
    svr.Get("/", [response](const httplib::Request &req, httplib::Response &resp){
        return handleIndexRoute(req, resp, response);
    });
    svr.listen(DEFAULT_BIND, DEFAULT_PORT);
}

int main(int argc, char** argv) {
    std::string content = R"({"version": "0.0", "nodes": [{"type": 0, "data": "Hello from Aurora Application Server!"}]})";
    if(argc == 2) {
        std::string filename(argv[1]);
        std::ifstream fileStream(filename);
        std::stringstream fileBuffer;
        fileBuffer << fileStream.rdbuf();
        content = fileBuffer.str();
    }
    std::cout << "Serving on " << DEFAULT_BIND << ':' << DEFAULT_PORT << "..." << std::endl;
    std::cout.flush();
    serve(content);
    return 0;
}
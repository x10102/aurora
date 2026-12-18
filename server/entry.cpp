#include <iostream>
#include <httplib.h>
#include <string>
#include <random>
#include <cstdint>
#include <nlohmann/json.hpp>
#include "../common/constants.hpp"
#include "../common/http_headers.hpp"

constexpr static char DEFAULT_RESPONSE[] = R"({"version": "0.0", "nodes": [{"type": 0, "data": "Hello from Aurora Application Server!"}]})";

using namespace nlohmann;

using session_id_t = uint64_t;
session_id_t generateSessionId() {
    // TODO: Possibly bad random generation
    static std::random_device randomD;
    std::mt19937_64 twist(randomD());
    std::uniform_int_distribution<session_id_t> dist(0, UINT64_MAX);
    return dist(twist); // Bars!
}

session_id_t checkSessionHeaders(const httplib::Request &req, httplib::Response &res) {
    // ID 0 means no session assigned yet
    if(req.has_header(http_headers::SESSION_ID) && req.get_header_value_u64(http_headers::SESSION_ID)) {
        return req.get_header_value_u64(http_headers::SESSION_ID);
    }
    session_id_t newId = generateSessionId();
    res.set_header(http_headers::SESSION_ID, std::to_string(newId));
    return newId;
}

void handleIndexRoute(const httplib::Request &req, httplib::Response &resp, std::string text) {
    session_id_t sess = checkSessionHeaders(req, resp);
    std::cout << std::format("[{}] Sent response to {}:{}", sess, req.remote_addr, req.remote_port) << std::endl;
    json data;
    std::vector<unsigned char> binary;
    try {
        data = json::parse(text);
    } catch(std::exception) {
        std::cout << "Failed to decode JSON" << std::endl;
    }
    try {
        binary = json::to_msgpack(data);
    } catch(std::exception) {
        std::cout << "Failed to encode messagepack" << std::endl;
    }
    
    resp.set_content(std::string(binary.begin(), binary.end()), CONTENT_TYPE);
}

void handleClientEvent(const httplib::Request &req, httplib::Response &resp) {
    std::cout << std::format("[{}] Event received: {}", req.get_header_value(http_headers::SESSION_ID), req.get_header_value(http_headers::EVENT_ID)) << std::endl;
    resp.status = aurora::EVENT_RECEIVED;
    resp.reason = "EVENT RECEIVED";
    resp.set_content("OK", CONTENT_TYPE);
}

void serve(std::string response) {
    httplib::Server svr;
    svr.Get("/", [response](const httplib::Request &req, httplib::Response &resp){
        return handleIndexRoute(req, resp, response);
    });
    svr.CustomRoute("EVENT", "/", handleClientEvent);
    svr.listen(DEFAULT_BIND, DEFAULT_PORT);
}

int main(int argc, char** argv) {
    std::string content = DEFAULT_RESPONSE;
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
#include <httplib.h>
#include "http_client.hpp"
#include "../common/constants.hpp"

void AuroraHttpClient::setHost(std::string ip, std::uint16_t port) {
    this->currentHost = ip;
    this->currentPort = port;
}

void AuroraHttpClient::fetchRoute(std::string route, HttpFetchCallback callback, HttpErrorCallback errCallback) {
    auto client = httplib::Client(std::format("http://{}:{}", currentHost, currentPort));
    const httplib::Headers hdr = {
        {"Accept", CONTENT_TYPE}    
    };
    client.set_default_headers(hdr);
    auto response = client.Get(route);
    if(response) {
        const std::string body = response->body;
        callback(body);
    } else {
        const std::string err = httplib::to_string(response.error());
        errCallback(err);
    }
}
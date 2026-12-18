#include <httplib.h>
#include "http_client.hpp"
#include "../common/constants.hpp"
#include "../common/http_headers.hpp"

void AuroraHttpClient::setHost(std::string ip, std::uint16_t port) {
    this->currentHost = ip;
    this->currentPort = port;
    this->currentSession = 0;
}

void AuroraHttpClient::fetchRoute(std::string route, HttpFetchCallback callback, HttpErrorCallback errCallback) {
    auto client = httplib::Client(std::format("http://{}:{}", currentHost, currentPort));
    const httplib::Headers hdr = {
        {"Accept", CONTENT_TYPE},
        {http_headers::SESSION_ID, std::to_string(currentSession)}  
    };
    client.set_default_headers(hdr);
    auto response = client.Get(route);
    if(response) {
        const std::string body = response->body;
        const uint64_t serverSession = response->get_header_value_u64(http_headers::SESSION_ID);
        if(serverSession != currentSession) {
            currentSession = serverSession;
        }
        callback(body);
    } else {
        const std::string err = httplib::to_string(response.error());
        errCallback(err);
    }
}

void AuroraHttpClient::reportEvent(std::string route, std::string eventId, std::string eventData, HttpErrorCallback errCallback) {
    auto client = httplib::Client(std::format("http://{}:{}", currentHost, currentPort));
    const httplib::Headers hdr = {
        {"Accept", CONTENT_TYPE},
        {http_headers::SESSION_ID, std::to_string(currentSession)},
        {http_headers::EVENT_ID, eventId} 
    };
    httplib::Request req;
    req.method = "EVENT";
    req.path = route;
    req.headers = hdr;
    req.body = eventData;
    auto response = client.send(req);
    if(!response || response->status != aurora::EVENT_RECEIVED) {
        const std::string err = httplib::to_string(response.error());
        errCallback(err);
    }
}
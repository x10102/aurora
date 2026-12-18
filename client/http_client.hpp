#pragma once

#include <string>
#include <cstdint>
#include <functional>

using HttpFetchCallback = std::function<void(std::string)>;
using HttpErrorCallback = std::function<void(std::string)>;

class AuroraHttpClient {
private:
    std::string currentHost;
    std::uint16_t currentPort;
    std::uint64_t currentSession;

public:
    void setHost(std::string hostname, std::uint16_t port);
    void reportEvent(std::string route, std::string eventId, std::string eventData, HttpErrorCallback errCallback);
    void fetchRoute(std::string route, HttpFetchCallback callback, HttpErrorCallback errCallback);
};
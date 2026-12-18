#pragma once

#include <ftxui/ftxui.hpp>
#include <string>
#include "http_client.hpp"
#include "dialogs/client_dialogs.hpp"

enum ClientPage {
    SPLASH = 0,
    CONNECT = 1,
    DIALING = 2,
    PAGE = 3
};

class AppContainer {
private:
    ftxui::App *app;
    ftxui::Component tabView;
    AuroraHttpClient client;
    int currentPage;
    std::string currentIp;
    std::string currentPort;
    fetch_error fetchError = {false, ""};

protected:
    void onConnect();
    void onConnectError(std::string error);
    void onButtonEventCallback(std::string eventId);
    bool handleKeyEvent(ftxui::Event e);

public:
    AppContainer(ftxui::App *app);
    void initialize();
    void run();
    void renderPage(std::string data);
};

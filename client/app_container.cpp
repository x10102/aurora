#include <string>
#include <thread>
#include <format>
#include <iostream>
#include <ftxui/ftxui.hpp>
#include "app_container.hpp"
#include "dialogs/client_dialogs.hpp"
#include "../common/constants.hpp"

void AppContainer::initialize() {
    
}

AppContainer::AppContainer(ftxui::App *app) {
    this->app = app;
    this->currentPage = 0;
    this->tabView = ftxui::Container::Tab({}, &this->currentPage);
}

void AppContainer::onConnect() {
    
    currentPage = DIALING;
    app->PostEvent(ftxui::Event::Custom);

    if(currentPort.empty()) {
        currentPort = DEFAULT_PORT_STR;
    }

    client.setHost(currentIp, std::stoi(currentPort));

    std::jthread(&AuroraHttpClient::fetchRoute,
                this->client, 
                "/",
                [this](std::string data) { this->renderPage(data); },
                [this](std::string err) { this->onConnectError(err); }
                ).detach();
}

void AppContainer::onConnectError(std::string error) {
    fetchError.first = true;
    fetchError.second = std::move(error);
    currentPage = CONNECT;
    app->PostEvent(ftxui::Event::Custom);
}

void AppContainer::run() {
    using namespace ftxui;

    this->currentPage = SPLASH;
    this->tabView->Add(client_dialogs::makeSplashDialog());
    this->tabView->Add(client_dialogs::makeConnectDialog(currentIp, currentPort, [this]{this->onConnect();}, fetchError));
    this->tabView->Add(client_dialogs::makeDialingDialog(currentIp, currentPort));

    app->Post([]{});

    // We start at the splash screen, switch it to the connect screen after one second and post an event to trigger a rerender
    auto switchSplashThread = std::jthread([this]{
        using namespace std::chrono_literals;
        std::this_thread::sleep_for(1000ms);
        app->Post([&] {this->currentPage = CONNECT;});
        app->PostEvent(Event::Custom);
    });

    this->app->Loop(tabView);
}

void AppContainer::renderPage(std::string data) {
    try {
        auto def = aurora::SiteDefinition::fromJson(json::from_msgpack(data));
        auto page = client_dialogs::makePage(def);
        fetchError.first = false;
        tabView->Add(page);
        tabView->SetActiveChild(page);
        app->PostEvent(ftxui::Event::Custom);
    } catch(std::exception e) {
        // TODO: FTXUI writes to ALTBUF so this will never get printed
        // We have to buffer all errors and print them once the app exits
        std::cerr << "Error when connecting to " << currentIp << ":" << currentPort << " - " << e.what() << std::endl;
        fetchError.first = true;
        fetchError.second = "The server sent invalid data";
        currentPage = CONNECT;
        app->PostEvent(ftxui::Event::Custom);
    }
}
#include <format>
#include <ftxui/component/event.hpp>
#include <thread>
#include <ftxui/component/app.hpp>
#include "dialogs/client_dialogs.hpp"

enum ClientPage {
    SPLASH = 0,
    CONNECT = 1,
    DIALING = 2
};

int main(int argc, char** argv) {
    using namespace ftxui;

    std::string ip;
    std::string port;

    int currentPage = SPLASH;

    App app = App::Fullscreen();
    Component tabs = Container::Tab({}, &currentPage);

    auto connectCallback = [&]{
        Component waiting = client_dialogs::makeDialingDialog(std::format("{}:{}", ip, port));
        tabs->Add(waiting);
        tabs->SetActiveChild(waiting);
    };

    tabs->Add(client_dialogs::makeSplashDialog());
    tabs->Add(client_dialogs::makeConnectDialog(ip, port, connectCallback));

    app.Post([]{});

    // We start at the splash screen, switch it to the connect screen after one second and post an event to trigger a rerender
    auto switchSplashThread = std::jthread([&]{
        using namespace std::chrono_literals;
        std::this_thread::sleep_for(1000ms);
        currentPage = CONNECT;
        app.PostEvent(Event::Custom);
    });

    app.Loop(tabs);

    return 0;
}
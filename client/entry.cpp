#include <format>
#include <ftxui/component/event.hpp>
#include <functional>
#include <thread>
#include <httplib.h>
#include <ftxui/component/app.hpp>
#include <ftxui/component/component.hpp>

#include "dialogs/client_dialogs.hpp"
#include "../common/constants.hpp"

enum ClientPage {
    SPLASH = 0,
    CONNECT = 1,
    DIALING = 2,
    PAGE = 3
};

void fetchPageAsync(std::string url, ftxui::App *app, std::function<void(std::string)> callback, std::function<void(std::string)> errCallback) {
    auto client = httplib::Client(url);
    const httplib::Headers hdr = {
        {"Accept", CONTENT_TYPE}    
    };
    client.set_default_headers(hdr);
    auto response = client.Get("/");
    if(response) {
        const std::string body = response->body;
        app->Post([body, callback] {callback(body);});
    } else {
        const std::string err = httplib::to_string(response.error());
        app->Post([err, errCallback] {errCallback(err);});
    }
}

int main(int argc, char** argv) {
    using namespace ftxui;

    std::string ip;
    std::string port;
    fetch_error fetchError = {false, ""};

    int currentPage = SPLASH;

    App app = App::Fullscreen();
    Component tabs = Container::Tab({}, &currentPage);

    auto connectCallback = [&]{
        Component waiting = client_dialogs::makeDialingDialog(std::format("{}:{}", ip, port));
        tabs->Add(waiting);
        tabs->SetActiveChild(waiting);

        if(port.empty()) {
            port = DEFAULT_PORT_STR;
        }

        std::jthread(fetchPageAsync, 
                        std::format("http://{}:{}", ip, port), 
                        &app, 
                        [&](std::string data) {
                            auto page = client_dialogs::makePage(data);
                            fetchError.first = false;
                            tabs->Add(page);
                            tabs->SetActiveChild(page);
                            app.PostEvent(Event::Custom);
                        },
                        [&](std::string err) {
                            fetchError.first = true;
                            fetchError.second = std::move(err);
                            currentPage = CONNECT;
                            app.PostEvent(Event::Custom);
                        }
                    ).detach();
    };

    tabs->Add(client_dialogs::makeSplashDialog());
    tabs->Add(client_dialogs::makeConnectDialog(ip, port, connectCallback, fetchError));

    app.Post([]{});

    // We start at the splash screen, switch it to the connect screen after one second and post an event to trigger a rerender
    auto switchSplashThread = std::jthread([&]{
        using namespace std::chrono_literals;
        std::this_thread::sleep_for(1000ms);
        app.Post([&] {currentPage = CONNECT;});
        app.PostEvent(Event::Custom);
    });

    app.Loop(tabs);

    return 0;
}
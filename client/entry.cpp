#include <format>
#include <ftxui/component/event.hpp>
#include <functional>
#include <thread>
#include <httplib.h>
#include <ftxui/component/app.hpp>
#include <ftxui/component/component.hpp>

#include "dialogs/client_dialogs.hpp"
#include "../common/constants.hpp"
#include "../common/sitedef.hpp"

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

aurora::SiteDefinition buildTestSiteDef(std::string content) {
    using namespace aurora;
    SiteDefinition def;
    Node label1 = {{}, TEXT, {}, "Bold: "};
    Node label2 = {{}, TEXT, {}, "Italic: "};
    Node label3 = {{}, TEXT, {}, "Colored: "};
    Node text1 = {{{"bold", "yes"}}, TEXT, {}, content};
    Node text2 = {{{"italic", "yes"}}, TEXT, {}, content};
    Node text3 = {{{"red", "yes"}}, TEXT, {}, content};
    Node hbox1 = {{}, HBOX, {label1, text1}, false};
    Node hbox2 = {{}, HBOX, {label2, text2}, false};
    Node hbox3 = {{}, HBOX, {label3, text3}, false};
    Node container = {{}, VBOX, {hbox1, hbox2, hbox3}, false};

    def.nodes.push_back(container);
    return def;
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
                            auto def = aurora::SiteDefinition::fromJson(json::from_msgpack(data));
                            auto page = client_dialogs::makePage(def);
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
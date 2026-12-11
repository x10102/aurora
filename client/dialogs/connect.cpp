#include <cctype>
#include <format>
#include <ftxui/component/component_options.hpp>
#include <ftxui/dom/flexbox_config.hpp>
#include <ftxui/screen/color.hpp>
#include <functional>
#include <ftxui/dom/elements.hpp>
#include <ftxui/screen/screen.hpp>
#include <ftxui/component/app.hpp>
#include <ftxui/component/component.hpp>
#include <ftxui/dom/elements.hpp>

#include "client_dialogs.hpp"

ftxui::Component client_dialogs::makeConnectDialog(std::string &ip, std::string &port, std::function<void()> callback, fetch_error &error) {
    using namespace ftxui;

    auto inputOpt = InputOption();
    inputOpt.multiline = false;
    auto ipInput = Input(&ip, "localhost", inputOpt);
    auto portInput = Input(&port, "7777", inputOpt);
    auto connectBtnOpt = ButtonOption::Simple();
    auto connectBtn = Button("Connect", callback, connectBtnOpt);

    portInput |= CatchEvent([&port](Event e) {
        if(!e.is_character()) return false;
        if(!std::isdigit(e.character()[0])) return true;
        return false;
    });

    auto container = Container::Vertical({ipInput, portInput, connectBtn});

    auto connectDialog = Renderer(container, [ipInput, portInput, connectBtn, &error] { return flexbox({
            vbox({
                text("Connect to server") | hcenter,
                separatorEmpty(),
                hbox({
                    text("IP Address:"), 
                    separatorEmpty(), 
                    ipInput->Render() | size(ftxui::WIDTH, ftxui::GREATER_THAN, 20)}),
                hbox({
                    text("Port:") | size(ftxui::WIDTH, ftxui::GREATER_THAN, 11), 
                    separatorEmpty(), 
                    portInput->Render() | size(ftxui::WIDTH, ftxui::GREATER_THAN, 20)}),
                separatorEmpty(),
                hbox({connectBtn->Render()}) | center,
                separatorEmpty(),
                (error.first ? hflow({
                    text(std::format("Error: {}", error.second))
                }) | bgcolor(Color::Palette256::Red1) : emptyElement())
            }) | bgcolor(Color::Palette256::Blue3)
            
        },
    FlexboxConfig()
            .Set(FlexboxConfig::Direction::Column)
            .Set(FlexboxConfig::JustifyContent::Center)
            .Set(FlexboxConfig::AlignItems::Center)
            .Set(FlexboxConfig::AlignContent::Center)
            .SetGap(2, 2)
    );});

    return connectDialog;
}

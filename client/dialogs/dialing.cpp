#include <ftxui/dom/flexbox_config.hpp>
#include <format>
#include <ftxui/dom/elements.hpp>
#include <ftxui/component/component.hpp>
#include <ftxui/dom/elements.hpp>

#include "client_dialogs.hpp"

ftxui::Component client_dialogs::makeDialingDialog(std::string host) {
    using namespace ftxui;

    auto splash = Renderer([host] { return flexbox({
            vbox({
                text(std::format("Dialing {}...", host)) | blink
            })
        },
    FlexboxConfig()
            .Set(FlexboxConfig::Direction::Column)
            .Set(FlexboxConfig::JustifyContent::Center)
            .Set(FlexboxConfig::AlignItems::Center)
            .Set(FlexboxConfig::AlignContent::Center)
    );});

    return splash;
}

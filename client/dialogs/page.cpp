#include <ftxui/dom/flexbox_config.hpp>
#include <ftxui/dom/elements.hpp>
#include <ftxui/component/component.hpp>
#include <ftxui/dom/elements.hpp>

#include "client_dialogs.hpp"

ftxui::Component client_dialogs::makePage(std::string content) {
    using namespace ftxui;

    auto splash = Renderer([content] { return flexbox({
            vbox({
                text(content)
            })
        },
    FlexboxConfig()
            .Set(FlexboxConfig::Direction::Column)
            .Set(FlexboxConfig::JustifyContent::FlexStart)
            .Set(FlexboxConfig::AlignItems::FlexStart)
            .Set(FlexboxConfig::AlignContent::FlexStart)
    );});

    return splash;
}

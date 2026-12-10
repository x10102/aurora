#include <ftxui/dom/flexbox_config.hpp>
#include <ftxui/dom/elements.hpp>
#include <ftxui/component/component.hpp>
#include <ftxui/dom/elements.hpp>

#include "client_dialogs.hpp"
#include "../../common/banner.hpp"

ftxui::Component client_dialogs::makeSplashDialog() {
    using namespace ftxui;

    auto splash = Renderer([] { return flexbox({
            vbox({
                text(BANNER)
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

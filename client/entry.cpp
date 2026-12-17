#include "app_container.hpp"
#include <ftxui/ftxui.hpp>

int main(int argc, char** argv) {
    auto ftxapp = ftxui::App::Fullscreen();
    AppContainer app(&ftxapp);
    app.initialize();
    app.run();

    return 0;
}
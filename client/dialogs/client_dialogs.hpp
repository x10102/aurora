#ifndef _CLIENT_DIALOGS_HPP
#define _CLIENT_DIALOGS_HPP
#include <ftxui/component/app.hpp>
#include <functional>
#include <string>
#include <ftxui/component/component.hpp>

namespace client_dialogs {
    ftxui::Component makeConnectDialog(std::string &ip, std::string &port, std::function<void()> callback);
    ftxui::Component makeSplashDialog();
    ftxui::Component makeDialingDialog(std::string host);
}

#endif
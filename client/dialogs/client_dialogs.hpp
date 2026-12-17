#ifndef _CLIENT_DIALOGS_HPP
#define _CLIENT_DIALOGS_HPP
#include <ftxui/component/app.hpp>
#include <functional>
#include <string>
#include <cstdint>
#include <ftxui/component/component.hpp>
#include "../../common/sitedef.hpp"

typedef std::pair<bool, std::string> fetch_error;

namespace client_dialogs {
    ftxui::Component makeConnectDialog(std::string &ip, std::string &port, std::function<void()> callback, fetch_error &error);
    ftxui::Component makeSplashDialog();
    ftxui::Component makeDialingDialog(std::string &host, std::string &port);
    ftxui::Component makePage(aurora::SiteDefinition &def);
    ftxui::Component renderFromDef(aurora::SiteDefinition &def);
}

#endif
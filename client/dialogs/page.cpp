#include <cstddef>
#include <ftxui/component/app.hpp>
#include <ftxui/dom/flexbox_config.hpp>
#include <ftxui/dom/elements.hpp>
#include <ftxui/component/component.hpp>
#include <ftxui/dom/elements.hpp>
#include <ftxui/screen/color.hpp>
#include <iostream>
#include <variant>

#include "client_dialogs.hpp"
#include "../../common/sitedef.hpp"
#include "../../common/utils.hpp"

static ftxui::ElementDecorator decorateText(aurora::Node &node) {
    ftxui::ElementDecorator dec = emptyDecorator;

    if(node.params.contains("bold")) {
        dec = dec | ftxui::bold;
    }
    if(node.params.contains("italic")) {
        dec = dec | ftxui::italic;
    }
    if(node.params.contains("red")) {
        dec = dec | ftxui::color(ftxui::Color::Red);
    }
    return dec;
}

static ftxui::Element renderNode(aurora::Node node) {
    using namespace ftxui;
    using namespace aurora;

    switch(node._class) {
        case aurora::TEXT:
            return text(std::get<std::string>(node.data)) | decorateText(node);
        case VBOX:
        case HBOX: {
            std::vector<ftxui::Element> children;
            for(auto child : node.children) {
                children.push_back(std::move(renderNode(child)));
            }
            return node._class == HBOX ? hbox(std::move(children)) 
                                       : vbox(std::move(children));
        }
        
      break;
    }

}

ftxui::Component client_dialogs::makePage(aurora::SiteDefinition &def) {
    using namespace ftxui;
    auto page = Renderer([def] {return renderNode(def.nodes.at(0));});
    return page;
}

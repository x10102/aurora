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

static ftxui::ElementDecorator decorate(aurora::Node &node) {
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
    if(node.params.contains("border")) {
        dec = dec | ftxui::border;
    }
    return dec;
}

using ftxui::FlexboxConfig;
template <typename E>
using ParamMap = std::unordered_map<std::string, E>;
using FlexboxParamMapPtr = std::variant<
                            const ParamMap<FlexboxConfig::AlignContent>*,
                            const ParamMap<FlexboxConfig::AlignItems>*,
                            const ParamMap<FlexboxConfig::JustifyContent>*,
                            const ParamMap<FlexboxConfig::Wrap>*,
                            const ParamMap<FlexboxConfig::Direction>*
                        >;

static ftxui::FlexboxConfig makeFlexConfig(aurora::node_param_t params) {
    
    static const ParamMap<FlexboxConfig::AlignContent> alignContentParam = {
        {"start", FlexboxConfig::AlignContent::FlexStart},
        {"end", FlexboxConfig::AlignContent::FlexEnd},
        {"center", FlexboxConfig::AlignContent::Center},
        {"around", FlexboxConfig::AlignContent::SpaceAround},
        {"even", FlexboxConfig::AlignContent::SpaceEvenly},
        {"between", FlexboxConfig::AlignContent::SpaceBetween},
        {"stretch", FlexboxConfig::AlignContent::Stretch},
    };
    static const ParamMap<FlexboxConfig::JustifyContent> justifyContentParam = {
        {"start", FlexboxConfig::JustifyContent::FlexStart},
        {"end", FlexboxConfig::JustifyContent::FlexEnd},
        {"center", FlexboxConfig::JustifyContent::Center},
        {"around", FlexboxConfig::JustifyContent::SpaceAround},
        {"even", FlexboxConfig::JustifyContent::SpaceEvenly},
        {"between", FlexboxConfig::JustifyContent::SpaceBetween},
        {"stretch", FlexboxConfig::JustifyContent::Stretch},
    };
    static const ParamMap<FlexboxConfig::AlignItems> alignItemsParam = {
        {"start", FlexboxConfig::AlignItems::FlexStart},
        {"end", FlexboxConfig::AlignItems::FlexEnd},
        {"center", FlexboxConfig::AlignItems::Center},
        {"stretch", FlexboxConfig::AlignItems::Stretch},
    };
    static const ParamMap<FlexboxConfig::Wrap> wrapParam = {
        {"no", FlexboxConfig::Wrap::NoWrap},
        {"wrap", FlexboxConfig::Wrap::Wrap},
        {"inverse", FlexboxConfig::Wrap::WrapInversed},
    };
    static const ParamMap<FlexboxConfig::Direction> directionParam = {
        {"row", FlexboxConfig::Direction::Row},
        {"row_inverse", FlexboxConfig::Direction::RowInversed},
        {"col", FlexboxConfig::Direction::Column},
        {"col_inverse", FlexboxConfig::Direction::ColumnInversed},
    };
    
    static const ParamMap<FlexboxParamMapPtr> paramMapSelect = {
        {"content", &alignContentParam},
        {"items", &alignItemsParam},
        {"justify", &justifyContentParam},
        {"wrap", &wrapParam},
        {"dir", &directionParam}
    };

    ftxui::FlexboxConfig cfg;
    try {
        for(auto const &[param, val] : params) {  
            if(!paramMapSelect.contains(param))
                continue;

            auto map = paramMapSelect.at(param);
            std::visit([&cfg, &val](auto &value){
                cfg.Set(value->at(val));
            }, map);
        }
    } catch(std::out_of_range) {
        throw std::runtime_error("Invalid flexbox parameters");
    }
    return cfg;
}

static ftxui::Element renderNode(aurora::Node node) {
    using namespace ftxui;
    using namespace aurora;

    switch(node._class) {
        case aurora::TEXT:
            return text(std::get<std::string>(node.data)) | decorate(node);
        case VBOX:
        case HBOX: {
            std::vector<ftxui::Element> children;
            for(auto child : node.children) {
                children.push_back(std::move(renderNode(child)));
            }
            return node._class == HBOX ? hbox(std::move(children)) | decorate(node) 
                                       : vbox(std::move(children)) | decorate(node);
        }
        case FLEX: {
            std::vector<ftxui::Element> children;
            for(auto child : node.children) {
                children.push_back(std::move(renderNode(child)));
            }
            FlexboxConfig config = makeFlexConfig(node.params);
            return flexbox(std::move(children), config) | decorate(node);
        }
        
      break;
    }

}

ftxui::Component client_dialogs::makePage(aurora::SiteDefinition &def) {
    using namespace ftxui;
    auto page = Renderer([def] {return renderNode(def.nodes.at(0));});
    return page;
}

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

static ftxui::ElementDecorator decorate(aurora::Node node) {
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

static ftxui::Component makeSeparatorRenderer(aurora::node_data_t data) {
    using namespace ftxui;
    using namespace aurora;
    #define RENDERER(f) Renderer([]{return f;})
    if(!std::holds_alternative<uint64_t>(data)) {
        // Possibly invalid but no need to break stuff over a separator
        return Renderer([]{return separator();}); 
    }
        
    SeparatorType type = static_cast<SeparatorType>(std::get<uint64_t>(data));

    switch(type) {
        case SeparatorType::BLANK:
            return RENDERER(separatorEmpty());
        case SeparatorType::DASHED:
            return RENDERER(separatorDashed());
        case SeparatorType::DOUBLE:
            return RENDERER(separatorDouble());
        case SeparatorType::HEAVY:
            return RENDERER(separatorHeavy());
        case SeparatorType::LIGHT:
            return RENDERER(separatorLight());
        case SeparatorType::NORMAL:
        default:
            return RENDERER(separator());
    }
    #undef RENDERER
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

class AppContainer {
    public: void onButtonEventCallback(std::string eventId);
};

static ftxui::Component renderNode(aurora::Node node, AppContainer *app) {
    using namespace ftxui;
    using namespace aurora;

    switch(node._class) {
        case TEXT:
            return Renderer([node] {return ftxui::text(std::get<std::string>(node.data)); } ) | decorate(node);
        case VBOX:
        case HBOX: {
            Components children;
            for(auto child : node.children) {
                children.push_back(std::move(renderNode(child, app)));
            }
            return node._class == HBOX ? Container::Horizontal(std::move(children)) | decorate(node) 
                                       : Container::Vertical(std::move(children)) | decorate(node);
        }
        case FLEX: {
            // Create renderers for all the children
            Components children;
            for(auto child : node.children) {
                children.push_back(std::move(renderNode(child, app)));
            }
            // Parse the config
            FlexboxConfig config = makeFlexConfig(node.params);

            // Create a container to pass to the renderer to make input handling work
            Component cont = config.direction == FlexboxConfig::Direction::Row || config.direction == FlexboxConfig::Direction::RowInversed ?
                                Container::Horizontal(children) : Container::Vertical(children);
            
            // Finally create the renderer, everything is passed by value since the references die at the end of this function
            // Inefficient especially for node since the amount of subtrees copied grows exponentially (more or less)
            // TODO: Make decorate() only take the param map by value, or figure out sth. better
            return Renderer(cont, [children, config, node] {
                std::vector<Element> rendered;
                for(auto c : children) rendered.push_back(c->Render());
                return flexbox(std::move(rendered), config) | decorate(node);
            });
        }
        case BUTTON: {
            std::string label = std::get<std::string>(node.data);
            std::string eventId = node.params["eventId"];
            auto btn = ftxui::Button(label, 
                                    std::bind(&AppContainer::onButtonEventCallback, app, eventId), 
                                    ftxui::ButtonOption::Simple()) | decorate(node);
            return btn;
        }
        case SEPARATOR: {
            return makeSeparatorRenderer(node.data);
        }
    }
    return Renderer([]{return text("[UNSUPPORTED NODE]");});
}

ftxui::Component client_dialogs::makePage(aurora::SiteDefinition &def, AppContainer *app) {
    using namespace ftxui;
    auto root = renderNode(def.nodes.at(0), app);
    return root;
}

#include "sitedef.hpp"
#include <cstdint>
#include <iostream>
#include <ranges>
#include <string>
#include <string_view>
#include <nlohmann/json_fwd.hpp>

// TODO: If we theoretically at some point have a large page, the JSON field names will
// take up a lot of space in the traffic, even encoded as messagepack, change them to single letters

using namespace nlohmann;

aurora::SiteDefinition aurora::SiteDefinition::fromStream(std::istream &stream) {
    SiteDefinition def;
    std::string buffer;
    uint32_t currentLine = 0;
    uint32_t currentPos = 0;

    if(!std::getline(stream, buffer)) {
        throw ParserError("File is too short");
    }

    // Parse the start directive
    std::string_view directive = std::string_view(buffer);
    auto split = std::views::split(directive, L' ');
    for(auto [idx, value] : std::views::enumerate(split)) {
        string currentTok = std::ranges::to<std::string>(value);
        if(idx == 0 && currentTok != "AURORA")
            throw ParserError("Directive missing");
        else if(idx == 1) 
            def.version = currentTok;
        else if(idx > 1)
            break;
    }

    return def;
}

json aurora::Node::toJson() {
    json data;
    if(this->params.size() > 0) {
        data["params"] = this->params;
    }

    data["type"] = this->_class;

    if(this->children.size() > 0) {
        data["children"] = json::array();
        for(auto &child : this->children) {
            data["children"].push_back(child.toJson());
        }
    }
    
    switch(this->_class) {
        case TEXT:
        case BUTTON:
            data["data"] = std::get<std::string>(this->data);
            break;
        case SEPARATOR:
            data["data"] = std::get<std::uint64_t>(this->data);
            break;
        default:
            data["data"] = nullptr;
            break;
    }
    return data;
}

aurora::Node aurora::Node::fromJson(json data) {
    aurora::Node n;
    if(data.contains("params")) {
        n.params = data["params"].get<aurora::node_param_t>();
    }
    n._class = data["type"].get<aurora::NodeType>();
    switch(n._class) {
        case TEXT:
        case BUTTON:
            n.data = data["data"].get<std::string>();
            break;
        case SEPARATOR:
            n.data = data["data"].get<std::uint64_t>();
            break;
        default:
            n.data = nullptr;
    }
    if(data.contains("children")) {
        for(auto &child : data["children"].get<std::vector<json>>()) {
            n.children.push_back(aurora::Node::fromJson(child));
        }
    }
    return n;
}

json aurora::SiteDefinition::toJson() {
    json data;
    data["version"] = this->version;
    data["nodes"] = json::array();
    for(auto &node : this->nodes) {
        data["nodes"].push_back(node.toJson());
    }
    return data;
}

aurora::SiteDefinition aurora::SiteDefinition::fromJson(json data) {
    using aurora::SiteDefinition, aurora::Node;
    SiteDefinition def;
    def.version = data["version"].get<string>();
    for(auto &node : data["nodes"].get<json>()) {
        def.nodes.push_back(Node::fromJson(node));
    }
    return def;
}
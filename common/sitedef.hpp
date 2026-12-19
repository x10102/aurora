#ifndef _SITEDEF_HPP
#define _SITEDEF_HPP

#include <cstdint>
#include <exception>
#include <istream>
#include <string>
#include <unordered_map>
#include <utility>
#include <variant>
#include <vector>
#include <nlohmann/json.hpp>

using std::string, std::unordered_map, std::vector;
using namespace nlohmann;

class ParserError : public std::exception {
private:
    string message;
    uint32_t line;
    uint32_t position;

public:
    ParserError(string message, uint32_t line = 0, uint32_t position = 0) : message(message), line(line), position(position) {}

    const char* what() const noexcept override {
        return this->message.c_str();
    } 

    const std::pair<uint32_t, uint32_t> at() const {
        return std::make_pair(this->line, this->position);
    }
};

namespace aurora {

    typedef std::unordered_map<string, string> node_param_t;
    typedef std::variant<std::string, uint64_t, bool, std::nullptr_t> node_data_t;

    enum SeparatorType {
        NORMAL,
        BLANK,
        HEAVY,
        LIGHT,
        DASHED,
        DOUBLE
        // TODO: fill in the rest
    };

    enum NodeType {
        TEXT,
        HBOX,
        VBOX,
        FLEX,
        BUTTON,
        SEPARATOR
    };

    struct Node {
        node_param_t params;
        NodeType _class;
        vector<Node> children;
        node_data_t data;

        json toJson();
        static Node fromJson(json data);
    };

    class SiteDefinition {
    public:
        string version;
        vector<Node> nodes;

        static SiteDefinition fromStream(std::istream &stream);
        json toJson();
        static SiteDefinition fromJson(json data);
    };
}



#endif
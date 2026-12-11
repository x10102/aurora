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

using std::string, std::unordered_map, std::vector;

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

    enum NodeType {
        TEXT,
        HBOX,
        VBOX,
    };

    typedef std::variant<std::string, uint64_t, bool> NodeData;

    struct Node {
        unordered_map<string, string> params;
        NodeType _class; // TODO: This should be an enum or a container class later
        vector<Node> children;
        NodeData data;
    };

    class SiteDefinition {
    public:
        string version;
        vector<Node> nodes;

        static SiteDefinition fromStream(std::istream &stream);
    };
}



#endif
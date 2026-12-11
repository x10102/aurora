#include "sitedef.hpp"
#include <cstdint>
#include <iostream>
#include <ranges>
#include <string>
#include <string_view>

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
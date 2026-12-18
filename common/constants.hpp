#ifndef _CONSTANTS_HPP
#define _CONSTANTS_HPP

constexpr char *DEFAULT_PORT_STR = const_cast<char*>("7777");
constexpr char *CONTENT_TYPE = const_cast<char*>("application/vnd.aurora");
constexpr char *DEFAULT_BIND = const_cast<char*>("0.0.0.0");
constexpr unsigned int DEFAULT_PORT = 7777;

namespace aurora {
    enum ResponseCode {
        EVENT_RECEIVED = 222
    };
};

#endif
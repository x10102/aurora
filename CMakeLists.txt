# Basic properties
CMAKE_MINIMUM_REQUIRED(VERSION 3.10)
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

project(Aurora)
add_executable(aurora-client)
add_executable(aurora-server)

add_library(common
    STATIC 
        common/banner.hpp
        common/constants.hpp
        common/http_headers.hpp
        common/sitedef.cpp
        common/sitedef.hpp
        common/utils.hpp
)

target_link_libraries(common
    PUBLIC
        nlohmann_json::nlohmann_json
)

include(FetchContent)

# httplib library

FetchContent_Declare(httplib
    GIT_REPOSITORY https://github.com/yhirose/cpp-httplib
    GIT_TAG        master
)
FetchContent_MakeAvailable(httplib)

# ftxui library

FetchContent_Declare(ftxui
  GIT_REPOSITORY https://github.com/ArthurSonzogni/ftxui
  GIT_TAG v7.0.3
)
FetchContent_MakeAvailable(ftxui)

# JSON library

FetchContent_Declare(json 
    URL https://github.com/nlohmann/json/releases/download/v3.12.0/json.tar.xz
)
FetchContent_MakeAvailable(json)

target_sources(aurora-client
    PRIVATE
        client/entry.cpp
        client/dialogs/connect.cpp
        client/dialogs/splash.cpp
        client/dialogs/dialing.cpp
        client/dialogs/page.cpp
        client/dialogs/client_dialogs.hpp
        client/app_container.hpp  
        client/app_container.cpp
        client/http_client.hpp
        client/http_client.cpp
)

target_sources(aurora-server
    PRIVATE
        server/entry.cpp
)


target_link_libraries(aurora-client
    PRIVATE
        httplib::httplib
        ftxui::ftxui
        nlohmann_json::nlohmann_json
        common
)

target_link_libraries(aurora-server
    PRIVATE
        httplib::httplib
        ftxui::ftxui
        nlohmann_json::nlohmann_json
        common
)
CMAKE_MINIMUM_REQUIRED(VERSION 3.10)
project(Aurora)
add_executable(AuroraClient)
target_sources(AuroraClient
    PRIVATE
        client/entry.cpp
        common/banner.hpp
)

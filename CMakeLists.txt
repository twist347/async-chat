cmake_minimum_required(VERSION 3.16)
project(async-chat LANGUAGES CXX)

add_subdirectory(thirdparty)

set(AC_SOURCES
        src/server.cpp
        src/session.cpp
)

add_executable(async-chat ${AC_SOURCES} main.cpp)
target_include_directories(async-chat PRIVATE include)
target_compile_features(async-chat PRIVATE cxx_std_23)
set_target_properties(async-chat PROPERTIES CXX_EXTENSIONS OFF)
target_link_libraries(async-chat PRIVATE asio::asio)

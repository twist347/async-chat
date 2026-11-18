cmake_minimum_required(VERSION 3.16)
project(async-chat LANGUAGES CXX)

find_package(Threads REQUIRED)

add_library(asio INTERFACE)
add_library(asio::asio ALIAS asio)
target_include_directories(asio SYSTEM INTERFACE
    "${CMAKE_CURRENT_SOURCE_DIR}/thirdparty/asio-1.38.2/include"
)
target_compile_definitions(asio INTERFACE ASIO_STANDALONE)
target_link_libraries(asio INTERFACE Threads::Threads)

if(WIN32)
    target_link_libraries(asio INTERFACE ws2_32 mswsock)
endif()

add_executable(async-chat main.cpp)
target_compile_features(async-chat PRIVATE cxx_std_23)
set_target_properties(async-chat PROPERTIES CXX_EXTENSIONS OFF)
target_link_libraries(async-chat PRIVATE asio::asio)

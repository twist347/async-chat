find_package(Threads REQUIRED)

add_library(asio INTERFACE)
add_library(asio::asio ALIAS asio)

target_include_directories(asio SYSTEM INTERFACE
        "${CMAKE_CURRENT_SOURCE_DIR}/asio-1.38.2/include"
)
target_compile_definitions(asio INTERFACE ASIO_STANDALONE)
target_link_libraries(asio INTERFACE Threads::Threads)

if (WIN32)
    target_link_libraries(asio INTERFACE ws2_32 mswsock)
endif ()

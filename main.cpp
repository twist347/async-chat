#include <asio/io_context.hpp>
#include <asio/ip/address.hpp>
#include <asio/ip/tcp.hpp>

#include "server.hpp"

namespace {
    constexpr auto address = "127.0.0.1";
    constexpr auto port = 5555;
}

int main() {
    asio::io_context io;
    const asio::ip::tcp::endpoint endpoint{asio::ip::make_address(address), port};

    ac::Server server{io, endpoint};
    server.start();

    io.run();
}

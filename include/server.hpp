#pragma once

#include <asio/io_context.hpp>
#include <asio/ip/tcp.hpp>

namespace ac {
    class Server {
    public:
        Server(asio::io_context &io, const asio::ip::tcp::endpoint &endpoint);

        auto start() -> void;

    private:
        auto accept_next() -> void;

        asio::ip::tcp::acceptor acceptor_;
    };
}

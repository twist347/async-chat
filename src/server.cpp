#include "server.hpp"

#include <cstdio>
#include <memory>
#include <print>
#include <system_error>
#include <utility>

#include "session.hpp"

namespace ac {
    Server::Server(asio::io_context &io, const asio::ip::tcp::endpoint &endpoint) : acceptor_{io, endpoint} {
    }

    auto Server::start() -> void {
        accept_next();

        const auto endpoint = acceptor_.local_endpoint();
        std::println("listening on {}:{}", endpoint.address().to_string(), endpoint.port());
    }

    auto Server::accept_next() -> void {
        acceptor_.async_accept(
            [this](const std::error_code &ec, asio::ip::tcp::socket socket) {
                if (ec) {
                    std::println(stderr, "accept error: {}", ec.message());
                    return;
                }

                std::println("client connected");
                auto session = std::make_shared<Session>(std::move(socket));
                session->start();
                accept_next();
            }
        );
    }
}

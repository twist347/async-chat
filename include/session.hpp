#pragma once

#include <array>
#include <cstddef>
#include <memory>

#include <asio/ip/tcp.hpp>

namespace ac {
    class Session : public std::enable_shared_from_this<Session> {
    public:
        explicit Session(asio::ip::tcp::socket socket);

        auto start() -> void;

    private:
        auto read_next() -> void;

        auto write_back(std::size_t n) -> void;

        asio::ip::tcp::socket socket_;
        std::array<std::byte, 1024> buffer_{};
    };
}

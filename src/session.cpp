#include "session.hpp"

#include <cstddef>
#include <cstdio>
#include <print>
#include <string_view>
#include <system_error>
#include <utility>

#include <asio/buffer.hpp>
#include <asio/error.hpp>
#include <asio/write.hpp>

namespace ac {
    Session::Session(asio::ip::tcp::socket socket) : socket_{std::move(socket)} {
    }

    auto Session::start() -> void {
        read_next();
    }

    auto Session::read_next() -> void {
        socket_.async_read_some(
            asio::buffer(buffer_),
            [self = shared_from_this()](const std::error_code &ec, std::size_t n) {
                if (ec == asio::error::eof) {
                    std::println("client disconnected");
                    return;
                }
                if (ec) {
                    std::println(stderr, "read error: {}", ec.message());
                    return;
                }

                const auto* data = reinterpret_cast<const char*>(self->buffer_.data());
                std::println("received {} bytes: {:?}", n, std::string_view{data, n});
                self->write_back(n);
            }
        );
    }

    auto Session::write_back(std::size_t n) -> void {
        asio::async_write(socket_, asio::buffer(buffer_, n),
            [self = shared_from_this()](const std::error_code &ec, std::size_t) {
                if (ec) {
                    std::println(stderr, "write error: {}", ec.message());
                    return;
                }

                self->read_next();
            }
        );
    }
}

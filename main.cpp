#include <chrono>
#include <print>
#include <system_error>

#include "asio.hpp"

int main() {
    using namespace std::chrono_literals;

    asio::io_context io;
    asio::steady_timer t1(io, 3s), t2(io, 1s);

    t1.async_wait([](const std::error_code &ec) {
        if (ec) {
            std::println("timer error: {}", ec.message());
            return;
        }
        std::println("hello world from t1");
    });

    t2.async_wait([](const std::error_code &ec) {
        if (ec) {
            std::println("timer error: {}", ec.message());
            return;
        }
        std::println("hello world from t2");
    });

    std::println("waiting for timers...");
    io.run();
}

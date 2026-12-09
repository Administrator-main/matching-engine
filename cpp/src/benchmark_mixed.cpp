#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <chrono>
#include <algorithm>
#include <cmath>
#include <iomanip>
#include <stdexcept>

#include "matching_engine.hpp"

using Clock = std::chrono::steady_clock;

struct Event {
    bool is_cancel;
    Order order;
};

std::vector<Event> load_events() {
    std::ifstream file("datasets/mixed_events.csv");

    if (!file) {
        throw std::runtime_error("Cannot open dataset");
    }

    std::vector<Event> events;
    std::string line;

    while (std::getline(file, line)) {
        std::stringstream stream(line);

        std::string type, id, side, price, quantity;

        std::getline(stream, type, ',');
        std::getline(stream, id, ',');
        std::getline(stream, side, ',');
        std::getline(stream, price, ',');
        std::getline(stream, quantity, ',');

        if (type == "CANCEL") {
            events.push_back(Event{
                true,
                Order{
                    std::stoull(id),
                    0,
                    0,
                    Side::Buy
                }
            });
        } else if (type == "NEW") {
            if (side != "BUY" && side != "SELL") {
                throw std::runtime_error("Invalid side");
            }

            events.push_back(Event{
                false,
                Order{
                    std::stoull(id),
                    std::stoll(price),
                    std::stoi(quantity),
                    side == "BUY"
                        ? Side::Buy : Side::Sell
                }
            });
        } else {
            throw std::runtime_error("Invalid event type");
        }
    }

    return events;
}

int main() {
    const auto events = load_events();

    if (events.empty()) {
        throw std::runtime_error("Empty dataset");
    }

    MatchingEngine engine;

    std::vector<double> latencies;
    latencies.reserve(events.size());

    std::vector<unsigned char> cancel_results;

    std::size_t new_count = 0;
    std::size_t cancel_count = 0;
    std::size_t cancel_success = 0;

    const auto start_total = Clock::now();

    for (const auto& event : events) {
        const auto start = Clock::now();

        if (event.is_cancel) {
            const bool success = engine.cancel_order(
                event.order.order_id
            );

            cancel_results.push_back(success ? 1 : 0);

            ++cancel_count;

            if (success) {
                ++cancel_success;
            }
        } else {
            engine.submit_order(event.order);
            ++new_count;
        }

        const auto end = Clock::now();

        latencies.push_back(
            std::chrono::duration<double, std::micro>(
                end - start
            ).count()
        );
    }

    const auto end_total = Clock::now();

    const double elapsed =
        std::chrono::duration<double>(
            end_total - start_total
        ).count();

    std::sort(latencies.begin(), latencies.end());

    const auto percentile = [&](double p) {
        const auto index =
            static_cast<std::size_t>(
                std::ceil(latencies.size() * p)
            ) - 1;

        return latencies[index];
    };

    const auto bids = engine.book().bids();
    const auto asks = engine.book().asks();

    std::cout << "\n=== C++ MIXED BENCHMARK ===\n";

    std::cout << "Total events: "
              << events.size() << '\n';

    std::cout << "New orders: "
              << new_count << '\n';

    std::cout << "Cancel attempts: "
              << cancel_count << '\n';

    std::cout << "Cancel success: "
              << cancel_success << '\n';

    std::cout << "Cancel failure: "
              << cancel_count - cancel_success << '\n';

    std::cout << "Trades: "
              << engine.trades().size() << '\n';

    std::cout << "Remaining bids: "
              << bids.size() << '\n';

    std::cout << "Remaining asks: "
              << asks.size() << '\n';

    std::cout << "Remaining orders: "
              << bids.size() + asks.size() << '\n';

    std::cout << std::fixed << std::setprecision(4);

    std::cout << "Elapsed: "
              << elapsed << " s\n";

    std::cout << std::setprecision(2);

    std::cout << "Throughput: "
              << events.size() / elapsed
              << " events/sec\n";

    std::cout << "p50 latency: "
              << percentile(0.50) << " us\n";

    std::cout << "p95 latency: "
              << percentile(0.95) << " us\n";

    std::cout << "p99 latency: "
              << percentile(0.99) << " us\n";

    std::cout << "p99.9 latency: "
              << percentile(0.999) << " us\n";

    std::cout << "p99.99 latency: "
              << percentile(0.9999) << " us\n";

    std::cout << "Max latency: "
              << latencies.back() << " us\n";

    std::ofstream trades_file(
        "datasets/cpp_mixed_trades.csv",
        std::ios::binary
    );

    for (const auto& trade : engine.trades()) {
        trades_file
            << trade.buy_order_id << ','
            << trade.sell_order_id << ','
            << trade.price << ','
            << trade.quantity << '\n';
    }

    std::ofstream book_file(
        "datasets/cpp_mixed_book.csv",
        std::ios::binary
    );

    auto write_orders = [&](const auto& orders) {
        for (const auto& order : orders) {
            book_file
                << order.order_id << ','
                << (order.side == Side::Buy
                    ? "BUY" : "SELL") << ','
                << order.price << ','
                << order.quantity << '\n';
        }
    };

    write_orders(bids);
    write_orders(asks);

    std::ofstream cancel_file(
        "datasets/cpp_mixed_cancels.bin",
        std::ios::binary
    );

    cancel_file.write(
        reinterpret_cast<const char*>(
            cancel_results.data()
        ),
        static_cast<std::streamsize>(
            cancel_results.size()
        )
    );

    trades_file.close();
    book_file.close();
    cancel_file.close();

    if (!trades_file || !book_file || !cancel_file) {
        throw std::runtime_error("Output write failed");
    }

    return 0;
}

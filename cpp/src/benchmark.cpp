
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

std::vector<Order> load_orders(
    const std::string& path
) {
    std::ifstream file(path);

    if (!file) {
        throw std::runtime_error(
            "Cannot open order dataset"
        );
    }

    std::vector<Order> orders;
    std::string line;

    while (std::getline(file, line)) {
        std::stringstream stream(line);

        std::string id;
        std::string side;
        std::string price;
        std::string quantity;

        std::getline(stream, id, ',');
        std::getline(stream, side, ',');
        std::getline(stream, price, ',');
        std::getline(stream, quantity, ',');

        if (side != "BUY" && side != "SELL") {
            throw std::runtime_error("Invalid side");
        }

        orders.push_back(Order{
            std::stoull(id),
            std::stoll(price),
            std::stoi(quantity),
            side == "BUY" ? Side::Buy : Side::Sell
        });
    }

    return orders;
}

int main(int argc, char* argv[]) {
    const std::string mode =
        argc > 1 ? argv[1] : "baseline";

    if (mode != "baseline" && mode != "nodes" && mode != "reserve" && mode != "active") {
        std::cerr << "Invalid benchmark mode\n";
        return 1;
    }

    std::cout << "Mode: " << mode << '\n';

    const auto orders = load_orders(
        "datasets/orders.csv"
    );

    if (orders.empty()) {
        throw std::runtime_error("Empty dataset");
    }

    MatchingEngine engine;

    std::vector<double> latencies;
    latencies.reserve(orders.size());

    const auto start_total = Clock::now();

    if (mode == "nodes") {
        engine.reserve_nodes(250000);
    }


    if (mode == "active") {
        engine.reserve_active_orders(250000);
    }


    if (mode == "reserve") {
        engine.reserve_trades(orders.size());
    }

    for (const auto& order : orders) {
        const auto start = Clock::now();

        engine.submit_order(order);

        const auto end = Clock::now();

        const auto latency =
            std::chrono::duration<double, std::micro>(
                end - start
            ).count();

        latencies.push_back(latency);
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

    std::cout << "\n=== C++ SHARED BENCHMARK ===\n";

    std::cout << "Orders: "
              << orders.size() << '\n';

    std::cout << "Trades: "
              << engine.trades().size() << '\n';

    std::cout << "Remaining bids: "
              << bids.size() << '\n';

    std::cout << "Remaining asks: "
              << asks.size() << '\n';

    std::cout << std::fixed
              << std::setprecision(4);

    std::cout << "Elapsed: "
              << elapsed << " s\n";

    std::cout << std::setprecision(2);

    std::cout << "Throughput: "
              << orders.size() / elapsed
              << " orders/sec\n";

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
        "datasets/cpp_trades.csv",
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
        "datasets/cpp_book.csv",
        std::ios::binary
    );

    auto write_orders = [&](const auto& entries) {
        for (const auto& order : entries) {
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

    trades_file.close();
    book_file.close();

    if (!trades_file || !book_file) {
        throw std::runtime_error(
            "Failed to write verification files"
        );
    }

    return 0;
}

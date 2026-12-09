
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <chrono>
#include <stdexcept>

#include "matching_engine.hpp"

using Clock = std::chrono::steady_clock;

std::vector<Order> load_orders() {
    std::ifstream file("datasets/orders.csv");

    if (!file) {
        throw std::runtime_error("Cannot open dataset");
    }

    std::vector<Order> orders;
    std::string line;

    while (std::getline(file, line)) {
        std::stringstream stream(line);

        std::string id, side, price, quantity;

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

    if (mode != "baseline" && mode != "reserve"
        && mode != "hash" && mode != "both") {
        std::cerr << "Invalid mode\n";
        return 1;
    }

    const auto orders = load_orders();

    if (orders.empty()) {
        throw std::runtime_error("Empty dataset");
    }

    std::uint64_t total_orders = 0;
    std::uint64_t total_trades = 0;

    const auto start = Clock::now();

    std::cout << "Profiling mode: "
              << mode << std::endl;

    while (Clock::now() - start <
           std::chrono::seconds(30)) {

        MatchingEngine engine;

        if (mode == "reserve" || mode == "both") {
            engine.reserve_trades(orders.size());
        }

        if (mode == "hash" || mode == "both") {
            engine.reserve_order_ids(orders.size());
        }

        for (const auto& order : orders) {
            engine.submit_order(order);
        }

        total_orders += orders.size();
        total_trades += engine.trades().size();
    }

    std::cout << "Total orders: "
              << total_orders << '\n';

    std::cout << "Total trades: "
              << total_trades << '\n';

    return 0;
}

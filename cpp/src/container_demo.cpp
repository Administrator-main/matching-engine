
#include <iostream>
#include <map>
#include <list>
#include <functional>

#include "order.hpp"
#include "trade.hpp"

int main() {
    std::map<
        std::int64_t,
        std::list<Order>,
        std::greater<std::int64_t>
    > bids;

    bids[10000].push_back(
        Order{1, 10000, 50, Side::Buy}
    );

    bids[10100].push_back(
        Order{2, 10100, 30, Side::Buy}
    );

    bids[10000].push_back(
        Order{3, 10000, 20, Side::Buy}
    );

    std::cout << "=== BUY ORDER BOOK ===\n";

    for (const auto& [price, orders] : bids) {
        std::cout << "Price: " << price << '\n';

        for (const auto& order : orders) {
            std::cout << "  Order #"
                      << order.order_id
                      << " | Quantity: "
                      << order.quantity << '\n';
        }
    }

    const Order& best = bids.begin()->second.front();

    std::cout << "\nBest bid: #" 
              << best.order_id << '\n';

    std::cout << "Order size: "
              << sizeof(Order) << " bytes\n";

    std::cout << "Trade size: "
              << sizeof(Trade) << " bytes\n";
}

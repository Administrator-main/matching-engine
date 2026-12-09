
#include <iostream>

#include "matching_engine.hpp"

int main() {
    MatchingEngine engine;

    engine.submit_order(
        Order{1, 10000, 50, Side::Sell}
    );

    engine.submit_order(
        Order{2, 10000, 30, Side::Sell}
    );

    engine.submit_order(
        Order{3, 10000, 60, Side::Buy}
    );

    std::cout << "=== TRADE HISTORY ===\n";

    for (const auto& trade : engine.trades()) {
        std::cout
            << "BUY #" << trade.buy_order_id
            << " | SELL #" << trade.sell_order_id
            << " | Price: " << trade.price
            << " | Quantity: " << trade.quantity
            << '\n';
    }

    std::cout << "\n=== REMAINING ORDERS ===\n";

    for (const auto& order : engine.book().asks()) {
        std::cout
            << "SELL #" << order.order_id
            << " | Price: " << order.price
            << " | Quantity: " << order.quantity
            << '\n';
    }

    std::cout << "\nCancelling order #2: "
              << std::boolalpha
              << engine.cancel_order(2)
              << '\n';

    std::cout << "Remaining asks: "
              << engine.book().asks().size()
              << '\n';

    return 0;
}

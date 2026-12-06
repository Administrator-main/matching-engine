
#include <iostream>

#include "order_book.hpp"

int main() {
    OrderBook book;

    book.add_order(
        Order{1, 10000, 50, Side::Buy}
    );

    book.add_order(
        Order{2, 10100, 30, Side::Buy}
    );

    book.add_order(
        Order{3, 10000, 20, Side::Buy}
    );

    book.add_order(
        Order{4, 10200, 40, Side::Sell}
    );

    book.add_order(
        Order{5, 10300, 60, Side::Sell}
    );

    std::cout << "=== ORDER BOOK ===\n";

    std::cout << "Best bid: #"
              << book.get_best_bid()->order_id
              << '\n';

    std::cout << "Best ask: #"
              << book.get_best_ask()->order_id
              << '\n';

    std::cout << "\nCancelling order #2\n";

    book.cancel_order(2);

    std::cout << "Best bid: #"
              << book.get_best_bid()->order_id
              << '\n';

    std::cout << "\nRemoving best bid\n";

    book.remove_best_bid();

    std::cout << "Best bid: #"
              << book.get_best_bid()->order_id
              << '\n';

    std::cout << "\nRemaining buy orders:\n";

    for (const auto& order : book.bids()) {
        std::cout << "#" << order.order_id
                  << " | Price: " << order.price
                  << " | Quantity: " << order.quantity
                  << '\n';
    }

    std::cout << "\nRemaining sell orders:\n";

    for (const auto& order : book.asks()) {
        std::cout << "#" << order.order_id
                  << " | Price: " << order.price
                  << " | Quantity: " << order.quantity
                  << '\n';
    }

    return 0;
}

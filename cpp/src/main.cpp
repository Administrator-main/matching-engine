
#include <iostream>
#include <cstddef>

#include "order.hpp"

int main() {
    Order order{
        1,
        Side::Buy,
        10000,
        50
    };

    std::cout << "=== MATCHCORE C++ ===\n";

    std::cout << "Order ID: "
              << order.order_id << '\n';

    std::cout << "Side: "
              << (order.side == Side::Buy
                  ? "BUY" : "SELL") << '\n';

    std::cout << "Price: "
              << order.price << '\n';

    std::cout << "Quantity: "
              << order.quantity << '\n';

    std::cout << "\n=== MEMORY LAYOUT ===\n";

    std::cout << "Order size: "
              << sizeof(Order) << " bytes\n";

    std::cout << "Alignment: "
              << alignof(Order) << " bytes\n";

    std::cout << "order_id offset: "
              << offsetof(Order, order_id) << '\n';

    std::cout << "side offset: "
              << offsetof(Order, side) << '\n';

    std::cout << "price offset: "
              << offsetof(Order, price) << '\n';

    std::cout << "quantity offset: "
              << offsetof(Order, quantity) << '\n';

    return 0;
}

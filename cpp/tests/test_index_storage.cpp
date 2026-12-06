#include <iostream>
#include <stdexcept>

#include "matching_engine.hpp"

void check(bool condition, const char* message) {
    if (!condition) {
        throw std::runtime_error(message);
    }
}

void test_reuse_preserves_fifo(Side side) {
    MatchingEngine engine;

    engine.submit_order(Order{1, 10000, 10, side});
    engine.submit_order(Order{2, 10000, 10, side});
    engine.submit_order(Order{3, 10000, 10, side});

    check(engine.cancel_order(2), "Cancel failed");

    engine.submit_order(Order{4, 10000, 10, side});

    const auto opposite =
        side == Side::Buy ? Side::Sell : Side::Buy;

    engine.submit_order(
        Order{5, 10000, 30, opposite}
    );

    const auto& trades = engine.trades();

    check(trades.size() == 3, "Wrong trade count");

    const std::uint64_t expected[] = {1, 3, 4};

    for (std::size_t i = 0; i < 3; ++i) {
        const auto id = side == Side::Buy
            ? trades[i].buy_order_id
            : trades[i].sell_order_id;

        check(id == expected[i], "FIFO violated");
    }

    check(engine.book().bids().empty(),
          "Unexpected remaining bids");

    check(engine.book().asks().empty(),
          "Unexpected remaining asks");
}

void test_vector_growth() {
    MatchingEngine engine;

    for (std::uint64_t id = 1; id <= 10000; ++id) {
        engine.submit_order(
            Order{id, 10000, 1, Side::Buy}
        );
    }

    check(engine.cancel_order(5000),
          "Middle cancellation failed");

    engine.submit_order(
        Order{10001, 10000, 1, Side::Buy}
    );

    const auto bids = engine.book().bids();

    check(bids.size() == 10000, "Wrong book size");

    for (std::size_t i = 0; i < bids.size(); ++i) {
        const auto expected =
            i < 4999 ? i + 1 : i + 2;

        check(bids[i].order_id == expected,
              "Order sequence corrupted");
    }
}

void test_repeated_reuse() {
    MatchingEngine engine;

    for (std::uint64_t id = 1; id <= 10000; ++id) {
        engine.submit_order(
            Order{id, 10000, 10, Side::Buy}
        );

        check(engine.cancel_order(id),
              "Cancellation failed");

        check(!engine.cancel_order(id),
              "Duplicate cancellation succeeded");
    }

    check(engine.book().bids().empty(),
          "Book should be empty");
}

int main() {
    test_reuse_preserves_fifo(Side::Buy);
    std::cout << "PASS: Buy FIFO reuse\n";

    test_reuse_preserves_fifo(Side::Sell);
    std::cout << "PASS: Sell FIFO reuse\n";

    test_vector_growth();
    std::cout << "PASS: Vector growth\n";

    test_repeated_reuse();
    std::cout << "PASS: Repeated reuse\n";

    std::cout << "All index storage tests passed\n";
}

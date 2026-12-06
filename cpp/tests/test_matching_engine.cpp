
#include <iostream>
#include <stdexcept>

#include "matching_engine.hpp"

void check(bool condition, const char* message) {
    if (!condition) {
        throw std::runtime_error(message);
    }
}

void test_no_match() {
    MatchingEngine engine;

    engine.submit_order(
        Order{1, 10000, 50, Side::Buy}
    );

    check(engine.trades().empty(), "Unexpected trade");
    check(engine.book().bids().size() == 1,
          "Missing buy order");
}

void test_full_fill() {
    MatchingEngine engine;

    engine.submit_order(
        Order{1, 10000, 50, Side::Sell}
    );

    engine.submit_order(
        Order{2, 10000, 50, Side::Buy}
    );

    check(engine.trades().size() == 1,
          "Expected one trade");

    check(engine.trades()[0].quantity == 50,
          "Incorrect trade quantity");

    check(engine.book().asks().empty(),
          "Sell order should be removed");

    check(engine.book().bids().empty(),
          "Buy order should be removed");
}

void test_partial_fill() {
    MatchingEngine engine;

    engine.submit_order(
        Order{1, 10000, 50, Side::Sell}
    );

    engine.submit_order(
        Order{2, 10000, 20, Side::Buy}
    );

    const auto asks = engine.book().asks();

    check(asks.size() == 1,
          "Expected remaining sell order");

    check(asks[0].quantity == 30,
          "Incorrect remaining quantity");
}

void test_price_priority() {
    MatchingEngine engine;

    engine.submit_order(
        Order{1, 10100, 50, Side::Sell}
    );

    engine.submit_order(
        Order{2, 10000, 50, Side::Sell}
    );

    engine.submit_order(
        Order{3, 10200, 30, Side::Buy}
    );

    check(engine.trades().size() == 1,
          "Expected one trade");

    check(engine.trades()[0].sell_order_id == 2,
          "Price priority violated");

    check(engine.trades()[0].price == 10000,
          "Incorrect execution price");
}

void test_time_priority() {
    MatchingEngine engine;

    engine.submit_order(
        Order{1, 10000, 50, Side::Sell}
    );

    engine.submit_order(
        Order{2, 10000, 50, Side::Sell}
    );

    engine.submit_order(
        Order{3, 10000, 60, Side::Buy}
    );

    check(engine.trades().size() == 2,
          "Expected two trades");

    check(engine.trades()[0].sell_order_id == 1,
          "FIFO violated");

    check(engine.trades()[1].sell_order_id == 2,
          "FIFO violated");

    check(engine.trades()[1].quantity == 10,
          "Incorrect second trade quantity");
}

void test_cancel_order() {
    MatchingEngine engine;

    engine.submit_order(
        Order{1, 10000, 50, Side::Buy}
    );

    check(engine.cancel_order(1),
          "Cancellation failed");

    check(engine.book().bids().empty(),
          "Cancelled order remains");
}

void test_cancel_twice() {
    MatchingEngine engine;

    engine.submit_order(
        Order{1, 10000, 50, Side::Buy}
    );

    check(engine.cancel_order(1),
          "First cancellation failed");

    check(!engine.cancel_order(1),
          "Second cancellation should fail");
}

void test_cancel_nonexistent_order() {
    MatchingEngine engine;

    check(!engine.cancel_order(999),
          "Nonexistent cancellation should fail");
}

void test_duplicate_order() {
    MatchingEngine engine;

    engine.submit_order(
        Order{1, 10000, 50, Side::Buy}
    );

    bool rejected = false;

    try {
        engine.submit_order(
            Order{1, 10100, 20, Side::Buy}
        );
    } catch (const std::invalid_argument&) {
        rejected = true;
    }

    check(rejected, "Duplicate order accepted");
}

void test_cancel_partial_fill() {
    MatchingEngine engine;

    engine.submit_order(
        Order{1, 10000, 50, Side::Sell}
    );

    engine.submit_order(
        Order{2, 10000, 20, Side::Buy}
    );

    check(engine.cancel_order(1),
          "Partial order cancellation failed");

    check(engine.book().asks().empty(),
          "Cancelled order remains");
}

void test_buy_side_fifo() {
    MatchingEngine engine;

    engine.submit_order(
        Order{1, 10000, 30, Side::Buy}
    );

    engine.submit_order(
        Order{2, 10000, 40, Side::Buy}
    );

    engine.submit_order(
        Order{3, 10000, 50, Side::Sell}
    );

    check(engine.trades().size() == 2,
          "Expected two trades");

    check(engine.trades()[0].buy_order_id == 1,
          "Buy FIFO violated");

    check(engine.trades()[1].buy_order_id == 2,
          "Buy FIFO violated");
}

void test_cancel_filled_order() {
    MatchingEngine engine;

    engine.submit_order(
        Order{1, 10000, 50, Side::Sell}
    );

    engine.submit_order(
        Order{2, 10000, 50, Side::Buy}
    );

    check(!engine.cancel_order(1),
          "Filled order should not be cancellable");
}

int main() {
    int passed = 0;

    auto run = [&](const char* name, auto test) {
        test();
        ++passed;
        std::cout << "[PASS] " << name << '\n';
    };

    try {
        run("No match", test_no_match);
        run("Full fill", test_full_fill);
        run("Partial fill", test_partial_fill);
        run("Price priority", test_price_priority);
        run("Time priority", test_time_priority);
        run("Cancel order", test_cancel_order);
        run("Cancel twice", test_cancel_twice);
        run("Cancel nonexistent order",
            test_cancel_nonexistent_order);
        run("Duplicate order", test_duplicate_order);
        run("Cancel partial fill",
            test_cancel_partial_fill);
        run("Buy side FIFO", test_buy_side_fifo);
        run("Cancel filled order",
            test_cancel_filled_order);

    } catch (const std::exception& error) {
        std::cerr << "[FAIL] "
                  << error.what() << '\n';

        return 1;
    }

    std::cout << "\n=== TEST RESULTS ===\n";
    std::cout << "Passed: " << passed << "/12\n";

    return 0;
}

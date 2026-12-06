
#pragma once

#include <cstdint>
#include <cstddef>
#include <map>
#include <vector>
#include <unordered_map>
#include <functional>
#include <limits>

#include "order.hpp"

class OrderBook {
private:
    using Index = std::uint32_t;

    static constexpr Index NIL =
        std::numeric_limits<Index>::max();

    struct Node {
        Order order;
        Index prev = NIL;
        Index next = NIL;
    };

    struct PriceLevel {
        Index head = NIL;
        Index tail = NIL;
    };

    std::vector<Node> nodes_;

    Index free_head_ = NIL;

    std::map<
        std::int64_t,
        PriceLevel,
        std::greater<std::int64_t>
    > bids_;

    std::map<
        std::int64_t,
        PriceLevel
    > asks_;

    std::unordered_map<
        std::uint64_t,
        Index
    > active_orders_;

    Index allocate_node(const Order& order);

    void release_node(Index index);

public:

    void reserve_nodes(std::size_t capacity) {
        nodes_.reserve(capacity);
    }

    OrderBook() = default;

    OrderBook(const OrderBook&) = delete;
    OrderBook& operator=(const OrderBook&) = delete;

    void reserve_active_orders(std::size_t capacity) {
        active_orders_.reserve(capacity);
    }

    void add_order(const Order& order);

    Order* get_best_bid();
    Order* get_best_ask();

    void remove_best_bid();
    void remove_best_ask();

    bool cancel_order(std::uint64_t order_id);

    std::vector<Order> bids() const;
    std::vector<Order> asks() const;
};

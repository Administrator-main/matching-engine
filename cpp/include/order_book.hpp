
#pragma once
#include <memory_resource>
#include <cstddef>

#include <map>
#include <list>
#include <unordered_map>
#include <functional>
#include <vector>

#include "order.hpp"

class OrderBook {
private:
    using OrderQueue = std::pmr::list<Order>;

    using BidLevels = std::pmr::map<
        std::int64_t,
        OrderQueue,
        std::greater<std::int64_t>
    >;

    using AskLevels = std::pmr::map<
        std::int64_t,
        OrderQueue
    >;

    struct OrderLocation {
        Side side;
        std::int64_t price;
        OrderQueue::iterator iterator;
    };

    BidLevels bids_;
    AskLevels asks_;

    std::pmr::unordered_map<
        std::uint64_t,
        OrderLocation
    > active_orders_;

public:
    void reserve_active_orders(std::size_t capacity) {
        active_orders_.reserve(capacity);
    }


    explicit OrderBook(
        std::pmr::memory_resource* resource =
            std::pmr::get_default_resource()
    )
        : bids_(resource),
          asks_(resource),
          active_orders_(resource) {}

    OrderBook(const OrderBook&) = delete;
    OrderBook& operator=(const OrderBook&) = delete;

    void add_order(const Order& order);

    Order* get_best_bid();
    Order* get_best_ask();

    void remove_best_bid();
    void remove_best_ask();

    bool cancel_order(std::uint64_t order_id);

    std::vector<Order> bids() const;
    std::vector<Order> asks() const;
};

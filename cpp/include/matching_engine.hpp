
#pragma once
#include <memory_resource>

#include <cstddef>
#include <vector>
#include <unordered_set>

#include "order.hpp"
#include "trade.hpp"
#include "order_book.hpp"

class MatchingEngine {
private:
    OrderBook book_;

    std::vector<Trade> trades_;

    std::unordered_set<std::uint64_t> order_ids_;

public:
    explicit MatchingEngine(
        std::pmr::memory_resource* resource =
            std::pmr::get_default_resource()
    )
        : book_(resource) {}


    void reserve_active_orders(std::size_t capacity) {
        book_.reserve_active_orders(capacity);
    }


    void reserve_trades(std::size_t capacity) {
        trades_.reserve(capacity);
    }

    void reserve_order_ids(std::size_t capacity) {
        order_ids_.reserve(capacity);
    }

    void submit_order(Order order);

    bool cancel_order(std::uint64_t order_id);

    const std::vector<Trade>& trades() const;

    const OrderBook& book() const;
};

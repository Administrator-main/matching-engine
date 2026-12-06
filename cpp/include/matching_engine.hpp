
#pragma once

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
    void submit_order(Order order);

    bool cancel_order(std::uint64_t order_id);

    const std::vector<Trade>& trades() const;

    const OrderBook& book() const;
};

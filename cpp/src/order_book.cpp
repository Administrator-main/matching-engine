
#include "order_book.hpp"

#include <stdexcept>
#include <iterator>

void OrderBook::add_order(const Order& order) {
    if (order.price <= 0 || order.quantity <= 0) {
        throw std::invalid_argument(
            "Invalid price or quantity"
        );
    }

    if (order.side != Side::Buy &&
        order.side != Side::Sell) {
        throw std::invalid_argument("Invalid side");
    }

    if (active_orders_.contains(order.order_id)) {
        throw std::invalid_argument(
            "Duplicate order ID"
        );
    }

    auto& queue = order.side == Side::Buy
        ? bids_[order.price]
        : asks_[order.price];

    queue.push_back(order);

    auto iterator = std::prev(queue.end());

    active_orders_.emplace(
        order.order_id,
        OrderLocation{
            order.side,
            order.price,
            iterator
        }
    );
}

Order* OrderBook::get_best_bid() {
    if (bids_.empty()) {
        return nullptr;
    }

    return &bids_.begin()->second.front();
}

Order* OrderBook::get_best_ask() {
    if (asks_.empty()) {
        return nullptr;
    }

    return &asks_.begin()->second.front();
}

void OrderBook::remove_best_bid() {
    if (auto* order = get_best_bid()) {
        cancel_order(order->order_id);
    }
}

void OrderBook::remove_best_ask() {
    if (auto* order = get_best_ask()) {
        cancel_order(order->order_id);
    }
}

bool OrderBook::cancel_order(
    std::uint64_t order_id
) {
    auto found = active_orders_.find(order_id);

    if (found == active_orders_.end()) {
        return false;
    }

    const auto location = found->second;

    if (location.side == Side::Buy) {
        auto level = bids_.find(location.price);

        level->second.erase(location.iterator);

        if (level->second.empty()) {
            bids_.erase(level);
        }
    } else {
        auto level = asks_.find(location.price);

        level->second.erase(location.iterator);

        if (level->second.empty()) {
            asks_.erase(level);
        }
    }

    active_orders_.erase(found);

    return true;
}

std::vector<Order> OrderBook::bids() const {
    std::vector<Order> result;

    for (const auto& [price, queue] : bids_) {
        for (const auto& order : queue) {
            result.push_back(order);
        }
    }

    return result;
}

std::vector<Order> OrderBook::asks() const {
    std::vector<Order> result;

    for (const auto& [price, queue] : asks_) {
        for (const auto& order : queue) {
            result.push_back(order);
        }
    }

    return result;
}

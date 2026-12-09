
#include "order_book.hpp"

#include <stdexcept>

OrderBook::Index OrderBook::allocate_node(
    const Order& order
) {
    if (free_head_ != NIL) {
        const Index index = free_head_;

        free_head_ = nodes_[index].next;

        nodes_[index] = Node{order, NIL, NIL};

        return index;
    }

    if (nodes_.size() >= NIL) {
        throw std::length_error("Node capacity exceeded");
    }

    const Index index =
        static_cast<Index>(nodes_.size());

    nodes_.push_back(Node{order, NIL, NIL});

    return index;
}

void OrderBook::release_node(Index index) {
    nodes_[index].prev = NIL;
    nodes_[index].next = free_head_;

    free_head_ = index;
}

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

    const Index index = allocate_node(order);

    auto& level = order.side == Side::Buy
        ? bids_[order.price]
        : asks_[order.price];

    nodes_[index].prev = level.tail;

    if (level.tail != NIL) {
        nodes_[level.tail].next = index;
    } else {
        level.head = index;
    }

    level.tail = index;

    active_orders_.emplace(
        order.order_id,
        index
    );
}

Order* OrderBook::get_best_bid() {
    if (bids_.empty()) {
        return nullptr;
    }

    return &nodes_[
        bids_.begin()->second.head
    ].order;
}

Order* OrderBook::get_best_ask() {
    if (asks_.empty()) {
        return nullptr;
    }

    return &nodes_[
        asks_.begin()->second.head
    ].order;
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

    const Index index = found->second;
    const Node& node = nodes_[index];

    const Index prev = node.prev;
    const Index next = node.next;

    const Side side = node.order.side;
    const auto price = node.order.price;

    auto unlink = [&](auto& levels) {
        auto it = levels.find(price);
        auto& level = it->second;

        if (prev != NIL) {
            nodes_[prev].next = next;
        } else {
            level.head = next;
        }

        if (next != NIL) {
            nodes_[next].prev = prev;
        } else {
            level.tail = prev;
        }

        if (level.head == NIL) {
            levels.erase(it);
        }
    };

    if (side == Side::Buy) {
        unlink(bids_);
    } else {
        unlink(asks_);
    }

    active_orders_.erase(found);

    release_node(index);

    return true;
}

std::vector<Order> OrderBook::bids() const {
    std::vector<Order> result;

    for (const auto& [price, level] : bids_) {
        Index index = level.head;

        while (index != NIL) {
            result.push_back(
                nodes_[index].order
            );

            index = nodes_[index].next;
        }
    }

    return result;
}

std::vector<Order> OrderBook::asks() const {
    std::vector<Order> result;

    for (const auto& [price, level] : asks_) {
        Index index = level.head;

        while (index != NIL) {
            result.push_back(
                nodes_[index].order
            );

            index = nodes_[index].next;
        }
    }

    return result;
}

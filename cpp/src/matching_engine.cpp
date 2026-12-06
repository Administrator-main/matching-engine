
#include "matching_engine.hpp"

#include <algorithm>
#include <stdexcept>

void MatchingEngine::submit_order(Order order) {
    if (order.side != Side::Buy &&
        order.side != Side::Sell) {
        throw std::invalid_argument("Invalid side");
    }

    if (order.price <= 0 || order.quantity <= 0) {
        throw std::invalid_argument(
            "Invalid price or quantity"
        );
    }

    if (!order_ids_.insert(order.order_id).second) {
        throw std::invalid_argument(
            "Duplicate order ID"
        );
    }

    while (order.quantity > 0) {
        Order* opposite = nullptr;

        if (order.side == Side::Buy) {
            opposite = book_.get_best_ask();

            if (opposite == nullptr ||
                order.price < opposite->price) {
                break;
            }
        } else {
            opposite = book_.get_best_bid();

            if (opposite == nullptr ||
                order.price > opposite->price) {
                break;
            }
        }

        const auto matched_quantity = std::min(
            order.quantity,
            opposite->quantity
        );

        const auto buy_id = order.side == Side::Buy
            ? order.order_id
            : opposite->order_id;

        const auto sell_id = order.side == Side::Sell
            ? order.order_id
            : opposite->order_id;

        trades_.push_back(Trade{
            buy_id,
            sell_id,
            opposite->price,
            matched_quantity
        });

        order.quantity -= matched_quantity;
        opposite->quantity -= matched_quantity;

        if (opposite->quantity == 0) {
            if (order.side == Side::Buy) {
                book_.remove_best_ask();
            } else {
                book_.remove_best_bid();
            }
        }
    }

    if (order.quantity > 0) {
        book_.add_order(order);
    }
}

bool MatchingEngine::cancel_order(
    std::uint64_t order_id
) {
    return book_.cancel_order(order_id);
}

const std::vector<Trade>&
MatchingEngine::trades() const {
    return trades_;
}

const OrderBook& MatchingEngine::book() const {
    return book_;
}

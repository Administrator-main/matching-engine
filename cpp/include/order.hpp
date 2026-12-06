
#pragma once

#include <cstdint>

enum class Side : std::uint8_t {
    Buy,
    Sell
};

struct Order {
    std::uint64_t order_id;
    std::int64_t price;
    std::int32_t quantity;
    Side side;
};

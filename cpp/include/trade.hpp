
#pragma once

#include <cstdint>

struct Trade {
    std::uint64_t buy_order_id;
    std::uint64_t sell_order_id;
    std::int64_t price;
    std::int32_t quantity;
};

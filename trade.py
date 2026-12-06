
from dataclasses import dataclass


@dataclass(frozen=True, slots=True)
class Trade:
    buy_order_id: int
    sell_order_id: int
    price: int
    quantity: int

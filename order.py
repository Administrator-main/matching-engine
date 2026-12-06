
from dataclasses import dataclass


@dataclass(slots=True)
class Order:
    order_id: int
    side: str
    price: int
    quantity: int

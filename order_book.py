
from bisect import bisect_right

from order import Order


class OrderBook:

    def __init__(self):
        self.bids: list[Order] = []
        self.asks: list[Order] = []

    def add_order(self, order: Order) -> None:
        if order.price <= 0 or order.quantity <= 0:
            raise ValueError("Invalid price or quantity")

        if order.side == "BUY":
            index = bisect_right(
                self.bids,
                -order.price,
                key=lambda o: -o.price
            )
            self.bids.insert(index, order)

        elif order.side == "SELL":
            index = bisect_right(
                self.asks,
                order.price,
                key=lambda o: o.price
            )
            self.asks.insert(index, order)

        else:
            raise ValueError("Invalid order side")

    def get_best_bid(self) -> Order | None:
        return self.bids[0] if self.bids else None

    def get_best_ask(self) -> Order | None:
        return self.asks[0] if self.asks else None

    def cancel_order(self, order_id: int) -> bool:
        for orders in (self.bids, self.asks):
            for index, order in enumerate(orders):
                if order.order_id == order_id:
                    orders.pop(index)
                    return True

        return False

    def display(self) -> None:
        print("\n=== ORDER BOOK ===")

        print("\nSELL ORDERS")
        for order in self.asks:
            print(
                f"ID: {order.order_id} | "
                f"Price: {order.price} | "
                f"Quantity: {order.quantity}"
            )

        print("\nBUY ORDERS")
        for order in self.bids:
            print(
                f"ID: {order.order_id} | "
                f"Price: {order.price} | "
                f"Quantity: {order.quantity}"
            )


import heapq
from itertools import count

from order import Order


class OrderBook:

    def __init__(self):
        self._bids = []
        self._asks = []
        self._active_orders: dict[int, Order] = {}
        self._sequence = count()

    def add_order(self, order: Order) -> None:
        if order.price <= 0 or order.quantity <= 0:
            raise ValueError("Invalid price or quantity")

        if order.side not in ("BUY", "SELL"):
            raise ValueError("Invalid order side")

        if order.order_id in self._active_orders:
            raise ValueError("Duplicate order ID")

        sequence = next(self._sequence)

        if order.side == "BUY":
            heapq.heappush(
                self._bids,
                (-order.price, sequence, order)
            )
        else:
            heapq.heappush(
                self._asks,
                (order.price, sequence, order)
            )

        self._active_orders[order.order_id] = order

    def _clean_heap(self, heap):
        while heap:
            order = heap[0][2]

            if self._active_orders.get(
                order.order_id
            ) is order:
                break

            heapq.heappop(heap)

    def get_best_bid(self) -> Order | None:
        self._clean_heap(self._bids)
        return self._bids[0][2] if self._bids else None

    def get_best_ask(self) -> Order | None:
        self._clean_heap(self._asks)
        return self._asks[0][2] if self._asks else None

    def remove_best_bid(self):
        self._clean_heap(self._bids)

        if self._bids:
            _, _, order = heapq.heappop(self._bids)
            self._active_orders.pop(order.order_id)

    def remove_best_ask(self):
        self._clean_heap(self._asks)

        if self._asks:
            _, _, order = heapq.heappop(self._asks)
            self._active_orders.pop(order.order_id)

    def cancel_order(self, order_id: int) -> bool:
        return self._active_orders.pop(
            order_id, None
        ) is not None

    @property
    def bids(self):
        return [
            order
            for _, _, order in sorted(self._bids)
            if self._active_orders.get(
                order.order_id
            ) is order
        ]

    @property
    def asks(self):
        return [
            order
            for _, _, order in sorted(self._asks)
            if self._active_orders.get(
                order.order_id
            ) is order
        ]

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

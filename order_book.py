
import heapq
from collections import OrderedDict

from order import Order


class OrderBook:

    def __init__(self):
        self._bid_prices = []
        self._ask_prices = []

        self._bid_levels = {}
        self._ask_levels = {}

        self._active_orders: dict[int, Order] = {}

        self._best_bid: Order | None = None
        self._best_ask: Order | None = None

    def add_order(self, order: Order) -> None:
        if order.price <= 0 or order.quantity <= 0:
            raise ValueError("Invalid price or quantity")

        if order.side not in ("BUY", "SELL"):
            raise ValueError("Invalid order side")

        if order.order_id in self._active_orders:
            raise ValueError("Duplicate order ID")

        if order.side == "BUY":
            levels = self._bid_levels
            prices = self._bid_prices
            key = -order.price

            if (
                self._best_bid is not None
                and order.price > self._best_bid.price
            ):
                self._best_bid = None

        else:
            levels = self._ask_levels
            prices = self._ask_prices
            key = order.price

            if (
                self._best_ask is not None
                and order.price < self._best_ask.price
            ):
                self._best_ask = None

        if key not in levels:
            levels[key] = OrderedDict()
            heapq.heappush(prices, key)

        levels[key][order.order_id] = order
        self._active_orders[order.order_id] = order

    def _clean_prices(self, prices, levels):
        while prices:
            key = prices[0]

            if levels[key]:
                break

            heapq.heappop(prices)
            del levels[key]

    def _get_best(self, prices, levels):
        self._clean_prices(prices, levels)

        if not prices:
            return None

        return next(iter(levels[prices[0]].values()))

    def get_best_bid(self) -> Order | None:
        if self._best_bid is None:
            self._best_bid = self._get_best(
                self._bid_prices,
                self._bid_levels
            )

        return self._best_bid

    def get_best_ask(self) -> Order | None:
        if self._best_ask is None:
            self._best_ask = self._get_best(
                self._ask_prices,
                self._ask_levels
            )

        return self._best_ask

    def _remove_best(self, prices, levels):
        self._clean_prices(prices, levels)

        if not prices:
            return

        key = prices[0]
        level = levels[key]

        order_id, _ = level.popitem(last=False)

        del self._active_orders[order_id]

        if not level:
            heapq.heappop(prices)
            del levels[key]

    def remove_best_bid(self):
        self._remove_best(
            self._bid_prices,
            self._bid_levels
        )
        self._best_bid = None

    def remove_best_ask(self):
        self._remove_best(
            self._ask_prices,
            self._ask_levels
        )
        self._best_ask = None

    def cancel_order(self, order_id: int) -> bool:
        order = self._active_orders.pop(
            order_id, None
        )

        if order is None:
            return False

        if order.side == "BUY":
            levels = self._bid_levels
            key = -order.price

            if self._best_bid is order:
                self._best_bid = None

        else:
            levels = self._ask_levels
            key = order.price

            if self._best_ask is order:
                self._best_ask = None

        del levels[key][order_id]

        return True

    @property
    def bids(self):
        return [
            order
            for key in sorted(self._bid_levels)
            for order in self._bid_levels[key].values()
        ]

    @property
    def asks(self):
        return [
            order
            for key in sorted(self._ask_levels)
            for order in self._ask_levels[key].values()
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

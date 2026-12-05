
from order import Order
from order_book import OrderBook
from trade import Trade


class MatchingEngine:

    def __init__(self):
        self.book = OrderBook()
        self.trades: list[Trade] = []
        self.order_ids: set[int] = set()

    def submit_order(self, order: Order) -> None:

        if order.side not in ("BUY", "SELL"):
            raise ValueError("Invalid order side")

        if order.price <= 0 or order.quantity <= 0:
            raise ValueError("Invalid price or quantity")

        if order.order_id in self.order_ids:
            raise ValueError("Duplicate order ID")

        self.order_ids.add(order.order_id)

        while order.quantity > 0:

            if order.side == "BUY":
                opposite = self.book.get_best_ask()

                if opposite is None:
                    break

                if order.price < opposite.price:
                    break

                buy = order
                sell = opposite

            else:
                opposite = self.book.get_best_bid()

                if opposite is None:
                    break

                if order.price > opposite.price:
                    break

                buy = opposite
                sell = order

            matched_quantity = min(
                buy.quantity,
                sell.quantity
            )

            trade = Trade(
                buy_order_id=buy.order_id,
                sell_order_id=sell.order_id,
                price=opposite.price,
                quantity=matched_quantity
            )

            self.trades.append(trade)

            buy.quantity -= matched_quantity
            sell.quantity -= matched_quantity

            if opposite.quantity == 0:
                if order.side == "BUY":
                    self.book.remove_best_ask()
                else:
                    self.book.remove_best_bid()

        if order.quantity > 0:
            self.book.add_order(order)

    def cancel_order(self, order_id: int) -> bool:
        return self.book.cancel_order(order_id)

    def display_trades(self) -> None:
        print("\n=== TRADE HISTORY ===")

        for trade in self.trades:
            print(
                f"BUY #{trade.buy_order_id} | "
                f"SELL #{trade.sell_order_id} | "
                f"Price: {trade.price / 100:.2f} | "
                f"Quantity: {trade.quantity}"
            )

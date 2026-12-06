
import hashlib
import random

from order import Order
from matching_engine import MatchingEngine


def verify_engine(num_orders=1000000):

    engine = MatchingEngine()
    rng = random.Random(42)

    for i in range(num_orders):
        engine.submit_order(
            Order(
                order_id=i + 1,
                side=rng.choice(["BUY", "SELL"]),
                price=rng.randint(9900, 10100),
                quantity=rng.randint(1, 100)
            )
        )

    trade_hash = hashlib.sha256()

    for trade in engine.trades:
        record = (
            f"{trade.buy_order_id},"
            f"{trade.sell_order_id},"
            f"{trade.price},"
            f"{trade.quantity}\n"
        )

        trade_hash.update(record.encode())

    book_hash = hashlib.sha256()

    for order in engine.book.bids + engine.book.asks:
        record = (
            f"{order.order_id},"
            f"{order.side},"
            f"{order.price},"
            f"{order.quantity}\n"
        )

        book_hash.update(record.encode())

    print("\n=== ENGINE VERIFICATION ===")
    print(f"Orders: {num_orders:,}")
    print(f"Trades: {len(engine.trades):,}")
    print(f"Remaining bids: {len(engine.book.bids):,}")
    print(f"Remaining asks: {len(engine.book.asks):,}")
    print(f"Trade hash: {trade_hash.hexdigest()}")
    print(f"Order book hash: {book_hash.hexdigest()}")


if __name__ == "__main__":
    verify_engine()

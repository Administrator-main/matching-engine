
import unittest

from order import Order
from order_book import OrderBook


class TestBestOrderCache(unittest.TestCase):

    def test_better_ask_invalidates_cache(self):
        book = OrderBook()

        book.add_order(Order(1, "SELL", 10100, 50))
        self.assertEqual(book.get_best_ask().order_id, 1)

        book.add_order(Order(2, "SELL", 10000, 50))
        self.assertEqual(book.get_best_ask().order_id, 2)

    def test_better_bid_invalidates_cache(self):
        book = OrderBook()

        book.add_order(Order(1, "BUY", 10000, 50))
        self.assertEqual(book.get_best_bid().order_id, 1)

        book.add_order(Order(2, "BUY", 10100, 50))
        self.assertEqual(book.get_best_bid().order_id, 2)

    def test_cancel_cached_order(self):
        book = OrderBook()

        book.add_order(Order(1, "SELL", 10000, 50))
        book.add_order(Order(2, "SELL", 10100, 50))

        self.assertEqual(book.get_best_ask().order_id, 1)
        self.assertTrue(book.cancel_order(1))
        self.assertEqual(book.get_best_ask().order_id, 2)

    def test_remove_cached_order(self):
        book = OrderBook()

        book.add_order(Order(1, "BUY", 10000, 50))
        book.add_order(Order(2, "BUY", 10000, 50))

        self.assertEqual(book.get_best_bid().order_id, 1)

        book.remove_best_bid()

        self.assertEqual(book.get_best_bid().order_id, 2)

        book.remove_best_bid()

        self.assertIsNone(book.get_best_bid())

    def test_same_price_preserves_fifo(self):
        book = OrderBook()

        book.add_order(Order(1, "SELL", 10000, 50))
        self.assertEqual(book.get_best_ask().order_id, 1)

        book.add_order(Order(2, "SELL", 10000, 50))
        self.assertEqual(book.get_best_ask().order_id, 1)

    def test_partial_fill_preserves_order(self):
        book = OrderBook()

        order = Order(1, "SELL", 10000, 50)
        book.add_order(order)

        self.assertIs(book.get_best_ask(), order)

        order.quantity -= 20

        self.assertEqual(book.get_best_ask().quantity, 30)

    def test_reopen_cancelled_price_level(self):
        book = OrderBook()

        book.add_order(Order(1, "SELL", 10000, 50))
        self.assertEqual(book.get_best_ask().order_id, 1)

        book.cancel_order(1)
        book.add_order(Order(2, "SELL", 10000, 50))

        self.assertEqual(book.get_best_ask().order_id, 2)


if __name__ == "__main__":
    unittest.main()

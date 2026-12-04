
import unittest

from order import Order
from matching_engine import MatchingEngine


class TestMatchingEngine(unittest.TestCase):

    def test_time_priority(self):
        engine = MatchingEngine()

        engine.submit_order(Order(1, "SELL", 10000, 30))
        engine.submit_order(Order(2, "SELL", 10000, 40))
        engine.submit_order(Order(3, "BUY", 10000, 50))

        self.assertEqual(len(engine.trades), 2)
        self.assertEqual(engine.trades[0].sell_order_id, 1)
        self.assertEqual(engine.trades[0].quantity, 30)
        self.assertEqual(engine.trades[1].sell_order_id, 2)
        self.assertEqual(engine.trades[1].quantity, 20)
        self.assertEqual(engine.book.asks[0].quantity, 20)

    def test_price_priority(self):
        engine = MatchingEngine()

        engine.submit_order(Order(1, "SELL", 10200, 50))
        engine.submit_order(Order(2, "SELL", 10100, 50))
        engine.submit_order(Order(3, "BUY", 10200, 30))

        self.assertEqual(engine.trades[0].sell_order_id, 2)
        self.assertEqual(engine.trades[0].price, 10100)

    def test_partial_fill(self):
        engine = MatchingEngine()

        engine.submit_order(Order(1, "SELL", 10000, 100))
        engine.submit_order(Order(2, "BUY", 10000, 30))

        self.assertEqual(engine.trades[0].quantity, 30)
        self.assertEqual(engine.book.asks[0].quantity, 70)

    def test_full_fill(self):
        engine = MatchingEngine()

        engine.submit_order(Order(1, "SELL", 10000, 50))
        engine.submit_order(Order(2, "BUY", 10000, 50))

        self.assertEqual(len(engine.book.asks), 0)
        self.assertEqual(len(engine.book.bids), 0)

    def test_no_match(self):
        engine = MatchingEngine()

        engine.submit_order(Order(1, "SELL", 10100, 50))
        engine.submit_order(Order(2, "BUY", 10000, 50))

        self.assertEqual(len(engine.trades), 0)

    def test_duplicate_order(self):
        engine = MatchingEngine()

        engine.submit_order(Order(1, "BUY", 10000, 50))

        with self.assertRaises(ValueError):
            engine.submit_order(Order(1, "BUY", 10000, 50))

    def test_cancel_order(self):
        engine = MatchingEngine()

        engine.submit_order(Order(1, "BUY", 10000, 50))

        self.assertTrue(engine.cancel_order(1))
        self.assertEqual(len(engine.book.bids), 0)

    def test_cancel_nonexistent_order(self):
        engine = MatchingEngine()

        self.assertFalse(engine.cancel_order(999))

    def test_cancel_partial_fill(self):
        engine = MatchingEngine()

        engine.submit_order(Order(1, "SELL", 10000, 100))
        engine.submit_order(Order(2, "BUY", 10000, 30))

        self.assertTrue(engine.cancel_order(1))
        self.assertEqual(len(engine.book.asks), 0)
        self.assertEqual(engine.trades[0].quantity, 30)


if __name__ == "__main__":
    unittest.main()

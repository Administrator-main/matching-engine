
import unittest

from order import Order
from matching_engine import MatchingEngine


class TestHeapOrderBook(unittest.TestCase):

    def test_cancel_best_ask(self):
        engine = MatchingEngine()

        engine.submit_order(Order(1, "SELL", 10000, 50))
        engine.submit_order(Order(2, "SELL", 10100, 50))

        self.assertTrue(engine.cancel_order(1))

        engine.submit_order(Order(3, "BUY", 10100, 50))

        self.assertEqual(len(engine.trades), 1)
        self.assertEqual(engine.trades[0].sell_order_id, 2)

    def test_buy_side_fifo(self):
        engine = MatchingEngine()

        engine.submit_order(Order(1, "BUY", 10000, 30))
        engine.submit_order(Order(2, "BUY", 10000, 40))
        engine.submit_order(Order(3, "SELL", 10000, 50))

        self.assertEqual(len(engine.trades), 2)
        self.assertEqual(engine.trades[0].buy_order_id, 1)
        self.assertEqual(engine.trades[0].quantity, 30)
        self.assertEqual(engine.trades[1].buy_order_id, 2)
        self.assertEqual(engine.trades[1].quantity, 20)

    def test_cancel_middle_order(self):
        engine = MatchingEngine()

        engine.submit_order(Order(1, "SELL", 10000, 10))
        engine.submit_order(Order(2, "SELL", 10000, 10))
        engine.submit_order(Order(3, "SELL", 10000, 10))

        self.assertTrue(engine.cancel_order(2))

        engine.submit_order(Order(4, "BUY", 10000, 20))

        self.assertEqual(
            [trade.sell_order_id for trade in engine.trades],
            [1, 3]
        )

    def test_cancel_twice(self):
        engine = MatchingEngine()

        engine.submit_order(Order(1, "BUY", 10000, 50))

        self.assertTrue(engine.cancel_order(1))
        self.assertFalse(engine.cancel_order(1))

    def test_cancel_filled_order(self):
        engine = MatchingEngine()

        engine.submit_order(Order(1, "BUY", 10000, 50))
        engine.submit_order(Order(2, "SELL", 10000, 50))

        self.assertFalse(engine.cancel_order(1))


if __name__ == "__main__":
    unittest.main()

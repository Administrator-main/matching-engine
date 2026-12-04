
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


if __name__ == "__main__":
    unittest.main()

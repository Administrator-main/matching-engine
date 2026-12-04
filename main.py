
from order import Order
from matching_engine import MatchingEngine


engine = MatchingEngine()

engine.submit_order(Order(1, "BUY", 9800, 300))
engine.submit_order(Order(2, "BUY", 10000, 200))
engine.submit_order(Order(3, "BUY", 9900, 120))

engine.submit_order(Order(4, "SELL", 10300, 150))
engine.submit_order(Order(5, "SELL", 10100, 100))
engine.submit_order(Order(6, "SELL", 10200, 80))

print("BEFORE MATCHING")
engine.book.display()

print("\nSubmitting BUY order: 102.00 x 150")

engine.submit_order(Order(7, "BUY", 10200, 150))

print("\nAFTER MATCHING")
engine.book.display()

engine.display_trades()

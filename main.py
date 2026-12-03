
from order import Order
from order_book import OrderBook


book = OrderBook()

book.add_order(Order(1, "BUY", 9800, 300))
book.add_order(Order(2, "BUY", 10000, 200))
book.add_order(Order(3, "BUY", 9900, 120))

book.add_order(Order(4, "SELL", 10300, 150))
book.add_order(Order(5, "SELL", 10100, 100))
book.add_order(Order(6, "SELL", 10200, 80))

book.display()

print("\nBest Bid:")
print(book.get_best_bid())

print("\nBest Ask:")
print(book.get_best_ask())

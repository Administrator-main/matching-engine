
from order import Order
from matching_engine import match_orders


buy_order = Order(
    order_id=1,
    side="BUY",
    price=10000,
    quantity=50
)

sell_order = Order(
    order_id=2,
    side="SELL",
    price=9900,
    quantity=30
)

matched = match_orders(buy_order, sell_order)

print(f"Matched quantity: {matched}")
print(f"Remaining buy quantity: {buy_order.quantity}")
print(f"Remaining sell quantity: {sell_order.quantity}")

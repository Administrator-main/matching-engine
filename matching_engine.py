
from order import Order


def match_orders(buy: Order, sell: Order) -> int:
    if buy.side != "BUY" or sell.side != "SELL":
        raise ValueError("Invalid order side")

    if buy.price < sell.price:
        return 0

    matched_quantity = min(buy.quantity, sell.quantity)

    buy.quantity -= matched_quantity
    sell.quantity -= matched_quantity

    return matched_quantity

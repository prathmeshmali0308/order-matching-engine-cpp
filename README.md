# Order Matching Engine

A single-threaded C++17 simulator for limit orders on one instrument. Orders and trades live in memory for one console session.

## Matching rules

The highest bid and lowest ask have priority. Equal prices use arrival order, including after a partial fill. Each submission gets a sequence number independent of user and order IDs.

1. User places a Buy or Sell order.
2. Order is inserted into the corresponding priority queue.
3. Engine checks whether the highest Buy price is greater than or equal to the lowest Sell price.
4. If matched:
   - The trade executes at the sell order's price for the smaller of the two remaining quantities.
   - Remaining quantities are updated.
   - Partially filled orders are reinserted.
5. The engine records each trade in the trade history and repeats until one side is empty or the best buy price falls below the best sell price.

**Example:** If the only sell order is for 3 units at 505 and a buyer bids 510 for 5 units, 3 units trade at 505. The remaining 2 units stay on the buy side at 510.

---

## ⏱️ Time Complexity

Let `n` be the number of open orders just after insertion, `k` the number of trades the incoming order triggers, and `t` the number of recorded trades.

| Operation | Amortized time |
|-----------|----------------|
| Insert into a priority queue | O(log n) |
| Process one trade | O(log n) |
| Submit an order including all matches (`addOrder`) | O((k + 1) log n) |
| Look up the best buy and sell orders | O(1) |
| Display all recorded trades | O(t) |

---

## ▶️ Build

### Using g++

```bash
g++ -std=c++17 src/main.cpp src/Order.cpp src/Trade.cpp src/Orderbook.cpp -o OrderMatchingEngine
```

Run:

```bash
./OrderMatchingEngine
```

---

## 💻 Sample Output

To reproduce this trade, start with an empty order book. Choose `2` (SELL) and enter user ID `201`, price `505`, and quantity `3`. When the menu returns, place the buy order shown below.

```
=================================
      ORDER MATCHING ENGINE
=================================

1. Place BUY Order
2. Place SELL Order
3. Display Order Book
4. Display Trade History
5. Exit

Enter Choice : 1

Enter User ID : 101
Enter Price   : 510
Enter Quantity: 5

===== TRADE EXECUTED =====
Buyer : 101
Seller: 201
Price : 505
Qty   : 3
==========================
```

---

## Tests

Run `python tests/test_cli.py` with Python 3.8+ and g++ on PATH. The suite compiles in a temporary directory and exercises both queues, partial fills, invalid input and end-of-file handling.

## Scope

Prices use floating point. The simulator permits self-matching and assumes trusted local input. It does not enforce exchange tick sizes, authenticate users or bound trade history. Keep it separate from real funds and trading infrastructure.

## Author

Prathmesh Mali

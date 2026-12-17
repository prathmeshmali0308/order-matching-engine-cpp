# 🚀 Order Matching Engine (C++)

A high-performance console-based Order Matching Engine built in **C++** using the Standard Template Library (STL). The project simulates the core functionality of a stock exchange by maintaining Buy and Sell order books and automatically matching compatible orders using **price priority**.

---

## 📌 Features

- Interactive console-based interface
- Place buy and sell orders
- Automatic order matching
- Partial order execution
- Trade history
- Separate Buy and Sell order books
- Modular C++ project structure
- Uses STL Priority Queues with custom comparators

---

## 🏗️ Project Architecture

```
                    User
                      │
                      ▼
               +--------------+
               |   main.cpp   |
               +------+-------+
                      |
                      ▼
               +--------------+
               |  OrderBook   |
               +------+-------+
                 /           \
                /             \
         Buy Priority      Sell Priority
            Queue             Queue
         (Max Heap)         (Min Heap)
                \             /
                 \           /
                  ▼         ▼
               Matching Engine
                      |
                      ▼
                Trade History
```

---

## 📂 Project Structure

```
Order-Matching-Engine/
│
├── include/
│   ├── Order.h
│   ├── Trade.h
│   ├── Comparators.h
│   └── OrderBook.h
│
├── src/
│   ├── main.cpp
│   ├── Order.cpp
│   ├── Trade.cpp
│   └── Orderbook.cpp
│
├── tests/
├── docs/
├── README.md
├── CMakeLists.txt
└── .gitignore
```

---

## ⚙️ Technologies Used

- C++17
- STL
- Priority Queue
- Vector
- Object-Oriented Programming

---

## 🧠 Data Structures Used

| Data Structure | Purpose |
|---------------|---------|
| Priority Queue | Maintain Buy and Sell Order Books |
| Vector | Store Trade History |
| Classes | Encapsulate Orders, Trades and Matching Logic |

---

## 🔄 Matching Logic

The engine prioritizes the highest bid and the lowest ask. Both queue comparators use only price, so orders on the same side at the same price have no guaranteed first-in, first-out (FIFO) order.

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
g++ src/main.cpp src/Order.cpp src/Trade.cpp src/Orderbook.cpp -o OrderMatchingEngine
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

## 🚀 Future Improvements

- Order cancellation
- Order modification
- Display complete order book
- File persistence
- Multithreaded order processing
- Unit tests
- Performance benchmarking
- CMake build automation
- Use arrival order to break ties between orders at the same price
- Market and Limit orders

---

## 👨‍💻 Author

**Prathmesh Mali**

Built as a systems programming project to strengthen understanding of:
- Data Structures
- STL
- Heap-based Algorithms
- Object-Oriented Design
- Software Engineering Practices
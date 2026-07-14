#pragma once

#include <queue>
#include <vector>

#include "Order.h"
#include "Trade.h"
#include "Comparators.h"

using namespace std;

class OrderBook
{
public:
    priority_queue<Order, vector<Order>, BuyComparator> buyOrders;
    priority_queue<Order, vector<Order>, SellComparator> sellOrders;

    vector<Trade> tradeHistory;

    void addOrder(Order order);
    void displayTopOrders();
    void matchOrders();
    void displayTrades();
};
#pragma once

#include <iostream>

using namespace std;

enum OrderType
{
    BUY,
    SELL
};

class Order
{
public:
    int orderId;
    int userId;
    OrderType type;
    double price;
    int quantity;
    int remainingQty;

    Order(int oid, int uid, OrderType t, double p, int q);

    void display() const;
};
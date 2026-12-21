#pragma once

#include <iostream>
#include <cstdint>

using namespace std;

enum OrderType
{
    BUY,
    SELL
};

class Order
{
public:
    std::uint64_t arrival = 0;
    int orderId;
    int userId;
    OrderType type;
    double price;
    int quantity;
    int remainingQty;

    Order(int oid, int uid, OrderType t, double p, int q);

    void display() const;
};
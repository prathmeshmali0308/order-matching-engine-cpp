#include "../include/Order.h"

Order::Order(int oid, int uid, OrderType t, double p, int q)
{
    orderId = oid;
    userId = uid;
    type = t;
    price = p;
    quantity = q;
    remainingQty = q;
}

void Order::display() const
{
    cout << "Order ID : " << orderId << endl;
    cout << "User ID  : " << userId << endl;
    cout << "Type     : " << (type == BUY ? "BUY" : "SELL") << endl;
    cout << "Price    : " << price << endl;
    cout << "Quantity : " << quantity << endl;
    cout << "Remaining: " << remainingQty << endl;
    cout << "------------------------" << endl;
}
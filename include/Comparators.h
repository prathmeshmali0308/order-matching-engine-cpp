#pragma once

#include "Order.h"

class BuyComparator {
public:
    bool operator()(const Order& a, const Order& b) const {
        if (a.price == b.price)
            return a.arrival > b.arrival;
        return a.price < b.price;
    }
};

class SellComparator {
public:
    bool operator()(const Order& a, const Order& b) const {
        if (a.price == b.price)
            return a.arrival > b.arrival;
        return a.price > b.price;
    }
};
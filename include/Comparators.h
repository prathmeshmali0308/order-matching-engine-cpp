#pragma once

#include "Order.h"

class BuyComparator {
public:
    bool operator()(const Order& a, const Order& b) const {
        return a.price < b.price;
    }
};

class SellComparator {
public:
    bool operator()(const Order& a, const Order& b) const {
        return a.price > b.price;
    }
};
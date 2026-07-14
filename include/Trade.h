#pragma once

#include <iostream>

using namespace std;

class Trade
{
public:
    int buyerId;
    int sellerId;
    double price;
    int quantity;

    Trade(int b, int s, double p, int q);

    void display() const;
};
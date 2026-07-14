#include "../include/Trade.h"

Trade::Trade(int b, int s, double p, int q)
{
    buyerId = b;
    sellerId = s;
    price = p;
    quantity = q;
}

void Trade::display() const
{
    cout << "\n===== TRADE EXECUTED =====\n";
    cout << "Buyer : " << buyerId << endl;
    cout << "Seller: " << sellerId << endl;
    cout << "Price : " << price << endl;
    cout << "Qty   : " << quantity << endl;
    cout << "==========================\n";
}
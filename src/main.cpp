#include "../include/OrderBook.h"

#include <iostream>

using namespace std;

int main() {

    OrderBook book;
    int nextOrderId = 1;

    int choice;

    do {

    cout << "\n=================================\n";
    cout << "      ORDER MATCHING ENGINE\n";
    cout << "=================================\n";

    cout << "1. Place BUY Order\n";
    cout << "2. Place SELL Order\n";
    cout << "3. Display Order Book\n";
    cout << "4. Display Trade History\n";
    cout << "5. Exit\n";

    cout << "\nEnter Choice : ";
    cin >> choice;

    switch(choice) {

        case 1: {
            int userId;
            double price;
            int quantity;

            cout << "Enter User ID : ";
            cin >> userId;
            cout << "Enter Price   : ";
            cin >> price;
            cout << "Enter Quantity: ";
            cin >> quantity;

            Order order(nextOrderId++, userId, BUY, price, quantity);
            book.addOrder(order);

            break;
        }

        case 2: {
            int userId;
            double price;
            int quantity;

            cout << "Enter User ID : ";
            cin >> userId;
            cout << "Enter Price   : ";
            cin >> price;
            cout << "Enter Quantity: ";
            cin >> quantity;

            Order order(nextOrderId++, userId, SELL, price, quantity);
            book.addOrder(order);

            break;
        }

        case 3:
            book.displayTopOrders();
            break;

        case 4:
            book.displayTrades();
            break;

        case 5:
            cout << "Exiting...\n";
            break;

        default:
            cout << "Invalid Choice\n";

    }

} while(choice != 5);

    return 0;
}
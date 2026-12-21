#include "../include/OrderBook.h"

#include <limits>
#include <cmath>
#include <iostream>
#include <sstream>
#include <string>

using namespace std;

template <typename T>
bool readNumber(const char* prompt, T& value) {
    string token;
    while (true) {
        cout << prompt;
        if (!(cin >> token))
            return false;
        istringstream input(token);
        if (input >> value && input.eof())
            return true;
        cout << "Invalid number. Try again.\n";
    }
}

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

    if (!readNumber("\nEnter Choice : ", choice))
        break;

    switch(choice) {

        case 1:
        case 2: {
            int userId;
            double price;
            int quantity;
            if (!readNumber("Enter User ID : ", userId) ||
                !readNumber("Enter Price   : ", price) ||
                !readNumber("Enter Quantity: ", quantity))
                return 0;

            if (!isfinite(price) || price <= 0 || quantity <= 0) {
                cout << "Price and quantity must be positive. Order rejected.\n";
                break;
            }

            if (nextOrderId == std::numeric_limits<int>::max()) {
                cerr << "Order ID limit reached. Ending session.\n";
                return 1;
            }
            Order order(nextOrderId++, userId, choice == 1 ? BUY : SELL, price, quantity);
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
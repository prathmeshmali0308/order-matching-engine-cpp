#include "../include/OrderBook.h"
#include <algorithm>
#include <limits>
#include <cmath>
#include <stdexcept>

void OrderBook::addOrder(Order order)
{
    if (!std::isfinite(order.price) || order.price <= 0)
        throw std::invalid_argument("Order price must be finite and positive");
    if (order.remainingQty <= 0 || order.remainingQty > order.quantity)
        throw std::invalid_argument("Remaining quantity must be between 1 and the order quantity");

    if (order.type != BUY && order.type != SELL)
        throw std::invalid_argument("Unknown order side");
    if (nextArrival == std::numeric_limits<std::uint64_t>::max())
        throw std::overflow_error("Order sequence exhausted");
    order.arrival = nextArrival++;

    if (order.type == BUY)
        buyOrders.push(order);
    else
        sellOrders.push(order);

    matchOrders();
}

void OrderBook::displayTopOrders()
{

        cout << "\n===== ORDER BOOK =====\n";

        if(!buyOrders.empty()) {
            cout << "\nBest BUY\n";
            buyOrders.top().display();
        }
        else {
            cout << "\nNo Buy Orders\n";
        }

        if(!sellOrders.empty()) {
            cout << "\nBest SELL\n";
            sellOrders.top().display();
        }
        else {
            cout << "\nNo Sell Orders\n";
        }

    }
void OrderBook::matchOrders() {

    while(!buyOrders.empty() && !sellOrders.empty()) {

        Order buy = buyOrders.top();
        Order sell = sellOrders.top();

        if(buy.price < sell.price)
            break;

        buyOrders.pop();
        sellOrders.pop();

        int tradedQty = min(buy.remainingQty, sell.remainingQty);

        Trade trade(
            buy.userId,
            sell.userId,
            sell.price,
            tradedQty
        );

        tradeHistory.push_back(trade);

        trade.display();

        buy.remainingQty -= tradedQty;
        sell.remainingQty -= tradedQty;

        if(buy.remainingQty > 0)
            buyOrders.push(buy);

        if(sell.remainingQty > 0)
            sellOrders.push(sell);

    }

}
void OrderBook::displayTrades() {

    cout << "\n====== TRADE HISTORY ======\n";

    if(tradeHistory.empty()) {
        cout << "No Trades Yet\n";
        return;
    }

    for(const auto &trade : tradeHistory) {
        trade.display();
    }
}
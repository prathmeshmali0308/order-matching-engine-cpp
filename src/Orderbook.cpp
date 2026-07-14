#include "../include/OrderBook.h"

void OrderBook::addOrder(Order order)
{
    if(order.type == BUY)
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
#include <iostream> 
#include <string>
#include "Order.h"
#include "OrderBook.h"
using namespace std; 

int main() { 
    Order order1{1, Side::Sell, 9950, 4};  
    Order order2{2, Side::Buy, 10000, 10}; 
    Order order3{3, Side::Buy, 10001, 10}; 
    Order order4{4, Side::Sell, 9900, 6}; 
    OrderBook book; 
    book.insertRestingOrder(order1); 
    book.insertRestingOrder(order2); 
    book.insertRestingOrder(order3); 
    book.insertRestingOrder(order4); 

    auto ask = book.bestAsk(); 
    auto bid = book.bestBid(); 

    if (ask.has_value()) cout << "Best ask: " << ask.value() << endl; 
    if (bid.has_value()) cout << "Best bid: " << bid.value() << endl; 

    OrderBook book2; 
    if (!book2.bestAsk().has_value()) {
        cout << "No asks\n";
    }
    if (!book2.bestBid().has_value()) {
        cout << "No bids\n";
    } 
}
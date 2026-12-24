#include "OrderBook.h" 

void OrderBook::insertRestingOrder(const Order& order) { 
    if (order.side == Side::Buy) { 
        bids[order.priceTicks].push_back(order); 
    }
    else { 
        asks[order.priceTicks].push_back(order); 
    }
}
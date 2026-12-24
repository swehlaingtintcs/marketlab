#include "OrderBook.h" 

void OrderBook::insertRestingOrder(const Order& order) { 
    if (order.side == Side::Buy) { 
        bids[order.priceTicks].push_back(order); 
    }
    else { 
        asks[order.priceTicks].push_back(order); 
    }
}

std::optional<int> OrderBook::bestBid() const { 
    if (bids.empty()) { 
        return std::nullopt; 
    }
    return bids.begin()->first; 
}

std::optional<int> OrderBook::bestAsk() const { 
    if (asks.empty()) { 
        return std::nullopt; 
    }
    return asks.begin()->first; 
}
#pragma once 

#include "Order.h" 
#include <map> 
#include <deque> 
#include <functional>
#include <optional>

struct Trade { 
    int buyOrderID; 
    int sellOrderID; 
    int executionPrice; 
    int filledQuantity; 
}; 

class OrderBook { 
    private: 
        std::map<int, std::deque<Order>, std::greater<int>>bids; 
        std::map<int, std::deque<Order>>asks; 
    public: 
        void insertRestingOrder(const Order& order); 
        std::optional<int> bestBid() const; 
        std::optional<int> bestAsk() const; 
        std::vector<Trade> limitOrder(Order& order); 
        std::vector<Trade> marketOrder(Order& order); 
        bool cancelOrder(int orderID); 
        bool hasActiveOrder(int orderID) const; 
        void printBook(std::ostream& out) const; 
}; 
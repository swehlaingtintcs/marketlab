#pragma once 

#include "Order.h" 
#include <map> 
#include <deque> 
#include <functional>
#include <optional>

class OrderBook { 
    private: 
        std::map<int, std::deque<Order>, std::greater<int>>bids; 
        std::map<int, std::deque<Order>>asks; 
    public: 
        void insertRestingOrder(const Order& order); 
        std::optional<int> bestBid() const; 
        std::optional<int> bestAsk() const; 

}; 
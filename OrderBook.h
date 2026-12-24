#pragma once 

#include "Order.h" 
#include <map> 
#include <deque> 
#include <functional>

class OrderBook { 
    private: 
        std::map<int, std::deque<Order>, std::greater<int>>bids; 
        std::map<int, std::deque<Order>>asks; 
    public: 
        void insertRestingOrder(const Order& order); 
}; 
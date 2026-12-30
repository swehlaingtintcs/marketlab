#include <iostream> 
#include <string>
#include <cassert>
#include <stdexcept>
#include "Order.h"
#include "OrderBook.h"
using namespace std; 

int main() { 
    // Reject duplicate active order IDs before matching. 
    {
        OrderBook book;
        Order order1{1, Side::Buy, 10000, 10}; 
        book.insertRestingOrder(order1); 

        Order invalidOrder{1, Side::Sell, 9950, 10}; 

        bool rejected = false; 
        try { 
            book.limitOrder(invalidOrder); 
        }
        catch (const std::invalid_argument&) { 
            rejected = true; 
        }
        assert(rejected); 

        Order validSell{2, Side::Sell, 9950, 10};
        auto trades = book.limitOrder(validSell);
        assert(trades.size() == 1);
        assert(trades[0].buyOrderID == 1);
        assert(trades[0].filledQuantity == 10);
        assert(trades[0].executionPrice == 10000);
    }

    std::cout << "Order validation test passed.\n";
}
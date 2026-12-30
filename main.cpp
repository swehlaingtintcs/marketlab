#include <iostream> 
#include <string>
#include <cassert>
#include <stdexcept>
#include "Order.h"
#include "OrderBook.h"
using namespace std; 

int main() { 
    // Test 1: Cancel the middle ask and preserve FIFO.
    {
        OrderBook book;
        Order restingSell{1, Side::Sell, 9950, 10}; 
        book.limitOrder(restingSell); 
        Order invalidBuy{4, Side::Buy, 10000, 0}; 
        bool rejected = false; 

        try { 
            book.limitOrder(invalidBuy); 
        } 
        catch (const std::invalid_argument&) { 
            rejected = true; 
        }

        assert(rejected); 
        assert(!book.bestBid().has_value()); 
        assert(book.bestAsk() == 9950); 
        
    }

    std::cout << "Order validation test passed.\n";
}
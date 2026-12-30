#include <iostream> 
#include <string>
#include <cassert>
#include "Order.h"
#include "OrderBook.h"
using namespace std; 

int main() { 
    // Test 1: Cancel the middle ask and preserve FIFO.
    {
        OrderBook book;
        book.insertRestingOrder(Order{1, Side::Sell, 9950, 2});
        book.insertRestingOrder(Order{2, Side::Sell, 9950, 2});
        book.insertRestingOrder(Order{3, Side::Sell, 9950, 2});

        bool canceled = book.cancelOrder(2);
        assert(canceled);

        bool canceledAgain = book.cancelOrder(2);
        assert(!canceledAgain);
        assert(book.bestAsk() == 9950);

        Order buy{4, Side::Buy, 0, 4};
        auto trades = book.marketOrder(buy);

        assert(trades.size() == 2);
        assert(trades[0].sellOrderID == 1);
        assert(trades[0].filledQuantity == 2);
        assert(trades[1].sellOrderID == 3);
        assert(trades[1].filledQuantity == 2);
        assert(buy.remainingQuantity == 0);
        assert(!book.bestAsk().has_value());
    }

    // Test 2: Cancel the last bid at a price level.
    {
        OrderBook book;
        book.insertRestingOrder(Order{10, Side::Buy, 10000, 2});
        book.insertRestingOrder(Order{11, Side::Buy, 9900, 3});

        assert(book.bestBid() == 10000);

        bool canceledBest = book.cancelOrder(10);
        assert(canceledBest);
        assert(book.bestBid() == 9900);

        bool canceledLast = book.cancelOrder(11);
        assert(canceledLast);
        assert(!book.bestBid().has_value());
    }

    std::cout << "Both cancellation tests passed.\n";
}
#include <iostream> 
#include <string>
#include <cassert>
#include "Order.h"
#include "OrderBook.h"
using namespace std; 

int main() { 
    // Test 1: An incoming sell matches a bid at exactly its limit.
    {
        OrderBook book;
        Order bid{1, Side::Buy, 10000, 4};
        Order sell{2, Side::Sell, 10000, 3};

        book.insertRestingOrder(bid);
        auto trades = book.limitOrder(sell);

        assert(trades.size() == 1);
        assert(trades[0].buyOrderID == 1);
        assert(trades[0].sellOrderID == 2);
        assert(trades[0].executionPrice == 10000);
        assert(trades[0].filledQuantity == 3);
        assert(sell.remainingQuantity == 0);
        assert(book.bestBid() == 10000);
        assert(!book.bestAsk().has_value());
    }

    // Test 2: A buy fills across prices, respects FIFO, and rests its remainder.
    {
        OrderBook book;
        Order firstAsk{10, Side::Sell, 10000, 2};
        Order secondAsk{5, Side::Sell, 10000, 1};
        Order cheaperAsk{20, Side::Sell, 9950, 2};
        Order expensiveAsk{30, Side::Sell, 10100, 4};
        Order buy{40, Side::Buy, 10000, 6};

        book.insertRestingOrder(firstAsk);
        book.insertRestingOrder(secondAsk);
        book.insertRestingOrder(cheaperAsk);
        book.insertRestingOrder(expensiveAsk);

        auto trades = book.limitOrder(buy);

        assert(trades.size() == 3);
        assert(trades[0].sellOrderID == 20);
        assert(trades[0].executionPrice == 9950);
        assert(trades[0].filledQuantity == 2);
        assert(trades[1].sellOrderID == 10);
        assert(trades[1].executionPrice == 10000);
        assert(trades[1].filledQuantity == 2);
        assert(trades[2].sellOrderID == 5);
        assert(trades[2].executionPrice == 10000);
        assert(trades[2].filledQuantity == 1);

        assert(buy.remainingQuantity == 1);
        assert(book.bestBid() == 10000);
        assert(book.bestAsk() == 10100);
    }

    std::cout << "Both limit-order tests passed.\n";
}
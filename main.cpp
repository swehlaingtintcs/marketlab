#include <iostream> 
#include <string>
#include <cassert>
#include "Order.h"
#include "OrderBook.h"
using namespace std; 

int main() { 
    // Test 1: A partial fill updates the actual resting ask.
    {
        OrderBook book;
        Order ask{1, Side::Sell, 9950, 5};
        book.insertRestingOrder(ask);

        Order firstBuy{2, Side::Buy, 0, 2};
        auto firstTrades = book.marketOrder(firstBuy);

        assert(firstTrades.size() == 1);
        assert(firstTrades[0].filledQuantity == 2);
        assert(firstTrades[0].executionPrice == 9950);
        assert(firstBuy.remainingQuantity == 0);
        assert(book.bestAsk() == 9950);

        Order secondBuy{3, Side::Buy, 0, 4};
        auto secondTrades = book.marketOrder(secondBuy);

        assert(secondTrades.size() == 1);
        assert(secondTrades[0].filledQuantity == 3);
        assert(secondBuy.remainingQuantity == 1);
        assert(!book.bestAsk().has_value());
        assert(!book.bestBid().has_value());
    }

    // Test 2: A market sell takes the highest bid first and crosses price levels.
    {
        OrderBook book;
        Order lowerBid{10, Side::Buy, 9900, 3};
        Order higherBid{11, Side::Buy, 10000, 2};
        book.insertRestingOrder(lowerBid);
        book.insertRestingOrder(higherBid);

        Order sell{12, Side::Sell, 0, 4};
        auto trades = book.marketOrder(sell);

        assert(trades.size() == 2);
        assert(trades[0].buyOrderID == 11);
        assert(trades[0].executionPrice == 10000);
        assert(trades[0].filledQuantity == 2);
        assert(trades[1].buyOrderID == 10);
        assert(trades[1].executionPrice == 9900);
        assert(trades[1].filledQuantity == 2);
        assert(sell.remainingQuantity == 0);
        assert(book.bestBid() == 9900);
        assert(!book.bestAsk().has_value());
    }

    // Test 3: A market buy on an empty book produces no trades.
    {
        OrderBook book;
        Order buy{20, Side::Buy, 0, 3};
        auto trades = book.marketOrder(buy);

        assert(trades.empty());
        assert(buy.remainingQuantity == 3);
        assert(!book.bestBid().has_value());
    }

    std::cout << "All market-order tests passed.\n";
}
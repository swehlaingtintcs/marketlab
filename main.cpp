#include <iostream> 
#include <string>
#include "Order.h"
#include "OrderBook.h"
using namespace std; 

int main() { 
    Order order1{1, Side::Sell, 9950, 4};  
    OrderBook book; 
    book.insertRestingOrder(order1); 

}
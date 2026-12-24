#include <iostream> 
#include <string>
#include "Order.h"
using namespace std; 

int main() { 
    Order order{1, Side::Sell, 9950, 4}; 
    string sideLabel = (order.side == Side::Buy) ? "Buy" : "Sell"; 
    cout << order.id << " " << sideLabel << " " << order.priceTicks << " " << order.remainingQuantity; 
}